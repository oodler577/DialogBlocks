/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage_file.cpp
// Purpose:     File storage for project data management
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/variant.h"
#include "wx/filename.h"

#include "wx/xml/xml.h"

#include "pixie/pxstorage_file.h"
#include "pixie/pxmodule.h"
#include "pixie/pxtxtstrmex.h"
#include "pixie/pxprojecttemplate.h"

IMPLEMENT_DYNAMIC_CLASS(pxProjectFileStorage, pxProjectStorage)

pxProjectStorage* pxProjectFileStorage::Clone()
{
    pxProjectFileStorage* storage = new pxProjectFileStorage;
    return storage;
}

// Initialises data for new project.
bool pxProjectFileStorage::NewProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxDocumentData* WXUNUSED(data))
{
    project->SetFilename(filename);
    project->SetProjectNamed(true);

    if (wxFileExists(filename))
        wxRemoveFile(filename);

    if (!wxDirExists(project->GetProjectFolder()))
        wxMkdir(project->GetProjectFolder());

    project->SetAllModified(true);

    return true;
}

// Loads the project.
bool pxProjectFileStorage::OpenProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxProject::pxProjectFailureReason& failureReason)
{
    failureReason = pxProject::pxProjectFailure_Unknown;

    pxProjectTemplate* projectTemplate = project->GetTemplate();
    wxASSERT (projectTemplate != NULL);
    if (!projectTemplate)
        return false;
    wxString projectName = projectTemplate->GetDisplayName();

    wxBusyCursor cursor;

    if (!wxFileExists(filename))
    {
        pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }
    if (pxIsReadOnly(filename))
    {
        int ans = pxGetProjectManager().MsgBox(wxString::Format(_("This %s file is read-only. Do you still want to open it?"), (const wxChar*) projectName),
            pxGetProjectManager().GetAppTitle(), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow());
        if (ans == wxNO)
            return false;
    }

    int fileImplementation = 0;
    int fileType = GetFileType(filename, & fileImplementation);
    project->SetFileFormat(fileType);
    
    // if (pxGetProjectManager().GetIOMethod() & pxFILE_IO_ASCII)
    if (fileType == pxPROJECT_TYPE_XML)
    {
        if (fileImplementation == pxPROJECT_IMPLEMENTATION_XML_NEW)
        {
            if (ReadIndexXML(project, filename))
            {
                // Success
            }
            else
            {
                pxGetProjectManager().MsgBox(wxString::Format(_("An error occurred loading the %s file."), (const wxChar*) projectName), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
        }
    }
    else if (fileType == pxPROJECT_TYPE_BINARY)
    {
        bool isUnicodeFile = false;
        wxUnusedVar(isUnicodeFile);
        // Use a block to provide scope
        {
            if (!wxFileExists(filename))
            {
                pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName),
                    pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
            
            wxFileInputStream stream(filename);
            pxDataInputStream dataStream(stream);
            
            if (!stream.Ok())
            {
                pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName),
                    pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
            
            // Read the header info
            wxString symbol;
            dataStream >> symbol;

            isUnicodeFile = (symbol.Find(wxT("utf8")) != wxNOT_FOUND);

            if (project->GetIdentifierSymbols().Index(symbol) == wxNOT_FOUND)
            {
                pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, this is not a valid %s file."), (const wxChar*) projectName),
                    pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
        }
        
        wxFileInputStream fileStream(filename);
        wxBufferedInputStream stream(fileStream);
        
        if (!project->ReadIndexBinary(stream))
            return false;
    }
    else
    {
        pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), (const wxChar*) projectName), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }
    
    return true;
}

int pxProjectFileStorage::GetFileType(const wxString& filename, int* implementation)
{
    if (implementation)
        *implementation = pxPROJECT_IMPLEMENTATION_UNKNOWN;
    wxFile file;
    if (file.Open(filename))
    {
        size_t len = file.Length();
        if (len > 2)
        {
            char header[80];
            if (file.Read((void*) header, 80) > 0)
            {
                if (header[1u] == 0x00 && header[2u] == 0x00)
                {
                    return pxPROJECT_TYPE_BINARY;
                }
                else if (header[0u] == wxT('<') && header[1u] == wxT('?'))
                {
                    wxString str = wxString::FromAscii(header);
                    if (str.Find(wxT("<anthemion-project")) != wxNOT_FOUND)
                    {
                        if (implementation)
                            *implementation = pxPROJECT_IMPLEMENTATION_XML_NEW;
                    }
                    else
                    {
                        if (implementation)
                            *implementation = pxPROJECT_IMPLEMENTATION_XML_OLD;
                    }
                    return pxPROJECT_TYPE_XML;
                }
                else
                    return pxPROJECT_TYPE_UNRECOGNISED;
            }
            else
                return pxPROJECT_TYPE_UNRECOGNISED;
        }
        else
            return pxPROJECT_TYPE_UNRECOGNISED;
    }
    return pxPROJECT_TYPE_NOFILE;
}

// Cleans up the project.
bool pxProjectFileStorage::CleanUpProject(pxProjectManager* manager, pxProject* project)
{
    project->RemoveDeletedFiles();
    return true;
}

// Saves the project.
bool pxProjectFileStorage::SaveProject(pxProjectManager* manager, pxProject* project, int flags)
{
    if (project->IsProjectNamed())
    {
        if (project->IsContentModified() && !project->SaveDocuments(flags))
            return false;

        if (project->IsIndexModified() && !SaveIndex(project, project->GetFilename()))
            return false;

        return true;
    }
    else
    {
        pxProjectTemplate* projectTemplate = project->GetTemplate();
        wxASSERT (projectTemplate != NULL);
        if (!projectTemplate)
            return false;

        wxString projectName = projectTemplate->GetDisplayName();
        wxString projectNameUpper = projectName;
        projectNameUpper[0] = wxToupper(projectName[0]);
        
        wxString wildcard = projectTemplate->GetFilter();
        wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save ") + projectNameUpper, wxPathOnly(project->GetFilename()), wxFileNameFromPath(project->GetFilename()),
            wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            project->SetFilename(dialog.GetPath());
            
            if (project->IsIndexModified() && !SaveIndex(project, dialog.GetPath()))
                return false;

            if (project->IsContentModified() && !project->SaveDocuments())
                return false;

            return true;
        }
        return false;
    }
    return true;
}

// Save project if it has been modified, prompting if prompt is true.
bool pxProjectFileStorage::SaveProjectIfModified(pxProjectManager* manager, pxProject* project, bool prompt)
{
    if (project->IsModified())
    {
        if (!prompt)
        {
            return SaveProject(manager, project, pxSAVE_QUIET);
        }

        wxString filename(project->GetFilename());
        wxString prompt;
        prompt.Printf(_("Do you want to save changes to %s?"), filename.c_str());
        int res = pxGetProjectManager().MsgBox(prompt, pxGetProjectManager().GetAppTitle(),
                           wxYES_NO|wxCANCEL|wxICON_QUESTION,
                           wxTheApp->GetTopWindow());
        if (res == wxNO)
        {
            CancelProjectIndexChanges(manager, project);
            return true;
        }
        else if (res == wxYES)
            return SaveProject(manager, project, pxSAVE_NORMAL);
        else if (res == wxCANCEL)
            return false;
        return false;
    }
    else
        return true;
}

// Saves the project to a new location.
bool pxProjectFileStorage::SaveProjectAs(pxProjectManager* manager, pxProject* project)
{
    pxProjectTemplate* projectTemplate = project->GetTemplate();
    wxASSERT (projectTemplate != NULL);
    if (!projectTemplate)
        return false;

    wxString projectName = projectTemplate->GetDisplayName();
    wxString wildcard = projectTemplate->GetFilter();

    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save As"), wxPathOnly(project->GetFilename()), wxFileNameFromPath(project->GetFilename()),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    wxString oldFolder(project->GetProjectFolder());

    if (dialog.ShowModal() == wxID_OK)
    {
        bool success = false;
        success = SaveIndex(project, dialog.GetPath());
        if (success)
        {
            project->SetFilename(dialog.GetPath());
            wxString newFolder = project->GetProjectFolder();

            success = SaveDocumentsAs(project->GetProjectRootNode(), oldFolder, newFolder);
        }
        project->RefreshProjectTitle();
        if (!success)
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, there was a problem saving the %s to this location."), projectName.c_str()),
                _("Save As"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }
        else
        {
            pxGetProjectManager().GetFileHistory().AddFileToHistory(dialog.GetPath());

            // Give modules a chance to do something
            pxModuleList::Node *node;
            for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
            {
                if (!node->GetData()->OnProjectSaveAsPost(project, project->GetFilename()))
                    return false;
            }
            return true;
        }
    }
    return false;
}

// Cancel index changes for this project (e.g. when closing without saving)
bool pxProjectFileStorage::CancelProjectIndexChanges(pxProjectManager* manager, pxProject* project)
{
    project->SetAllModified(false);
    
    // Trashing the project, so remove related clipboard data
    manager->ClearClipboardIfFromProject(project);
    
    project->RemoveAddedFiles();
    project->ClearAddList();
    
    // Forget about deleting the files for the notes we have removed
    // since last saving
    project->ClearDeleteList();
    
    return true;
}

bool pxProjectFileStorage::SaveDocumentsAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
    if (!SaveAs(doc, oldFolder, newFolder))
        return false;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        if (!SaveDocumentsAs(child, oldFolder, newFolder))
            return false;

        node = node->GetNext();
    }

    return true;
}

// Save to new folder.
bool pxProjectFileStorage::SaveAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
    if (doc->IsLoaded())
    {
        doc->SetModified(true);
        return doc->Save();
    }
    else
    {
        wxString filename(doc->GetFilename());
        if (!filename.IsEmpty())
        {
            wxString oldPath = oldFolder + wxFILE_SEP_PATH + filename;
            wxString newPath = doc->GetFullPath();

            if (oldPath != newPath && wxFileExists(oldPath))
            {
                return wxCopyFile(oldPath, newPath);
            }
            else
                return true;
        }
        return true;
    }
}

bool pxProjectFileStorage::SaveIndex(pxProject* project, const wxString& filename)
{
    bool success = false;

    while (!success)
    {
        {
            wxBusyCursor cursor;
            success = DoSaveIndex(project, filename);
        }
        
        if (!success)
        {
            pxSaveFailureHandlingType handlingType = pxGetProjectManager().OnProjectSaveFailure(project, filename);

            if (handlingType == pxSaveFailureContinue)
            {
                success = true;
            }
            else if (handlingType == pxSaveFailureRetry)
            {
                // Another time around the loop
            }
            else if (handlingType == pxSaveFailureCancel)
            {
                // fail
                return false;
            }
        }
    }

    pxGetProjectManager().ClearClipboardIfFromProject(project);
    project->RemoveDeletedFiles();
    project->ClearDeleteList();

    // We can forget about deleting any added files now.
    project->ClearAddList();

    project->SetIndexModified(false);
    
    pxGetProjectManager().RefreshTitles();    
    pxGetProjectManager().GetFileHistory().AddFileToHistory(filename);
    
    return true;
}

// Save the project index
bool pxProjectFileStorage::DoSaveIndex(pxProject* project, const wxString& filename, bool suppressHandlers, bool forceNoBackup)
{
    // Give modules a chance to do something
    pxModuleList::Node *node;
    if (!suppressHandlers)
    {
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePre(project, filename))
                return false;
        }
    }
    
    // Do some backing up first

    // This is the backup filename
    wxString backupFilename(filename);
    backupFilename += wxT(".bak");
    
    // This is the temporary copy of the backup
    wxString tempFilename;
    bool useSystemTempDir = false;
    if (pxGetProjectManager().GetConfig())
        pxGetProjectManager().GetConfigValue(wxT("General/UseSystemTempDir"), useSystemTempDir);

    if (useSystemTempDir)
    {
        // This will create the file in a local temporary directory,
        // which may be more efficient when saving across a network.
        tempFilename = pxCreateTempFileName(wxT("project"), filename);
    }
    else
    {
        tempFilename = filename;
        tempFilename += wxT(".tmp");
    }

    if (wxFileExists(tempFilename))
        wxRemoveFile(tempFilename);

    bool leaveBackup = true;
    if (pxGetProjectManager().GetConfig())
        pxGetProjectManager().GetConfigValue(wxT("General/LeaveProjectBackups"), leaveBackup);

    if (forceNoBackup)
        leaveBackup = false;

    bool success = false;
    {
        if (project->GetFileFormat() == pxPROJECT_TYPE_XML)
        // if (pxGetProjectManager().GetIOMethod() & pxFILE_IO_ASCII)
        {
            success = SaveIndexXML(project, tempFilename);
        }
        else
        {
            wxFileOutputStream* fileStream = NULL;
            
            if (!pxSafelyCreateFileOutputStream(& fileStream, tempFilename, pxGetProjectManager().GetMainFrame()))
                return false;

            {
                wxBufferedOutputStream stream(*fileStream);
                
                {
                    wxDataOutputStream dataStream(stream);
                    success = project->SaveIndex(stream, dataStream);
                }
            }
            
            delete fileStream;
        }
    }

    if (success)
    {
        // Remove old backup, copy existing file to backup, and finally copy tempFilename
        // to filename, prompting for retries if there was a problem.

        if (!pxSafelyCopyFile(tempFilename, filename, backupFilename, leaveBackup))
            return false;
    }
    else
        return false;

    if (!suppressHandlers)
    {
        // Give modules a chance to do something
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePost(project, filename))
                return false;
        }
    }

    return true;
}

bool pxProjectFileStorage::ReadIndexXML(pxProject* project, const wxString& filename)
{
    wxFFileInputStream fileStream(filename);
    if (!fileStream.IsOk())
        return false;

    wxBufferedInputStream stream(fileStream);

    return project->ReadIndexXML(stream);
}

bool pxProjectFileStorage::SaveIndexXML(pxProject* project, const wxString& filename)
{
    wxFileOutputStream fileStream(filename);

    if (!fileStream.IsOk())
        return false;

    wxBufferedOutputStream stream(fileStream);

    return project->SaveIndexXML(stream);
}

// Loads a single document.
pxDocument* pxProjectFileStorage::OpenDocument(pxProjectManager* manager, pxProject* project, const wxString& name)
{
    return NULL;
}

// Reads a single document.
bool pxProjectFileStorage::ReadDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    wxASSERT_MSG( doc->GetFilename() != wxEmptyString, _T("Filename cannot be empty in ReadDocument"));

    wxString filename(doc->GetFullPath());

    if (!wxFileExists(filename))
    {
        return false;
    }

    wxFileInputStream inputStream(filename);
    if (!inputStream.IsOk())
    {
        wxString docName = doc->GetName();
        wxLogError(wxString::Format(_("Could not load %s (%s)."), filename.c_str(), docName.c_str()));
        return false;
    }
    
    bool success = doc->LoadStream(inputStream);

    if (success)
    {
        doc->SetModified(false);
        doc->SetLoaded(true);

        return true;
    }
    else
        return false;
}

// Saves a single document.
bool pxProjectFileStorage::SaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags)
{
    if (!doc->ShouldSave())
        return true;

    wxASSERT_MSG( doc->GetFilename() != wxEmptyString, _T("Filename cannot be empty in SaveDocument"));

    wxString filename(doc->GetFullPath());

    bool success = false;

    while (!success)
    {
        {
            success = DoSaveDocument(manager, project, doc, filename);
        }
        
        if (!success)
        {
            pxSaveFailureHandlingType handlingType = pxGetProjectManager().OnDocumentSaveFailure(doc, filename);

            if (handlingType == pxSaveFailureContinue)
            {
                success = true;
            }
            else if (handlingType == pxSaveFailureRetry)
            {
                // Another time around the loop
            }
            else if (handlingType == pxSaveFailureCancel)
            {
                // fail
                return false;
            }
        }
    }

    doc->SetModified(false);
    return true;
}

// Save document to file
bool pxProjectFileStorage::DoSaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, const wxString& filename)
{
    if (pxIsReadOnly(filename))
        pxNotifyReadOnly(project, filename);

    if (pxIsReadOnly(filename))
    {
        // wxLogError(wxString::Format(_("%s (%s) was read-only; could not save."), filename.c_str(), m_name.c_str()));
        return false;
    }

    // Write to a temporary file before renaming

    // This is the temporary copy of the backup
    wxString tempFilename(filename);
    tempFilename += wxT(".tmp");
    if (wxFileExists(tempFilename))
        wxRemoveFile(tempFilename);

    bool success = false;
    {
        wxFileOutputStream outputStream(tempFilename);
        if (!outputStream.IsOk())
        {
            wxString docName = doc->GetName();
            wxLogError(wxString::Format(_("Could not save %s (%s)."), tempFilename.c_str(), docName.c_str()));
            return false;
        }

        success = doc->SaveStream(outputStream);
    }

    if (success)
    {
        if (!pxSafelyCopyFile(tempFilename, filename, wxEmptyString, false /* no backup */))
        {
            wxString docName = doc->GetName();
            wxLogError(wxString::Format(_("Could not save %s (%s)."), filename.c_str(), docName.c_str()));
            return false;
        }
    }
    else
        return false;

    return true;
}

// Renames file when title changed
bool pxProjectFileStorage::RenameOnTitleChange(pxView* view, const wxString& title)
{
    wxString oldFilename = view->GetDocument()->GetFullPath();
    wxString newFilename = view->GetDocument()->GetProject()->GetFullPath(title);
    if (oldFilename != newFilename)
    {
        if (wxFileExists(newFilename))
        {
            // TODO: what calls OnChangeTitle - has it already changed things?
            wxMessageBox(_("Sorry, this filename already exists."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
            return false;
        }
        if (wxFileExists(oldFilename))
        {
            if (!wxRenameFile(oldFilename, newFilename))
            {
                wxMessageBox(_("Sorry, could not rename file."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                return false;
            }
        }
        view->GetDocument()->SetFilename(title);
    }

    return true;
}

// Initializes new document
bool pxProjectFileStorage::InitializeNewDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags, pxDocumentData* data)
{
    doc->SetCreationDate(wxDateTime::Now()); // Set to current date

    // Save the empty file to mark the fact we've allocated ourselves
    // this filename
    doc->SetModified(true);
    doc->SetLoaded(true);
    doc->SetId(project->AllocateNewId());

    if (!doc->NewDocumentPrompt(wxTheApp->GetTopWindow() /* TODO: find parent frame */, flags, data))
        return false;

    project->SetIndexModified(true);

    if (doc->ShouldSave())
    {
        wxASSERT_MSG( (project != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

        wxString ext = doc->GetDefaultExtension();
        if (ext.IsEmpty())
            ext = wxT("dat");
        if (project)
        {
            wxString filename = project->GenerateDocumentFilename(_T("doc-"), ext);
            doc->SetFilename(filename);
            
            project->AppendToAddList(doc->GetFullPath());
            project->RemoveFromDeleteList(doc->GetFullPath());
            
            // If we copied the original source file, we don't need
            // to save it.
            if (!doc->CopyOriginalFile())
            {
                return doc->Save(pxSAVE_QUIET);
            }
        }
    }

    return true;
}

// Adds the underlying new object that was added, in case it needs
// to be deleted.
bool pxProjectFileStorage::RecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave() && !doc->GetFilename().IsEmpty())
    {
        project->AppendToAddList(doc->GetFullPath());
        project->RemoveFromDeleteList(doc->GetFullPath());
    }
    return true;
}

// Removes the underlying object from the add list.
bool pxProjectFileStorage::UnrecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave() && !doc->GetFilename().IsEmpty())
    {
        project->RemoveFromAddList(doc->GetFullPath());
    }

    return true;
}

// Schedules the underlying object for deletion (not done until
// the project is saved in case the user wants to revert changes).
// For file storage, it schedules the filename for deletion.
bool pxProjectFileStorage::ScheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave() && !doc->GetFilename().IsEmpty())
        project->AppendToDeleteList(doc->GetFullPath());

    return true;
}

// Unschedules the underlying object for deletion. That is, if the object
// was scheduled for deletion, removes it from the list.
bool pxProjectFileStorage::UnscheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave() && !doc->GetFilename().IsEmpty())
        project->RemoveFromDeleteList(doc->GetFullPath());

    return true;
}

// Purge all to-delete objects from the database, or just the children of the given document.
bool pxProjectFileStorage::PurgeDeletingObjects(pxProject* project, pxDocument* childrenOnly)
{
    if (childrenOnly)
    {
        wxArrayString toDelete = project->GetDeleteList();
        size_t i;
        for (i = 0; i < toDelete.GetCount(); i++)
        {
            wxString id = toDelete[i];
            if (childrenOnly->IsCustomDataChild(id))
            {
                if (wxFileExists(id))
                    wxRemoveFile(id);
                project->GetDeleteList().Remove(id);
            }
        }
    }
    else
    {
        project->RemoveDeletedFiles();
    }
    return true;
}

// Returns a unique string identifier for the object - may be a file name, or string
// based on the id.
// TODO: could just make this based on id, since this will be unique now.
wxString pxProjectFileStorage::GetUniqueIdentifier(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* doc)
{
    return doc->GetFilename();
}

// Implement loading a custom object
bool pxProjectFileStorage::LoadCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("LoadCustomObject not implemented for pxProjectFileStorage."));
    return false;
}

// Implement saving a custom object
bool pxProjectFileStorage::SaveCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("SaveCustomObject not implemented for pxProjectFileStorage."));
    return false;
}

// Implement deleting a custom object immediately
bool pxProjectFileStorage::DeleteCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("DeleteCustomObject not implemented for pxProjectFileStorage."));
    return false;
}

// Implement testing for custom object existence
bool pxProjectFileStorage::CustomObjectExists(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("CustomObjectExists not implemented for pxProjectFileStorage."));
    return false;
}

// Gets an appropriate load, save or auto-save context
pxStorageContext pxProjectFileStorage::GetStorageContext(pxProject* WXUNUSED(project), pxStorageContextType WXUNUSED(contextType)) const
{
    wxASSERT_MSG(false, wxT("GetStorageContext not implemented for pxProjectFileStorage."));
    return pxStorageContext();
}

// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
bool pxProjectFileStorage::GetChildren(pxProject* WXUNUSED(project), pxDocument* WXUNUSED(parent), wxArrayString& WXUNUSED(ids))
{
    wxASSERT_MSG(false, wxT("GetChildren not implemented for pxProjectFileStorage."));
    return false;
}

// Supports thumbnails?
bool pxProjectFileStorage::SupportsThumbnails(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project))
{
    return false;
}

// Gets a thumbnail bundle for the given document
bool pxProjectFileStorage::GetThumbnailBundle(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* WXUNUSED(doc), pxThumbnailBundle& bundle, int WXUNUSED(flags))
{
    return false;
}

// Stores a thumbnail bundle for the given document
bool pxProjectFileStorage::StoreThumbnailBundle(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* WXUNUSED(doc), const pxThumbnailBundle& WXUNUSED(bundle), int WXUNUSED(flags))
{
    return false;
}

IMPLEMENT_DYNAMIC_CLASS(pxProjectFileStorageHandler, pxProjectStorageHandler)

// Returns a new project storage object for this project file.
pxProjectStorage* pxProjectFileStorageHandler::CreateProjectStorage(const wxString& filename, pxProject* project)
{
    return new pxProjectFileStorage;
}
