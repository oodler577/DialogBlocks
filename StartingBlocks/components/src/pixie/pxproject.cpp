/////////////////////////////////////////////////////////////////////////////
// Name:        pxproject.cpp
// Purpose:     UI project classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxproject.cpp,v 1.19 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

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

#include "fileutils/fileutils.h"
#include "datautils/datautils.h"

#include "pixie/pxutils.h"
#include "pixie/pxproject.h"
#include "pixie/pxprojman.h"
#include "pixie/pxroot.h"
#include "pixie/pxfolder.h"
#include "pixie/pxtextfolder.h"
#include "pixie/pxreportctrl.h"
#include "pixie/pxframe.h"
#include "pixie/pxmodule.h"
#include "pixie/pxtxtstrmex.h"
#include "pixie/pxsavedocumentsdialog.h"
#include "pixie/pxstorage.h"
#include "pixie/pxnavigator_tree.h"

#include "uiutils/uiutils.h"

IMPLEMENT_DYNAMIC_CLASS(pxProject, wxObject)

wxList pxProject::sm_handlers;
int pxProject::sm_temporarilyOpening = 0;

pxProject::pxProject(/* bool addToManager */)
{
    m_projectTemplate = NULL;
    m_projectStorage = NULL;
    m_indexModified = false;
    m_contentModified = false;
    m_projectFileWritten = false;
    m_isClosing = false;
    m_readOnly = false;
    m_frozen = 0;
    m_fileFormat = pxGetProjectManager().GetIOMethod() == pxFILE_IO_ASCII ? pxPROJECT_TYPE_XML : pxPROJECT_TYPE_BINARY;

    m_projectRootNode = NULL;
    m_dataRootNode = NULL;

#if 0
    if (addToManager)
        pxGetProjectManager().AddProject(this);
#endif
    m_filename = pxGetProjectManager().GetNewProjectName();

    m_currentId = 1;
    m_htmlPath = wxEmptyString;
    m_lastAutoSaved = wxGetLocalTime();
    m_lastModified = 0;

    // The first symbol is the one used for writing
#if wxUSE_UNICODE
    AddIdentifierSymbol(wxT("pixie-utf8"));
    AddIdentifierSymbol(wxT("pixie"));
#else
    AddIdentifierSymbol(wxT("pixie"));
    AddIdentifierSymbol(wxT("pixie-utf8"));
#endif

    m_tagManager.AddTagType(wxTagType(wxT("Important"), *wxRED));
    m_tagManager.AddTagType(wxTagType(wxT("Todo"), wxColour(255, 255, 0)));
    m_tagManager.AddTagType(wxTagType(wxT("Later"), *wxBLUE));

    m_commandProcessor = NULL;
}

// Post-creation initialisation
void pxProject::InitProject()
{
    m_commandProcessor = CreateCommandProcessor();

    m_projectRootNode = CreateRootNode();
    m_projectRootNode->SetProject(this);

    m_dataRootNode = CreateDataRootNode();
    m_dataRootNode->SetProject(this);
}

pxProject::~pxProject()
{
    // Give modules a chance to do something
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectDestroy(this);
    }

    wxASSERT_MSG( (m_addList.GetCount() == 0), _T("Add list must be empty in pxProject destructor."));
    wxASSERT_MSG( (m_deleteList.GetCount() == 0), _T("Delete list must be empty in pxProject destructor."));

    // Clipboard should have been emptied by virtue of closing a project
    wxASSERT_MSG( (pxGetProjectManager().GetClipboardProject() != this),
                   _T("Clipboard should not refer to this project in ~pxProject()") );

    SetClosing(true);
    ClearAllViews();

    pxGetProjectManager().RemoveProject(this);
    if (m_projectRootNode)
        m_projectRootNode->DeleteDocument(pxDELETE_DOC_FORCE);
    
    if (m_dataRootNode)
        m_dataRootNode->DeleteDocument(pxDELETE_DOC_FORCE);

    delete m_commandProcessor;
    m_commandProcessor = NULL;

    if (m_projectStorage)
        m_projectStorage->CleanUpProject(& pxGetProjectManager(), this);

    delete m_projectStorage;
    m_projectStorage = NULL;

    if (pxGetProjectManager().GetLastActiveProject() == this)
        pxGetProjectManager().SetLastActiveProject(NULL);
}

void pxProject::SetProjectStorage(pxProjectStorage* storage)
{
    if (m_projectStorage && (m_projectStorage != storage))
        delete m_projectStorage;
    m_projectStorage = storage;
}

// Notify that the project index, or a document, has been written
void pxProject::NotifyFileWritten()
{
    m_projectFileLastWritten = wxDateTime::Now();
    m_projectFileWritten = true;
}

// Delete all tool views
void pxProject::ClearAllViews()
{
    SetClosing(true);

    int i = 0;
    wxObjectList::compatibility_iterator node = pxGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        wxObjectList::compatibility_iterator next = node->GetNext();
        pxView* view = (pxView*) node->GetData();

        if ((view->GetDocument() && view->GetDocument()->GetProject() == this) ||
            (m_projectRootNode == view->GetDocument()))
        {
            pxGetProjectManager().UndisplayDocument(view->GetDocument(), view->GetMultiDocumentContainerWindow(), pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS);
            RemoveView(view);
            i ++;
        }

        node = next;
    }

    SetClosing(false);
}

// Delete all documents
void pxProject::ClearAllDocuments()
{
    SetClosing(true);

    pxDocument* topDoc = GetProjectRootNode();
    topDoc->DeleteChildren();

    SetClosing(false);
}

// Clear all hidden project data
void pxProject::ClearAllData()
{
    pxDocument* topDoc = GetDataRootNode();
    topDoc->DeleteChildren();
}

// Binary alternative method of saving
bool pxProject::SaveIndex(pxDocument* doc, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    pxVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    // Id is only saved in binary mode
    // ALWAYS ALLOCATE ID so don't do this
    // attributes.Add(wxVariant((long) doc, wxT("id")));

    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
        pxWriteAttributeValue(attributes[i], dataStream);

    pxWriteAttributeEnd(dataStream);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        
        SaveIndex(childDoc, stream, dataStream);
        
        node = node->GetNext();
    }

    return true;
}

bool pxProject::SaveIndex(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxString idSymbol;
    if (GetIdentifierSymbols().GetCount() > 0)
        idSymbol = GetIdentifierSymbols()[0];
    else
        idSymbol = wxT("pixie-utf8");
    dataStream << idSymbol;

    pxVariantArray projectAttributes;
    EnumerateAttributes(projectAttributes);

    size_t p;
    for (p = 0; p < projectAttributes.GetCount(); p++)
    {
        pxWriteAttributeValue(projectAttributes[p], dataStream);
    }
    
    pxWriteAttributeEnd(dataStream);

    // Write the data
    SaveIndex(GetDataRootNode(), stream, dataStream);
 
    // Write the children
    SaveIndex(GetProjectRootNode(), stream, dataStream);

    NotifyFileWritten();
 
    return true;
}

bool pxProject::OpenIndex(const wxString& filename, pxProject::pxProjectFailureReason& failureReason)
{
    failureReason = pxProject::pxProjectFailure_Unknown;

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectCreate(this);
    }

    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPre(this, filename))
        {
            // If we don't do this, the user will be prompted about recovering from
            // a backup, which is probably inappropriate at this point.
            failureReason = pxProject::pxProjectFailure_Cancelled;
            return false;
        }
    }

    wxString tempFilename;
    if (pxGetProjectManager().GetTemporaryEditingFile(filename, tempFilename) && !tempFilename.IsEmpty() && tempFilename != filename)
    {
        SetTempFilename(tempFilename);
    }

    if (!GetProjectStorage()->OpenProject(& pxGetProjectManager(), this, filename, failureReason))
        return false;
    
    SetProjectNamed(true);
    SetFilename(filename);

    // Give modules a chance to do something before the project
    // has been displayed.
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPost(this, filename))
            return false;
    }

    if (!GetTempFilename().IsEmpty())
    {
        pxGetProjectManager().GetAutoSaveRegistry().AddRelocated(GetFilename(), GetTempFilename());
        pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();
    }

    wxWindow* win = pxGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    // Unfortunately under 2.9 on WinXP it seems to interfere with DoSizing in wxAuiBook in this code:
    //         if (m_tabs->IsFrozen() || m_tabs->GetParent()->IsFrozen())
    //            return;

#if !wxCHECK_VERSION(2,9,0)
    if (win)
        //win->Show(false);
        win->Freeze();
#endif

    // Display the project in the tree
    DisplayProject();

    // Give modules a chance to do something after the project
    // has been displayed.
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectOpenPostDisplay(this, filename))
        {
            if (win)
                win->Thaw();
                //win->Show(true);
            return false;
        }
    }

#if !wxCHECK_VERSION(2,9,0)
    if (win)
        win->Thaw();
        //win->Show(true);
#endif

    return true;
}

bool pxProject::ReadIndexBinary(wxInputStream& stream)
{
    pxDataInputStream dataStream(stream);

    // Read the header info
    wxString symbol;
//    double versionNumber;
    dataStream >> symbol;
//    dataStream >> versionNumber;

    bool isUnicodeFile = false;

    // TODO: have a property for the encoding, maybe
    if (symbol.Find(wxT("utf8")) != wxNOT_FOUND)
        isUnicodeFile = true;
    else
        isUnicodeFile = false;

    wxVariant projectAttr;

    long docCount = 0;

    pxVariantArray projectAttributes;

    bool succeeded = true;

    // Get project properties
    while (pxReadAttributeValue(projectAttr, dataStream, isUnicodeFile, & succeeded))
    {
        wxString name(projectAttr.GetName());
        if (name == wxT("doc_count"))
            docCount = projectAttr.GetLong();
        projectAttributes.Add(projectAttr);
    }

    // Was there a read error?
    if (!succeeded)
        return false;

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
    pxDocument* doc = NULL;

    size_t i;
    for (i = 0; i < (size_t) docCount; i++)
    {
        pxVariantArray attributes;
        wxVariant attr;
        wxString typeName, title, dateStr, filename;
        long id = 0;
        long parentId = 0;

        while (pxReadAttributeValue(attr, dataStream, isUnicodeFile, & succeeded))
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

        // Was there a read error?
        if (!succeeded)
            return false;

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
            pxDocument* doc = CreateDocumentFromType(typeName);
            wxASSERT( doc != NULL );

            if (doc)
            {
                doc->SetProject(this);
                doc->SetLoaded(false);
                
                size_t j;
                for (j = 0; j < attributes.GetCount(); j++)
                    doc->RecogniseAttribute(attributes[j]);
                
                docList.Append(doc);
                docHash.Put(id, doc);
            }
            else
                return false;
        }
    }

    wxObjectList::compatibility_iterator node = docList.GetFirst();
    while (node)
    {
        pxDocument* doc = (pxDocument*) node->GetData();
        long parentId = doc->GetParentId();
        pxDocument* parent = NULL;
        if (parentId)
        {
            parent = (pxDocument*) docHash.Get(parentId);
        }
        if (parent)
            doc->SetParent(parent);
        else
            doc->SetParent(pxGetProjectManager().GetRootNode());

        if (parent)
        {
            parent->AddChild(doc);
        }

        node = node->GetNext();
    }

    return true;
}

// Create a document given a type stored in the index file.
// Override this if you wish to modify how documents are created.
pxDocument* pxProject::CreateDocumentFromType(const wxString& docTypeName)
{
    pxDocumentTemplate* docTempl = pxGetProjectManager().FindTemplateByType(docTypeName, this);
    wxASSERT( docTempl != NULL );
    
    if (docTempl)
    {
        pxDocument* doc = docTempl->CreateDocument();
        return doc;
    }
    else
        return NULL;
}

bool pxProject::SaveModified(bool prompt)
{
    return GetProjectStorage()->SaveProjectIfModified(& pxGetProjectManager(), this, prompt);
}

bool pxProject::Save(int flags)
{
    return GetProjectStorage()->SaveProject(& pxGetProjectManager(), this, flags);
}

bool pxProject::SaveAs()
{
    return GetProjectStorage()->SaveProjectAs(& pxGetProjectManager(), this);
}

// Save the memo data now - usually it will be done automatically after saving
// the index.
bool pxProject::SaveMemoDataNow()
{
    return GetProjectStorage()->SaveMemoData(this);
}

// Returns false only if the user vetoed the close.
bool pxProject::Close(bool withoutSaving)
{
    // Give modules a chance to do something
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectClosePre(this))
            return false;
    }

    if (!withoutSaving && !PromptToSave())
        return false;

    if (!withoutSaving && !SaveDocuments(pxSAVE_QUIET))
        return false;

    pxGetProjectManager().SetProjectClosing(true);

    bool saveRegistry = false;
    wxString tempFilename = GetTempFilename();

    if (withoutSaving || SaveModified(false))
    {
        if (!IsReadOnly() && !GetTempFilename().IsEmpty() && wxFileExists(GetFilename()))
        {
            // Check for original filename having been modified more recently than the original copy operation
            wxDateTime latestOriginalFilenameTimeStamp = wxFileName(GetFilename()).GetModificationTime();
        
            if (latestOriginalFilenameTimeStamp.IsValid() && GetFileTimeStampWhenCopied().IsValid())
            {
                // Don't check if we're copying after saving, since we would by definition have a more recent
                // original file.
                if (!(pxGetProjectManager().GetTemporaryEditingSyncOnSaveProject() || pxGetProjectManager().GetTemporaryEditingSyncOnAutoSave())
                    && latestOriginalFilenameTimeStamp.IsLaterThan(GetFileTimeStampWhenCopied()))
                {
                    wxString msg = wxString::Format(_("The original file has been updated since you started editing the project.\n\
This may be because the file hadn't finished synchronising when you opened it.\n\n\
Do you really want to close the project and overwrite the original file?\n\n\
Press Yes to overwrite the original file, No to close without saving your recent edits, or Cancel to return to Jutoh.\n\n\
If you press Cancel, you can use Save As to save your changes to a different location.\n\n\
If you press No, the project will close and any changes will remain in this file:\n\n\
\"%s\""), m_tempFilename.c_str());
                    int ans = wxMessageBox(msg, wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, pxGetProjectManager().GetMainFrame());
                    if (ans == wxNO)
                    {
                        SetFilename(GetTempFilename());
                        SetTempFilename(wxEmptyString);
                    }
                    else if (ans == wxCANCEL)
                    {
                        return false;
                    }
                }
            }
        }

        if (!tempFilename.IsEmpty())
        {
            // No longer need to remember that we were editing in a different location.
            pxGetProjectManager().GetAutoSaveRegistry().RemoveRelocatedByOriginalFilename(GetFilename());
            saveRegistry = true;
        }

        if (pxGetProjectManager().GetAutoSaveRegistry().RemoveByOriginalFilename(GetFilename()) || saveRegistry)
            pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();

        // Give modules a chance to do something before any window activity has the potential
        // to use dangling pointers
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            node->GetData()->OnProjectClosePreDeleteViews(this);
        }

        // Deleting documents stored in the command history will schedule them for deletion,
        // where the records in the SQLite file will be cleaned up by CleanUpProject.
        if (GetCommandProcessor() && pxGetProjectManager().GetProjectStructureUndo())
            GetCommandProcessor()->ClearCommands();

        ClearAllViews();
        ClearAllDocuments();
        ClearAllData();

        if (m_projectStorage)
            m_projectStorage->CleanUpProject(& pxGetProjectManager(), this);
        
        m_projectRootNode->DeleteDocument(pxDELETE_DOC_FORCE);
        m_projectRootNode = (pxRootDocument*) NULL;

        m_dataRootNode->DeleteDocument(pxDELETE_DOC_FORCE);
        m_dataRootNode = (pxDataDocument*) NULL;

        SetProjectNamed(false);

        // Give modules a chance to do something
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectClosePost(this))
            {
                pxGetProjectManager().SetProjectClosing(false);
                return false;
            }
        }

        if (!GetFileLockInfo().GetSessionId().IsEmpty() && GetFileLockInfo().HasLock(GetFilename()))
            pxGetProjectManager().CloseLock(this, GetFilename());

        delete this;

        pxGetProjectManager().RefreshTitles();

        if (pxGetProjectManager().GetProjects().GetCount() == 0 && pxGetProjectManager().GetRootNode() && !pxGetProjectManager().GetMultiDocumentMode())
            pxGetProjectManager().DisplayDocument(pxGetProjectManager().GetEffectiveRootNode());

        pxGetProjectManager().CheckActiveProjectChange(NULL);

        pxGetProjectManager().SetProjectClosing(false);
        return true;
    }
    else
    {
        if (!GetFileLockInfo().GetSessionId().IsEmpty() && GetFileLockInfo().HasLock(GetFilename()))
            pxGetProjectManager().CloseLock(this, GetFilename());

        pxGetProjectManager().SetProjectClosing(false);

        return false;
    }
}

// Clean up and make project index unmodified
bool pxProject::CancelProjectIndexChanges()
{
    return GetProjectStorage()->CancelProjectIndexChanges(& pxGetProjectManager(), this);
}

// Is project index modified?
bool pxProject::IsIndexModified() const
{
    if (GetProjectStorage()->IsSingleFileBasedStorage())
        return m_indexModified || m_contentModified;
    else
        return m_indexModified;
}

// Returns false if the user cancelled the whole operation.
// Otherwise, sets documents' modified status according to
// user response.
// This will only be needed when closing the project
// without already saving, since pressing Ctrl+S would
// save quietly anyway.
bool pxProject::PromptToSave()
{
    {
        // Can prompt
        pxDocumentPtrArray modifiedDocs;
        // If GetPromptForAllModifiedDocumentsOnClose() is true: prompt for all modified documents
        // but also show if any per-project changes were made.
        FindModifiedDocuments(modifiedDocs, !pxGetProjectManager().GetPromptForAllModifiedDocumentsOnClose());

        if (modifiedDocs.GetCount() > 0 && !GetProjectStorage()->IsSingleFileBasedStorage())
        {
            // If the new mode is set, we also include the project if it's been modified.
            if (pxGetProjectManager().GetPromptForAllModifiedDocumentsOnClose() && IsIndexModified())
                modifiedDocs.Insert(GetProjectRootNode(), 0);

            wxWindow* parent = pxGetProjectManager().GetMainFrame();
            pxSaveDocumentsDialog dialog;
            dialog.SetShowAvoidPromptingControl(!pxGetProjectManager().GetPromptForAllModifiedDocumentsOnClose());
            dialog.Create(this, modifiedDocs, parent);
            int ans = dialog.ShowModal();
            if (ans == wxID_CANCEL)
                return false;

            if (ans == wxID_NO)
            {
                size_t i;
                for (i = 0; i < modifiedDocs.GetCount(); i++)
                {
                    pxDocument* doc = modifiedDocs[i];
                    if (doc != GetProjectRootNode())
                        doc->SetModified(false);
                }

                CancelProjectIndexChanges();
            }
            else
            {
                pxDocumentPtrArray docsToDiscard;
                pxDocumentPtrArray docsToSave;
                dialog.GetDocumentsToDiscard(docsToDiscard);
                dialog.GetDocumentsToSave(docsToSave);

                size_t i;
                for (i = 0; i < docsToDiscard.GetCount(); i++)
                {
                    pxDocument* doc = docsToDiscard[i];
                    if (doc == GetProjectRootNode())
                        CancelProjectIndexChanges();
                    else
                        doc->SetModified(false);
                }

                if (dialog.AvoidPromptingForTheseClasses())
                {
                    for (i = 0; i < docsToSave.GetCount(); i++)
                    {
                        pxDocument* doc = docsToSave[i];
                        if (doc != GetProjectRootNode())
                        {
                            pxDocumentTemplate* docTempl = doc->GetTemplate();
                            if (docTempl)
                            {
                                docTempl->SetPromptToSave(false);
                            }
                        }
                    }
                }
            }

            // Now we have to save the documents quietly, since we
            // already made decisions about them.
            // flags |= pxSAVE_QUIET;
        }
        else if (IsIndexModified()) // simpler dialog because no documents were modified
        {
            wxString filename(GetFilename());
            wxString prompt;
            prompt.Printf(_("Do you want to save changes to %s?"), filename.c_str());
            int res = pxGetProjectManager().MsgBox(prompt, pxGetProjectManager().GetAppTitle(),
                wxYES_NO|wxCANCEL|wxICON_QUESTION,
                wxTheApp->GetTopWindow());
            if (res == wxCANCEL)
                return false;
            else if (res == wxNO)
            {
                // All modified documents, not just those that need prompting
                pxDocumentPtrArray allModifiedDocs;
                FindModifiedDocuments(allModifiedDocs, false);
                size_t i;
                for (i = 0; i < allModifiedDocs.GetCount(); i++)
                {
                    // We set them to unmodified because otherwise,
                    // we could delete a newly created object,
                    // then save it again later. Actually
                    // this implies we should simply not try to
                    // save any documents if we answer No;
                    // we would need to return an extra bool from this
                    // function, or an integer return type.

                    // Calling SetModified(false) here may not work if we
                    // willy-nilly call TransferDataFromView in Deactivate,
                    // and it causes the document to become modified.

                    allModifiedDocs[i]->SetModified(false);
                }

                CancelProjectIndexChanges();
            }
        }
    }
    return true;
}

// Save document content. If force, save unmodified documents,
// otherwise just save any modified documents.
bool pxProject::SaveDocuments(int flags)
{
    if (!IsContentModified()) // TODO: Can we rely on this?
        return true;

    // Document saving is done when the project is saved
    if (GetProjectStorage()->IsSingleFileBasedStorage())
        return true;

    if (SaveDocuments(GetProjectRootNode(), flags))
    {
        SetContentModified(false);
        pxGetProjectManager().RefreshTitles();
        return true;
    }
    else
        return false;
}

bool pxProject::SaveDocuments(pxDocument* doc, int flags)
{
    if (!IsReadOnly() && (doc->IsModified() || (flags & pxSAVE_FORCE)))
    {
        if (!doc->Save(flags))
            return false;

        doc->SetModified(false);
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        if (!SaveDocuments(child, flags))
            return false;

        node = node->GetNext();
    }

    return true;
}

// Resave - mark all as dirty and save them again
bool pxProject::ResaveAll()
{
    if (IsReadOnly())
        return false;

    ResaveAll(GetProjectRootNode());
    
    // We're really doing this for SaveProjectData, where there might be
    // options for how data is saved, e.g. compression.
    SetIndexModified(true);
    return Save();
}

// Resave - mark all as dirty and save them again
bool pxProject::ResaveAll(pxDocument* doc)
{
    if (IsReadOnly())
        return false;

    if (!doc)
    {
        doc = GetProjectRootNode();
    }

    if (doc->ShouldSave())
    {
        bool wasLoaded = doc->IsLoaded();
        if (!doc->IsLoaded())
            doc->Load();
        doc->SetModified(true);
        bool success = doc->Save(pxSAVE_QUIET);
        if (!wasLoaded && !doc->GetView() && doc->IsLoaded())
            doc->Unload();
        if (!success)
            return false;
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        ResaveAll(child);

        node = node->GetNext();
    }
    return true;
}

// Sets the index modified flag.
void pxProject::SetIndexModified(bool mod, bool refreshTitles)
{
    //if (!IsModified() && mod)
    //    m_lastAutoSaved = wxGetLocalTime();
    if (mod)
        m_lastModified = wxGetLocalTime();

    m_indexModified = mod;

    if (refreshTitles)
        pxGetProjectManager().RefreshTitles();
}

// Sets the content modified flag.
void pxProject::SetContentModified(bool mod, bool refreshTitles)
{
    //if (!IsModified() && mod)
    //    m_lastAutoSaved = wxGetLocalTime();
    if (mod)
        m_lastModified = wxGetLocalTime();

    m_contentModified = mod;

    if (refreshTitles)
        pxGetProjectManager().RefreshTitles();
}

// Sets the index and content modified flags.
void pxProject::SetAllModified(bool mod, bool refreshTitles)
{
    //if (!IsModified() && mod)
    //    m_lastAutoSaved = wxGetLocalTime();
    if (mod)
        m_lastModified = wxGetLocalTime();

    m_indexModified = mod; m_contentModified = mod;

    if (refreshTitles)
        pxGetProjectManager().RefreshTitles();
}

// Sets the content modified flag to false if no
// content is currently modified - useful if we
// just saved an individual document and we might
// need to reset the modified flag.
bool pxProject::CheckResetContentModified()
{
    if (!IsContentModified())
        return false;

    pxDocument* root = GetProjectRootNode();
    pxDocument* doc = root;

    while (doc)
    {
        if (doc->ShouldSave() && doc->IsModified())
        {
            // At least one document was modified, so don't reset modified flag
            return false;
        }

        doc = pxGetProjectManager().FindNextDocument(doc, root);
    }

    SetContentModified(false);

    pxGetProjectManager().RefreshTitles();

    return true;
}

// Is this using single-file-based storage of documents, with no separate index file?
bool pxProject::IsSingleFileBasedStorage() const
{
    return GetProjectStorage() ? GetProjectStorage()->IsSingleFileBasedStorage() : false;
}

/// Gets an appropriate load, save or auto-save context
pxStorageContext pxProject::GetStorageContext(pxStorageContextType contextType) const
{
    if (GetProjectStorage())
        return GetProjectStorage()->GetStorageContext((pxProject*) this, contextType);
    else
        return pxStorageContext();
}

/// Get the template for this project.
pxProjectTemplate* pxProject::GetTemplate() const
{
    //return pxGetProjectManager().FindProjectTemplateByInfo(GetClassInfo());
    return m_projectTemplate;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
bool pxProject::EnumerateAttributes(pxVariantArray& attributes)
{
    attributes.Add(wxVariant(m_currentId, wxT("name_counter")));
    attributes.Add(wxVariant(m_htmlPath, wxT("html_path")));
    attributes.Add(wxVariant(m_title, wxT("title")));
    attributes.Add(wxVariant(m_author, wxT("author")));
    attributes.Add(wxVariant(m_description, wxT("description")));
    attributes.Add(wxVariant((long) GetCount(), wxT("doc_count")));

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->ProjectEnumerateAttributes(this, attributes);
    }

    return true;
}

/// Recognise an attribute read from the index file.
bool pxProject::RecogniseAttribute(const wxVariant& attribute)
{
    wxString name(attribute.GetName());
    if (name == wxT("doc_count"))
    {
        // Not stored; recognised in the calling function.
        return true;
    }
    else if (name == wxT("name_counter"))
    {
        m_currentId = attribute.GetLong();
        return true;
    }
    else if (name == wxT("html_path"))
    {
        m_htmlPath = attribute.GetString();
        return true;
    }
    else if (name == wxT("title"))
    {
        m_title = attribute.GetString();
        return true;
    }
    else if (name == wxT("author"))
    {
        m_author = attribute.GetString();
        return true;
    }
    else if (name == wxT("description"))
    {
        m_description = attribute.GetString();
        return true;
    }
    else
    {
        // If any of the modules recognises the attribute,
        // return true
        pxModuleList::Node *node;
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (node->GetData()->ProjectRecogniseAttribute(this, attribute))
                return true;
        }
    }

    return false;
}

/// Called to display the project in the tree when first
/// loaded.
bool pxProject::DisplayProject()
{
    // Don't display if not added in the project manager, since we might
    // be opening a project silently to e.g. copy some of its contents.
    if (pxGetProjectManager().ProjectExists(this))
    {
        // Add items to the tree
        pxGetProjectManager().AssociateDocument(GetProjectRootNode(), pxGetProjectManager().GetRootNode());
        
        wxFrame* frame = pxGetProjectManager().GetMainFrame();
        if (frame && pxGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame))
        {
            pxGetProjectManager().DisplayDocument(GetProjectRootNode(), pxGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame));
            pxGetProjectManager().ExpandDocument(GetProjectRootNode());
        }
    }
    
    return true;
}


/// Called to initialize a new project and display
/// it. Calls OnNewProject.
bool pxProject::InitNewProject(const wxString& filename, pxDocumentData* data)
{
    SetFilename(filename);

    // File locking
    if (pxGetProjectManager().GetUseFileLocking())
    {
        if (!pxGetProjectManager().CheckForLock(this, filename))
            return false;
    }

    // Give modules a chance to do something after the
    // project object has been created.
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnProjectCreate(this);
    }
        
    wxString tempFilename;
    if (pxGetProjectManager().GetTemporaryEditingFile(filename, tempFilename) && !tempFilename.IsEmpty() && tempFilename != filename)
    {
        SetTempFilename(tempFilename);
    }

    if (!GetProjectStorage()->NewProject(& pxGetProjectManager(), this, filename, data))
        return false;

    // Give the modules a chance to do special
    // processing, or veto the project.
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectNewPre(this, filename))
            return false;
    }
    
    // Give a chance for special processing
    OnNewProject();

    // Create special documents
    // DEPRECATED - use modules for this.
    CreateSpecialDocuments();

    // Add items to the tree
    pxGetProjectManager().AssociateDocument(GetProjectRootNode(), pxGetProjectManager().GetRootNode());

    wxFrame* frame = pxGetProjectManager().GetMainFrame();
    if (frame && pxGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame))
        pxGetProjectManager().DisplayDocument(GetProjectRootNode(), pxGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame));

    if (GetProjectRootNode()->GetChildren().GetCount() > 0)
        pxGetProjectManager().ExpandDocument(GetProjectRootNode());

    // Give the modules a chance to do special
    // processing, or veto the project.
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        if (!node->GetData()->OnProjectNewPost(this, filename))
            return false;
    }
    
    if (!GetTempFilename().IsEmpty())
    {
        pxGetProjectManager().GetAutoSaveRegistry().AddRelocated(GetFilename(), GetTempFilename());
        pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();
    }

    return true;
}

// Override to create an object derived from pxProjectRootNode.
pxDocument* pxProject::CreateRootNode()
{
    pxProjectRootNode* doc = new pxProjectRootNode();
    doc->SetTemplate(pxGetProjectManager().FindTemplateByInfo(doc->GetClassInfo(), this));
    doc->SetId(this->AllocateNewId());
    return doc;
}

// Override to create an object derived from pxDataRootNode.
pxDocument* pxProject::CreateDataRootNode()
{
    pxDataDocument* doc = new pxDataDocument();
    doc->SetTemplate(pxGetProjectManager().FindTemplateByInfo(doc->GetClassInfo(), this));
    doc->SetId(this->AllocateNewId());
    return doc;
}

// The full folder path in which documents
// can be placed
wxString pxProject::GetProjectFolder() const
{
    wxString filename = GetFilename();
    wxASSERT_MSG( filename != wxEmptyString, _T("Filename should not be empty in GetProjectFolder"));

    if (pxGetProjectManager().GetSeparateDataFolder())
    {
        pxStripExtension(filename);
        filename += wxT(".dat");
    }
    else
    {
        filename = wxPathOnly(filename);
    }

    return filename;
}

// The full path of a note filename, with folder path prepended
wxString pxProject::GetFullPath(const wxString& filename) const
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
wxString pxProject::GenerateDocumentId()
{
    m_currentId ++;
    wxString num;
    num.Printf(_T("%ld"), m_currentId);

    int len = num.Len();

    if (len < 4)
        num.Pad(4 - len, _T('0'), false); // Pad from left

    return num;
}

// Generate id strings e.g. "0001"
wxString pxProject::GenerateHTMLId()
{
    m_currentHTMLId ++;
    wxString num;
    num.Printf(_T("%ld"), m_currentHTMLId);

    int len = num.Len();

    if (len < 4)
        num.Pad(4 - len, _T('0'), false); // Pad from left

    return num;
}

// Generate a suitable filename for a document
wxString pxProject::GenerateDocumentFilename(const wxString& root, const wxString& ext)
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
wxString pxProject::GenerateHTMLFilename(const wxString& root, const wxString& ext)
{
    return root + GenerateHTMLId() + wxString(_T(".")) + ext;
}

// Get name (at present by stripping extension and path from the filename)
wxString pxProject::GetProjectName() const
{
    if (!m_title.IsEmpty())
        return m_title;
    else
    {
        wxString title = GetFilename();
        title = wxFileNameFromPath(title);
        pxStripExtension(title);
        return title;
    }
}

// Add to add/delete lists
void pxProject::AppendToAddList(const wxString& filename)
{
    m_addList.Add(filename);
}

void pxProject::AppendToDeleteList(const wxString& filename)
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
void pxProject::RemoveFromDeleteList(const wxString& filename)
{
#ifdef __WXMSW__
    // Case insensitivity
    if (m_deleteList.Index(filename.Lower()) != wxNOT_FOUND)
        m_deleteList.Remove(filename.Lower());
#else
    if (m_deleteList.Index(filename) != wxNOT_FOUND)
        m_deleteList.Remove(filename);
#endif
}

/// Remove from the add list.
void pxProject::RemoveFromAddList(const wxString& filename)
{
#ifdef __WXMSW__
    // Case insensitivity
    if (m_addList.Index(filename.Lower()) != wxNOT_FOUND)
        m_addList.Remove(filename.Lower());
#else
    if (m_addList.Index(filename) != wxNOT_FOUND)
        m_addList.Remove(filename);
#endif
}

void pxProject::ClearAddList()
{
    m_addList.Clear();
}

void pxProject::ClearDeleteList()
{
    m_deleteList.Clear();
}

// Remove files added in this session (called if closed without
// saving the project file)
void pxProject::RemoveAddedFiles()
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

void pxProject::RemoveDeletedFiles()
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

// Purge all to-delete objects from the database, or just the children of the given document.
bool pxProject::PurgeDeletingObjects(pxDocument* childrenOnly)
{
    return GetProjectStorage()->PurgeDeletingObjects(this, childrenOnly);
}

void pxProject::AddView(pxView* view)
{
    pxGetProjectManager().AddView(view);
}

void pxProject::RemoveView(pxView* view)
{
    pxGetProjectManager().RemoveView(view);
}

// Clean the project (delete unnecessary files)
bool pxProject::Clean(const wxArrayString& exceptionExtensions, wxWindow* parent)
{
    wxString projectTerm = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_PROJECT);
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

    wxString title(pxGetProjectManager().GetAppTitle());
    title += wxT(" ");
    title += _("Maintenance");

    wxString projectName = GetProjectName();

    if (filesToCleanUp.GetCount() == 0)
    {
        wxString msg(wxString::Format(_("There were no files to clean up in %s."), projectName.c_str()));
        pxGetProjectManager().MsgBox(msg, title, wxOK|wxICON_INFORMATION, parent);
    }
    else
    {
        wxString msg(wxString::Format(_("Orphan files were found in project %s:"), projectName.c_str()));
        msg += _T("\n\n");
        msg += filesStr;
        msg += wxT("\n\n");
        msg += _("Delete these files (Yes), add to project (No), or do nothing (Cancel)?\nYou will be prompted for which files to delete or add, with a chance to cancel.");
        int ans = pxGetProjectManager().MsgBox(msg, title, wxYES_NO|wxCANCEL|wxICON_QUESTION, parent);

        wxArrayString chosenFiles;

        if (ans != wxCANCEL)
        {
            wxString msg;
            if (ans == wxYES)
                msg = _("Which files do you wish to remove?");
            else
                msg = _("Which files do you wish to recover?");

            wxMultiChoiceDialog dialog(parent, msg, _("Project Cleanup"), filesToCleanUp);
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
                            pxGetProjectManager().MsgBox(_("See the folder 'Recovered Files' for the recovered files."), title, wxOK|wxICON_INFORMATION, parent);
                            return true;
                        }
                    }
                }
            }
        }
    }

    return true;
}

bool pxProject::Clean(wxWindow* parent)
{
    wxArrayString exceptions;
    return Clean(exceptions, parent);
}

// Find the document for the given filename
pxDocument* pxProject::FindDocumentForFilename(const wxString& filename)
{
    if (m_projectRootNode)
        return FindDocumentForFilename(m_projectRootNode, filename);
    else
        return (pxDocument*) NULL;
}

pxDocument* pxProject::FindDocumentForFilename(pxDocument* doc, const wxString& filename)
{
    if (doc->GetFilename().CmpNoCase(filename) == 0)
        return doc;
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        pxDocument* found = FindDocumentForFilename(child, filename);
        if (found)
            return found;
        node = node->GetNext();
    }
    return (pxDocument*) NULL;
}

bool pxProject::ToBeDeleted(const wxString& filename) const
{
    int i;
    int n = m_deleteList.GetCount();
    for (i = 0; i < n; i++)
    {
        wxString file(m_deleteList[i]);
        file = wxFileNameFromPath(file);

        if (filename.CmpNoCase(file) == 0)
            return true;
    }

    if (pxGetProjectManager().GetClipboardProject() == this)
    {
        pxDocument* clipDoc = pxGetProjectManager().GetTreeClipboard();
        if (clipDoc && (filename.CmpNoCase(clipDoc->GetFilename()) == 0))
            return true;
    }

    return false;
}

// Find the document with the given title
pxDocument* pxProject::FindDocumentForTitle(const wxString& title, bool recurse)
{
    if (m_projectRootNode)
        return FindDocumentForTitle(0, m_projectRootNode, title, recurse);
    else
        return (pxDocument*) NULL;
}

pxDocument* pxProject::FindDocumentForTitle(int level, pxDocument* doc, const wxString& title, bool recurse)
{
    if (doc->GetName().CmpNoCase(title) == 0)
        return doc;

    if (!recurse && (level == 1))
        return (pxDocument*) NULL;

    int level1 = level + 1;
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        pxDocument* found = FindDocumentForTitle(level1, child, title, recurse);
        if (found)
            return found;
        node = node->GetNext();
    }
    return (pxDocument*) NULL;
}

// Find the document with the given id
pxDocument* pxProject::FindDocumentForId(long id)
{
    return pxGetProjectManager().FindDocumentById(id, GetProjectRootNode());
}

// Find modified documents
bool pxProject::FindModifiedDocuments(pxDocumentPtrArray& docs, bool onlyRequiringPrompt)
{
    pxDocument* root = GetProjectRootNode();
    pxDocument* doc = root;

    while (doc)
    {
        if (doc->ShouldSave() && doc->IsModified() && (!onlyRequiringPrompt || doc->MustPromptToSave()))
        {
            docs.Add(doc);
        }

        doc = pxGetProjectManager().FindNextDocument(doc, root);
    }

    return true;
}

// Add the files as children of the given document, creating new notes as
// appropriate.
bool pxProject::AddFilesToDocument(pxDocument* doc, const wxArrayString& files)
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

        pxDocument* newDoc = (pxDocument*) NULL;

        // Find document templates that recognises the extension.
        pxDocumentTemplate *docTempl = pxGetProjectManager().FindTemplateByExtension(ext, this);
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
            pxGetProjectManager().AssociateDocument(newDoc, doc);
        }
    }

    return true;
}

// Recover these files as documents
bool pxProject::RecoverFiles(const wxArrayString& files)
{
    SetAllModified(true);

    wxASSERT_MSG( (m_projectRootNode != NULL), _T("Project root node must be non-NULL."));
    pxDocument* parent = FindDocumentForTitle(_("Recovered Files"), false);

    if (!parent)
    {
        parent = new pxTextFolderDocument(_("Recovered Files"));

        m_projectRootNode->AddChild(parent);
        parent->SetProject(this);
        parent->CreateNewDocument(pxNEW_DOCUMENT_QUIET, NULL);

        pxGetProjectManager().AssociateDocument(parent, m_projectRootNode);
    }

    bool success = AddFilesToDocument(parent, files);
    pxGetProjectManager().ExpandDocument(parent);

    return success;
}

bool pxProject::ExportHTML()
{
    ResetHTMLId();

    if (m_htmlPath == wxEmptyString)
    {
        SetIndexModified(true);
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
            return false;

        if (m_htmlPath != path)
        {
            SetIndexModified(true);
            m_htmlPath = path;
        }

        if (!wxDirExists(path))
        {
            if (!wxMkdir(path))
            {
                pxGetProjectManager().MsgBox(_("Sorry, could not create this folder."), _("HTML Export Problem"),
                    wxOK|wxICON_EXCLAMATION);
                return false;
            }
        }

        wxBusyCursor busy;

        if (!this->SaveDocuments()) // Save any modified documents
            return false;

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
        wxString projectIcon(pxGetApp().GetFullAppPath("project.gif"));
        wxString projectIcon2(path + "/project.gif");

        wxString urlIcon(pxGetApp().GetFullAppPath("url.gif"));
        wxString urlIcon2(path + "/url.gif");

        wxString textIcon(pxGetApp().GetFullAppPath("text.gif"));
        wxString textIcon2(path + "/text.gif");

        wxString imageIcon(pxGetApp().GetFullAppPath("image.gif"));
        wxString imageIcon2(path + "/image.gif");

        wxString folderIcon(pxGetApp().GetFullAppPath("folder.gif"));
        wxString folderIcon2(path + "/folder.gif");

        wxString logoIcon(pxGetApp().GetFullAppPath("logo.jpg"));
        wxString logoIcon2(path + "/logo.jpg");

        wxString tbBackground(pxGetApp().GetFullAppPath("tbbkgrnd.gif"));
        wxString tbBackground2(path + "/tbbkgrnd.gif");

        wxCopyFile(projectIcon, projectIcon2);
        wxCopyFile(urlIcon, urlIcon2);
        wxCopyFile(textIcon, textIcon2);
        wxCopyFile(imageIcon, imageIcon2);
        wxCopyFile(folderIcon, folderIcon2);
        wxCopyFile(logoIcon, logoIcon2);
        wxCopyFile(tbBackground, tbBackground2);
#endif

        pxViewHTMLFile(indexFilename);

        return true;
    }
    else
        return false;
}

bool pxProject::ExportHTMLOutputIndex(const wxString& filename)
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
    return true;
}

bool pxProject::ExportHTMLOutputToolbarHeader(wxTextOutputStream& stream)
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

    return true;
}

bool pxProject::ExportHTMLOutputToolbarFooter(wxTextOutputStream& stream)
{
    stream << _T("</FONT>\n");
    stream << _T("</TD>\n");
    stream << _T("</TR>\n");
    stream << _T("</TABLE>\n");
    stream << _T("</BODY>\n");
    stream << _T("</HTML>\n");
    return true;
}

bool pxProject::ExportHTMLOutputFrontPage(const wxString& filename)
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

    stream << _("Generated by ") << pxGetProjectManager().GetAppTitle() << _T(", ") << wxString(wxNow()) << _T("<p>\n");
    stream << _T("<a href=\"") << pxGetProjectManager().GetAppURL() << _T("\" target=_new>") << pxGetProjectManager().GetAppURL() << _T("</a><P>\n\n");
//    stream << _T("<HR NOSHADE COLOR=\"#000000\">\n");

    stream << _T("</FONT></BODY></HTML>\n");

    return true;
}

void pxProject::ExportHTMLGenerateNotes(pxDocument* doc, wxTextOutputStream& toolbarStream,
                                        const wxString& path)
{
    if (!doc->IsKindOf(CLASSINFO(pxProjectRootNode)))
    {
        wxString filename(GenerateHTMLFilename(_T("note"), _T("htm")));
        wxString fullPath(path + wxString(_T("/")) + filename);
        
        wxFileOutputStream* fstream = new wxFileOutputStream(fullPath);
        m_currentHTMLNoteFilename = fullPath;

        {
            wxTextOutputStream stream(*fstream);
            
            doc->GenerateHTMLHeader(stream);
            doc->GenerateHTMLBody(stream, NULL);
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
            pxDocument* childDoc = (pxDocument*) node->GetData();

            ExportHTMLGenerateNotes(childDoc, toolbarStream, path);

            node = node->GetNext();
        }
        toolbarStream << _T("</dl>\n");
    }
}

// Count the number of documents in this project
int pxProject::GetCount()
{
    int count = 0;
    CountDocuments(GetDataRootNode(), count);
    CountDocuments(GetProjectRootNode(), count);

    return count;
}

void pxProject::CountDocuments(pxDocument* doc, int& count)
{
    count ++;
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        
        CountDocuments(childDoc, count);
        
        node = node->GetNext();
    }
}

// Add special initialisation when project is first created
bool pxProject::CreateSpecialDocuments()
{
    return true;
}

/// Refresh the project title shown in the tree.
void pxProject::RefreshProjectTitle()
{
    pxDocument* rootDoc = GetProjectRootNode();

    wxString title(rootDoc->GetEffectiveName());

    // Will be done by RefreshHeader
    pxGetProjectManager().GetNavigator()->UpdateDocumentLabel(rootDoc);

    if (rootDoc->GetListItem() > -1)
    {
        wxListItem info;
        info.m_text = title;
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
        info.m_itemId = rootDoc->GetListItem();
        info.m_col = 0;
        info.m_image = pxGetProjectManager().GetListCtrl()->GetNamedImageList().FindIconIndex(rootDoc->GetIconName());
        info.m_data = (long) 0;
        
        pxGetProjectManager().GetListCtrl()->SetItem(info);
    }
    if (rootDoc->GetView())
    {
        rootDoc->GetView()->RefreshHeader();
        if (!rootDoc->GetView()->GetDocked())
        {
            if (pxGetProjectManager().GetAutoSetFrameTitle())
                rootDoc->GetView()->GetUndockedFrame()->SetTitle(pxGetProjectManager().GetFrameTitle(rootDoc));
        }
        else
        {
            if (pxGetProjectManager().GetAutoSetFrameTitle())
                ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(pxGetProjectManager().GetFrameTitle(rootDoc));
        }
    }
    pxGetProjectManager().RefreshTitles();
}

// Fills an array of document ids to give a document ordering
void pxProject::GetDocumentOrdering(wxArrayInt& arr)
{
    pxDocument* doc = GetProjectRootNode();
    while (doc)
    {
        arr.Add(doc->GetId());
        doc = pxGetProjectManager().FindNextDocument(doc, GetProjectRootNode());
    }
}

#if 0
// NB if we use this, we lose connection between id and object in database.
// So don't allocate explicitly any more - all objects should now have
// a unique identifier.
void pxProject::AssignUniqueIdentifiers()
{
    int id = 0;
    AssignUniqueIdentifiers(GetProjectRootNode(), id);
}

/// Generate unique identifiers for all documents
void pxProject::AssignUniqueIdentifiers(pxDocument* doc, int& id)
{
    if (!doc)
        doc = GetProjectRootNode();

    doc->SetId(id);
    id ++;

    wxList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        AssignUniqueIdentifiers(child, id);
        node = node->GetNext();
    }
}
#endif

/*!
 * A store for all a project's client data
 */

/// Clear all the data
void pxProjectClientDataStore::Clear()
{
    m_projectClientData.DeleteContents(true);
    m_projectClientData.Clear();
    m_projectClientData.DeleteContents(false);
}

/// Get the data for the class info, if any
wxObject* pxProjectClientDataStore::GetClientData(wxClassInfo* info) const
{
    pxProjectClientData* data = GetClientDataInternal(info);
    if (data)
        return data->GetClientData();
    else
        return NULL;
}

/// Get the data for the class info, if any
pxProjectClientData* pxProjectClientDataStore::GetClientDataInternal(wxClassInfo* info) const
{
    wxObjectList::compatibility_iterator node = m_projectClientData.GetFirst();
    while (node)
    {
        pxProjectClientData* data = (pxProjectClientData*) node->GetData();
        if (data->GetClientClass() == info)
            return data;

        node = node->GetNext();
    }
    return NULL;
}

/// Set the data for the class info
void pxProjectClientDataStore::SetClientData(wxClassInfo* info, wxObject* clientData)
{
    pxProjectClientData* data = GetClientDataInternal(info);
    if (data)
    {
        if (data->GetClientData() != clientData)
            delete data->GetClientData();
        data->SetClientData(clientData);
    }
    else
    {
        m_projectClientData.Append(new pxProjectClientData(clientData, info));
    }
}

/// Destroy the data for the class info
void pxProjectClientDataStore::DestroyClientData(wxClassInfo* info)
{
    pxProjectClientData* data = GetClientDataInternal(info);
    if (data)
    {
        m_projectClientData.DeleteObject(data);
        delete data;
    }
}

#if pxUSE_NEW_XML_IO

///////////////////////// New XML implementation

//-----------------------------------------------------------------------------
//  xml support routines
//-----------------------------------------------------------------------------

bool pxProject::HasParam(wxXmlNode* node, const wxString& param)
{
    return (GetParamNode(node, param) != NULL);
}

wxXmlNode *pxProject::GetParamNode(wxXmlNode* node, const wxString& param)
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


wxString pxProject::GetNodeContent(wxXmlNode *node)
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


wxString pxProject::GetParamValue(wxXmlNode *node, const wxString& param)
{
    if (param.empty())
        return GetNodeContent(node);
    else
        return GetNodeContent(GetParamNode(node, param));
}

wxString pxProject::GetText(wxXmlNode *node, const wxString& param, bool WXUNUSED(translate))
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

#define pxNEWLINE wxT("\n")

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
    wxString buf;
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

bool pxProject::SaveIndexXML(wxOutputStream& stream)
{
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
        version.c_str(), fileEncoding.c_str(), pxNEWLINE);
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
    OutputString(stream, pxNEWLINE, NULL, NULL);
    
    // Write documents

    OutputIndentation(stream, level);
    OutputString(stream, wxT("<documents>"), convMem, convFile);
    
    WriteXMLDocuments(stream, convMem, convFile, GetProjectRootNode(), level+1);

    OutputIndentation(stream, level);
    OutputString(stream, wxT("</documents>"), convMem, convFile);
    OutputString(stream, pxNEWLINE, NULL, NULL);
    
    OutputString(stream, pxNEWLINE, NULL, NULL);
    OutputString(stream, wxT("</anthemion-project>") , NULL, NULL);
    OutputString(stream, pxNEWLINE, NULL, NULL);

    if (deleteConvFile)
        delete convFile;

#if defined(__WXMAC__) && !wxCHECK_VERSION(2,9,0)
    wxFileName fn(GetFilename()) ;
    fn.MacSetDefaultTypeAndCreator() ;
#endif

    return true;
}

bool pxProject::WriteXMLProjectAttributes(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, int level)
{
    OutputIndentation(stream, level);
    OutputString(stream, wxT("<header>"), convMem, convFile);
    
    pxVariantArray projectAttributes;
    EnumerateAttributes(projectAttributes);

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
bool pxProject::WriteXMLDocuments(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, pxDocument* doc, int indent)
{
    OutputIndentation(stream, indent);
    OutputString(stream, wxT("<document>"), convMem, convFile);
    
    pxVariantArray attributes;
    doc->EnumerateAttributes(attributes);

    // Remove "parent" tag: should not be used when saving XML.
    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
    {
        if (attributes[i].GetName() != wxT("parent"))
            WriteXMLAttribute(stream, convMem, convFile, attributes[i], indent+1);
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        
        WriteXMLDocuments(stream, convMem, convFile, childDoc, indent+1);
        
        node = node->GetNext();
    }

    OutputIndentation(stream, indent);
    OutputString(stream, wxT("</document>"), convMem, convFile);

    return true;
}

#if 0
static inline bool IsWhiteSpace(wxChar ch)
{
    return ch == wxT(' ') || ch == wxT('\n') || ch == wxT('\r') || ch == wxT('\t');
}
#endif

bool pxProject::WriteXMLAttribute(wxOutputStream& stream, wxMBConv* convMem, wxMBConv* convFile, const wxVariant& variant, int level)
{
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

    return true;    
}

bool pxProject::ReadIndexXML(wxInputStream& stream)
{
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

bool pxProject::ReadXMLProjectAttributes(wxXmlNode* node)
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

bool pxProject::ReadXMLDocuments(wxXmlNode* node, pxDocument* parent, bool isData)
{
    wxString typeName, title, dateStr, filename;
    pxVariantArray attributes;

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
        pxDocument* doc = NULL;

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
            pxDocumentTemplate* docTempl = pxGetProjectManager().FindTemplateByType(typeName, this);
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

bool pxProject::ReadXMLAttribute(wxXmlNode* node, wxVariant& variant)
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
    // pxUSE_NEW_XML_IO

static void InvalidateAllIds(pxDocument* doc)
{
    doc->SetNavigatorItem(NULL);
    wxList children;
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        InvalidateAllIds(child);
        node = node->GetNext();
    }
}

/// Sort by title
bool pxProject::SortByTitle(pxDocument* parentDoc, bool includeFolders, bool alphabetical)
{
    if (parentDoc->GetChildren().GetCount() == 0)
        return false;

    wxStringSorter::SetOrdering(wxStringSorter::Alphabetical);

    wxList children;
    wxObjectList::compatibility_iterator node = parentDoc->GetChildren().GetFirst();
    while (node)
    {
        wxObjectList::compatibility_iterator next = node->GetNext();
        pxDocument* child = (pxDocument*) node->GetData();

        if (includeFolders || !child->IsFolder())
        {
            children.Append(child);
            parentDoc->GetChildren().DeleteObject(child);

            if (child->GetNavigatorItem())
            {
                pxGetProjectManager().GetNavigator()->DeleteItem(child->GetNavigatorItem());

                InvalidateAllIds(child);
            }
        }

        node = next;
    }

    node = children.GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        wxString title(child->GetName());
        bool inserted = false;
    
        wxObjectList::compatibility_iterator node2 = parentDoc->GetChildren().GetFirst();
        while (node2)
        {
            pxDocument* childDoc = (pxDocument*) node2->GetData();
            wxString childName = childDoc->GetName();
            //if (title < childName)
            if ((alphabetical && wxStringSorter::Cmp(title, childName) < 0) ||
                (!alphabetical && wxStringSorter::Cmp(title, childName) > 0))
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

    pxGetProjectManager().AssociateDocument(parentDoc, parentDoc->GetParent());

    if (children.GetCount() > 0)
        SetAllModified(true, true);

    return true;
}

/// Adds a handler to the end
void pxProject::AddHandler(pxProjectStorageHandler *handler)
{
    sm_handlers.Append(handler);
}

/// Inserts a handler at the front
void pxProject::InsertHandler(pxProjectStorageHandler *handler)
{
    sm_handlers.Insert( handler );
}

/// Removes a handler
bool pxProject::RemoveHandler(pxProjectStorageHandler *handler)
{
    sm_handlers.DeleteObject(handler);
    delete handler;
    return true;
}

/// Finds a handler by filename
pxProjectStorageHandler* pxProject::FindHandler(const wxString& filename)
{
    wxList::compatibility_iterator node = sm_handlers.GetFirst();
    while (node)
    {
        pxProjectStorageHandler *handler = (pxProjectStorageHandler*)node->GetData();
        if (handler->HandlesProject(filename))
            return handler;

        node = node->GetNext();
    }
    return NULL;
}

void pxProject::CleanUpHandlers()
{
    wxList::compatibility_iterator node = sm_handlers.GetFirst();
    while (node)
    {
        pxProjectStorageHandler* handler = (pxProjectStorageHandler*)node->GetData();
        wxList::compatibility_iterator next = node->GetNext();
        delete handler;
        node = next;
    }

    sm_handlers.Clear();
}

wxString pxProject::MakeNameFromFileName(const wxString& filename, bool stripExt)
{
    wxString name = wxFileNameFromPath(filename);
    if (stripExt)
        FileUtilities::StripExtension(name);
    return name;
}

// View project properties - default implementation
bool pxProject::ViewProjectProperties(wxWindow* parent)
{
    wxString msg;
    msg = _("Project name: ");
    msg += GetProjectName();
    msg += wxT("\n");
    msg += _("Filename: ");
    msg += GetFilename();
    pxGetProjectManager().MsgBox(msg, _("Project Properties"), wxOK|wxICON_INFORMATION, parent);

    return true;
}

// Compact the project
bool pxProject::Compact(wxULongLong& beforeSize, wxULongLong & afterSize)
{
    beforeSize = 0;
    afterSize = 0;

    wxString filename = GetFilename();
    if (!GetTempFilename().IsEmpty())
        filename = GetTempFilename();

    beforeSize = wxFileName(filename).GetSize();

    wxBusyCursor busy;
    if (GetProjectStorage())
    {
        if (IsContentModified() || IsIndexModified())
            Save(pxSAVE_QUIET);

        bool success = GetProjectStorage()->Compact(& pxGetProjectManager(), this);
        afterSize = wxFileName(filename).GetSize();
        return success;
    }
    else
        return false;
}

void pxProject::SetReadOnly(bool readOnly)
{
    if (readOnly == m_readOnly)
        return;

    m_readOnly = readOnly;

    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->OnChangeReadOnly(this, m_readOnly);
    }
}

wxCommandProcessor* pxProject::CreateCommandProcessor()
{
    return new wxCommandProcessor;
}

int pxProjectCommand::sm_suppressUndoCount = 0;

pxProjectCommand::pxProjectCommand(const wxString& name, bool ignoreFirst): wxCommand(true, name)
{
    Init();
    m_ignoreFirst = ignoreFirst;
}

pxProjectCommand::pxProjectCommand(const wxString& name, pxProjectCommandStateBase* state, bool ignoreFirst):
    wxCommand(true, name)
{
    m_ignoreFirst = ignoreFirst;
    m_states.Add(state);
}

bool pxProjectCommand::Do()
{
    // If ignoring first, do it for all.
    // But if not, see if individual states are ignoring first.
    if (m_ignoreFirst)
    {
        m_ignoreFirst = false;
        return true;
    }

    size_t i;
    for (i = 0; i < m_states.GetCount(); i++)
    {
        pxProjectCommandStateBase* state = m_states[i];
        if (state->GetIgnoreFirst())
            state->SetIgnoreFirst(false);
        else
            state->Do(this);
    }

    return true;
}

bool pxProjectCommand::Undo()
{
    int i;
    for (i = (int) m_states.GetCount()-1; i >= 0; i--)
    {
        pxProjectCommandStateBase* state = m_states[i];
        state->Undo(this);
    }

    return true;
}

void pxProjectCommand::DeleteStates()
{
    size_t i;
    for (i = 0; i < m_states.GetCount(); i++)
    {
        pxProjectCommandStateBase* state = m_states[i];
        delete state;
    }
    m_states.Clear();
}

void pxProjectCommand::BeginSuppressUndo()
{
    sm_suppressUndoCount ++;
}

void pxProjectCommand::EndSuppressUndo()
{
    sm_suppressUndoCount --;
}

bool pxProjectCommand::SuppressingUndo()
{
    return sm_suppressUndoCount > 0;
}

// Sets the command name, which surprisingly is not in wxWidgets API.
void pxProjectCommand::SetCommandName(const wxString& name)
{
    m_commandName = name;
}

IMPLEMENT_CLASS(pxProjectCommandStateBase, wxObject)
IMPLEMENT_CLASS(pxProjectCommandState, pxProjectCommandStateBase)

pxProjectCommandState::pxProjectCommandState(int cmd, pxProject* project, pxDocument* document, bool ignoreFirst):
    pxProjectCommandStateBase(cmd, ignoreFirst)
{
    Init();

    m_cmd = cmd;
    m_project = project;
    m_document = document;
    m_documentId = document->GetId();

    if (document->GetParent())
        m_parentDocumentId = document->GetParent()->GetId();
    pxDocument* siblingDoc = m_document->FindNextSibling();
    if (siblingDoc)
        m_nextDocumentId = siblingDoc->GetId();
}

pxProjectCommandState::pxProjectCommandState(int cmd, pxProject* project, pxDocument* document, pxDocument* parent, pxDocument* sibling, bool ignoreFirst):
    pxProjectCommandStateBase(cmd, ignoreFirst)
{
    Init();

    m_project = project;
    m_document = document;
    m_documentId = document->GetId();

    if (cmd == Move)
    {
        // For a Move, we get the parent and sibling from the existing 'document' position,
        // and use parent and sibling parameters for the target position.
        if (document->GetParent())
            m_parentDocumentId = document->GetParent()->GetId();
        if (document->FindNextSibling())
            m_nextDocumentId = document->FindNextSibling()->GetId();

        if (parent)
            m_parentDocumentIdTarget = parent->GetId();
        if (sibling)
            m_nextDocumentIdTarget = sibling->GetId();
    }
    else
    {
        if (parent)
            m_parentDocumentId = parent->GetId();
        if (sibling)
            m_nextDocumentId = sibling->GetId();
    }
}

pxProjectCommandState::~pxProjectCommandState()
{
    // Anything else we have to do before deleting?
    // Problem: say we cut a child document A. Then we cut parent document B.
    // When we close the project, will we delete the parent first, or the child?
    // Depends on the order of clearing the commands. Actually it will be OK, because
    // a 'cut' document is always unlinked.

    if (GetCmd() == ApplyFileState || GetCmd() == InsertFileState || GetCmd() == DeleteFileState)
    {
        // This command only references a document and should not delete it,
        // only the state stored in a file.
        if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
            wxRemoveFile(m_storageFile);
    }
    else
    {
        // If not active (used in the project), it can be deleted.
        if (m_document && !m_documentIsActive)
            m_document->DeleteDocument(pxDELETE_DOC_FORCE|pxDELETE_DOC_REMOVE_FILE);
    }
}

void pxProjectCommandState::Init()
{
    m_project = NULL;
    m_document = NULL;
    m_ignoreFirst = false;
    m_documentIsActive = true;
    m_parentDocumentId = -1;
    m_nextDocumentId = -1;
    m_parentDocumentIdTarget = -1;
    m_nextDocumentIdTarget = -1;
    m_documentId = -1;
}

bool pxProjectCommandState::Do(pxProjectCommand* cmd)
{
    switch (m_cmd)
    {
    case Insert:
        {
            // This kind of command stores the actual document and is OK so long as we
            // don't mix it with other types of command that creates and reads in the whole document again
            pxDocument* document = m_document;
            if (!document)
                document = m_project->FindDocumentForId(m_documentId);
            
            // This version of insert uses m_document to store the state.
            if (document)
            {
                pxDocument* parent = m_project->FindDocumentForId(m_parentDocumentId);
                pxDocument* sibling = m_nextDocumentId == -1 ? NULL : m_project->FindDocumentForId(m_nextDocumentId);

                if (parent)
                {
                    // Get back any data we had stored on disk or in memory temporarily
                    //m_document->RestoreFromMemoryRecursive(m_project);
                    document->Attach(parent, sibling, m_project);
                    m_documentIsActive = true;

                    pxSerialisationHelper::SaveToProject(m_project, document);

                    //pxGetProjectManager().ShowDocument(m_document, true);
                    //pxGetProjectManager().GetNavigator()->EnsureDocumentVisible(m_document);

                    document->RefreshParentDisplay();

                    m_project->OnModifyStructure();
                }
            }

            break;
        }
    case InsertFileState:
        {
            // This version of insert uses a file to store the state, unless we only have a document pointer
            // to begin with.
            pxDocument* doc = NULL;
            if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
            {
                doc = pxSerialisationHelper::UnserialiseDocuments(m_project, m_storageFile);
                wxRemoveFile(m_storageFile);
                m_storageFile = wxEmptyString;
            }
            else
            {
                // Document might be passed initially and needs to be used
                // because it's not yet in the project.
                // After that, the pointer must not be used, because Undo/Redo
                // may create a different pointer.
                doc = m_document;
                m_document = NULL;
                if (!doc)
                    doc = m_project->FindDocumentForId(m_documentId);
            }

            if (doc)
            {
                wxASSERT(doc->GetId() == m_documentId);

                pxDocument* parent = m_project->FindDocumentForId(m_parentDocumentId);
                pxDocument* sibling = m_nextDocumentId == -1 ? NULL : m_project->FindDocumentForId(m_nextDocumentId);

                if (parent)
                {
                    //m_document = doc;
                    m_document = NULL;
                    m_documentId = doc->GetId();

                    doc->Attach(parent, sibling, m_project);
                    m_documentIsActive = true;

                    pxSerialisationHelper::SaveToProject(m_project, doc);

                    //pxGetProjectManager().ShowDocument(doc, true);
                    //pxGetProjectManager().GetNavigator()->EnsureDocumentVisible(doc);

                    doc->RefreshParentDisplay();

                    m_project->OnModifyStructure();
                }
            }
            break;
        }
    case Delete:
        {
            wxASSERT(m_document != NULL);

            if (m_document)
            {
                pxDocument* parent = m_document->GetParent();

                if (!m_document->IsLoaded())
                    m_document->Load();

                m_document->Detach(pxDETACH_KEEP_DATA);
                m_documentIsActive = false;

                wxASSERT(m_document->IsLoaded());

                // Store data we don't want deleted when saving the project
                m_document->SaveToMemoryRecursive(m_project);

                if (parent && parent->GetView())
                    parent->GetView()->UpdateDisplay();

                m_project->OnModifyStructure();
            }
            break;
        }
    case DeleteFileState:
        {
            // Uses a file instead of keeping the document(s) in memory.
            //wxASSERT(m_document != NULL);

            pxDocument* document = m_document;
            if (!document)
                document = m_project->FindDocumentForId(m_documentId);

            if (document)
            {
                if (!document->IsLoaded())
                    document->Load();

                pxDocument* parent = document->GetParent();

                document->Detach(pxDETACH_KEEP_DATA);
                
                m_document = NULL;
                m_documentIsActive = false;

                wxASSERT(!document->ShouldSave() || document->IsLoaded());

                if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
                    wxRemoveFile(m_storageFile);
                else
                    m_storageFile = wxFileName::CreateTempFileName(wxT("undodata"));

                if (pxSerialisationHelper::SerialiseDocuments(m_project, document, m_storageFile))
                {
                    pxSerialisationHelper::PrepareForDeletion(m_project, document);

                    // Recursively delete the document
                    document->DeleteDocument();
                }
                else
                    m_storageFile = wxEmptyString;

                if (parent && parent->GetView())
                    parent->GetView()->UpdateDisplay();

                m_project->OnModifyStructure();
            }

            break;
        }
    case Move:
        {
            pxDocument* document = m_document;
            if (!document)
                document = m_project->FindDocumentForId(m_documentId);

            pxDocument* targetParent = m_project->FindDocumentForId(m_parentDocumentIdTarget);
            pxDocument* targetSibling = (m_nextDocumentIdTarget == -1) ? NULL : m_project->FindDocumentForId(m_nextDocumentIdTarget);

            if (targetParent && document)
            {
                pxProjectNavigatorTree* treeNav = wxDynamicCast(pxGetProjectManager().GetNavigator(), pxProjectNavigatorTree);

                // Stop the tree switching around unnecessarily
                if (treeNav)
                    treeNav->GetTreeCtrl()->SetSuppressDisplay(true);

                document->Detach(pxDETACH_KEEP_DATA);
                document->Attach(targetParent, targetSibling, m_project);
                
                if (treeNav)
                    treeNav->GetTreeCtrl()->SetSuppressDisplay(false);

                pxGetProjectManager().ShowDocument(document, true);

                m_document = NULL;
            }

            long tmp = m_parentDocumentId;
            m_parentDocumentId = m_parentDocumentIdTarget;
            m_parentDocumentIdTarget = tmp;

            tmp = m_nextDocumentId;
            m_nextDocumentId = m_nextDocumentIdTarget;
            m_nextDocumentIdTarget = tmp;

            if (document)
                document->RefreshParentDisplay();

            m_project->OnModifyStructure();

            break;
        }
    case ApplyFileState:
        {
            pxDocument* document = m_document;
            if (!document)
                document = m_project->FindDocumentForId(m_documentId);

            if (document)
            {
                wxString tempFilename = wxFileName::CreateTempFileName(wxT("undodata"));
                pxDocumentLoader loader(document, false);
                if (document->IsModified())
                    document->Save(pxSAVE_QUIET);

                pxSerialisationHelper::Serialise(m_project, document, tempFilename);

                if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
                {
                    // Ensure that there are no dangling pointers when we replace
                    // the data
                    if (document->GetView())
                        document->GetView()->FinishEditing();

                    pxSerialisationHelper::Unserialise(m_project, document, m_storageFile);
                    document->SetLoaded(true);
                    document->SetModified(true);
                    // Don't cause TransferDataFromView to be called, or it'll
                    // override what we just put into the document.
                    document->Save(pxSAVE_QUIET|pxSAVE_NO_UPDATE_FROM_VIEW);
                    if (document->GetView())
                        document->GetView()->TransferDataToView(m_document);

                    FileUtilities::RenameOrCopyFile(tempFilename, m_storageFile);
                }
                else
                    m_storageFile = tempFilename;

                m_document = NULL;

                document->RefreshParentDisplay();
            }

            break;
        }
    case Unknown:
        {
            break;
        }
    }
    return true;
}

bool pxProjectCommandState::Undo(pxProjectCommand* cmd)
{
    switch (m_cmd)
    {
    case Insert:
        {
            // This version of insert uses m_document to store the state.
            wxASSERT(m_document != NULL);

            if (m_document)
            {
                pxDocument* parent = m_document->GetParent();

                if (!m_document->IsLoaded())
                    m_document->Load();

                m_document->Detach(pxDETACH_KEEP_DATA);
                m_documentIsActive = false;

                wxASSERT(!m_document->ShouldSave() || m_document->IsLoaded());

                // Store data we don't want deleted when saving the project
                m_document->SaveToMemoryRecursive(m_project);

                if (parent && parent->GetView())
                    parent->GetView()->UpdateDisplay();

                m_project->OnModifyStructure();
            }
            break;
        }
    case InsertFileState:
        {
            // This version of insert uses a file to store the state.
            //wxASSERT(m_document != NULL);

            pxDocument* document = m_document;
            if (!document)
                document = m_project->FindDocumentForId(m_documentId);

            if (document)
            {
                pxDocument* parent = document->GetParent();

                if (!document->IsLoaded())
                    document->Load();

                document->Detach(pxDETACH_KEEP_DATA);
                m_documentIsActive = false;
                m_document = NULL;

                wxASSERT(!document->ShouldSave() || document->IsLoaded());

                if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
                    wxRemoveFile(m_storageFile);
                else
                    m_storageFile = wxFileName::CreateTempFileName(wxT("undodata"));

                if (pxSerialisationHelper::SerialiseDocuments(m_project, document, m_storageFile))
                {
                    pxSerialisationHelper::PrepareForDeletion(m_project, document);

                    // Recursively delete the document
                    document->DeleteDocument();

                    if (parent && parent->GetView())
                        parent->GetView()->UpdateDisplay();

                    m_project->OnModifyStructure();
                }
                else
                    m_storageFile = wxEmptyString;
            }
            break;
        }
    case Delete:
        {
            wxASSERT(m_document != NULL);

            if (m_document)
            {
                pxDocument* parent = m_project->FindDocumentForId(m_parentDocumentId);
                pxDocument* sibling = m_nextDocumentId == -1 ? NULL : m_project->FindDocumentForId(m_nextDocumentId);

                if (parent)
                {
                    // Get back any data we had stored on disk or in memory temporarily
                    //m_document->RestoreFromMemoryRecursive(m_project);
                    m_document->Attach(parent, sibling, m_project);
                    pxSerialisationHelper::SaveToProject(m_project, m_document);
                    m_documentIsActive = true;

                    //pxGetProjectManager().ShowDocument(m_document, true);
                    //pxGetProjectManager().GetNavigator()->EnsureDocumentVisible(m_document);
                    m_document->RefreshParentDisplay();

                    m_project->OnModifyStructure();
                }
            }
            break;
        }
    case DeleteFileState:
        {
            // This version of delete uses a file to store the state, unless we only have a document pointer
            // to begin with.
            pxDocument* doc = NULL;
            if (!m_storageFile.IsEmpty() && wxFileExists(m_storageFile))
            {
                doc = pxSerialisationHelper::UnserialiseDocuments(m_project, m_storageFile);
                wxRemoveFile(m_storageFile);
                m_storageFile = wxEmptyString;
            }
            else
                doc = m_document;

            if (doc)
            {
                wxASSERT(doc->GetId() == m_documentId);

                m_document = NULL;
                pxDocument* parent = m_project->FindDocumentForId(m_parentDocumentId);
                pxDocument* sibling = m_nextDocumentId == -1 ? NULL : m_project->FindDocumentForId(m_nextDocumentId);

                if (parent)
                {
                    //m_document = doc;

                    doc->Attach(parent, sibling, m_project);
                    m_documentIsActive = true;

                    pxSerialisationHelper::SaveToProject(m_project, doc);

                    //pxGetProjectManager().ShowDocument(doc, true);
                    //pxGetProjectManager().GetNavigator()->EnsureDocumentVisible(doc);
                    doc->RefreshParentDisplay();

                    m_project->OnModifyStructure();
                }
            }

            break;
        }
    case Move:
        {
            return Do(cmd);
        }
    case ApplyFileState:
        {
            return Do(cmd);
        }
    case Unknown:
        {
            break;
        }
    }
    return true;
}
