/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage_singlefile.cpp
// Purpose:     Single-file storage, with no separate index file.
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

#include "pixie/pxdocview.h"
#include "pixie/pxdoctemplate.h"
#include "pixie/pxstorage_singlefile.h"
#include "pixie/pxmodule.h"
#include "pixie/pxtxtstrmex.h"
#include "pixie/pxprojecttemplate.h"

IMPLEMENT_DYNAMIC_CLASS(pxProjectSingleFileStorage, pxProjectStorage)

pxProjectStorage* pxProjectSingleFileStorage::Clone()
{
    pxProjectSingleFileStorage* storage = new pxProjectSingleFileStorage;
    return storage;
}

// Initialises data for new project.
bool pxProjectSingleFileStorage::NewProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxDocumentData* data)
{
    // TODO: support for initially unnamed projects

    project->SetFilename(filename);
    project->SetProjectNamed(true);

    if (wxFileExists(filename))
        wxRemoveFile(filename);

    project->SetAllModified(true);

    pxDocumentTemplate* docTemplate = project->GetTemplate()->GetDefaultDocumentTemplate();
    wxASSERT( docTemplate != NULL );

    if (!docTemplate)
        return false;

    pxDocument* singleDoc = docTemplate->CreateDocument();

    if (singleDoc)
    {
        // TODO: replace some of this code with CreateNewDocument
        singleDoc->SetLocked(true);
        singleDoc->SetFilename(filename);
        singleDoc->SetName(pxProject::MakeNameFromFileName(filename));

        singleDoc->CreateNewDocument(0, data);

        if (project->GetProjectRootNode())
        {
            project->GetProjectRootNode()->Detach();
            delete project->GetProjectRootNode();
        }
        project->SetProjectRootNode(singleDoc);
        singleDoc->SetProject(project);
        singleDoc->Attach(manager->GetRootNode(), NULL, project);
    }
    else
        return false;

    return true;
}

// Loads the project.
bool pxProjectSingleFileStorage::OpenProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxProject::pxProjectFailureReason& failureReason)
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

    pxDocumentTemplate* docTemplate = project->GetTemplate()->GetDefaultDocumentTemplate();
    wxASSERT( docTemplate != NULL );

    if (!docTemplate)
        return false;

    pxDocument* singleDoc = docTemplate->CreateDocument();

    if (singleDoc)
    {
        singleDoc->SetLocked(true);
        if (project->GetProjectRootNode())
        {
            project->GetProjectRootNode()->Detach();
            delete project->GetProjectRootNode();
        }
        project->SetProjectRootNode(singleDoc);
        singleDoc->SetProject(project);
        singleDoc->SetFilename(filename);
        singleDoc->SetName(pxProject::MakeNameFromFileName(filename));
        if (!singleDoc->Load())
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }
        singleDoc->Attach(manager->GetRootNode(), NULL, project);
        project->SetAllModified(false);
    }
    else
        return false;
    
    return true;
}

// Cleans up the project.
bool pxProjectSingleFileStorage::CleanUpProject(pxProjectManager* manager, pxProject* project)
{
    project->RemoveDeletedFiles();
    return true;
}

// Saves the project.
bool pxProjectSingleFileStorage::SaveProject(pxProjectManager* manager, pxProject* project, int flags)
{
    if (project->IsProjectNamed())
    {
        if (project->IsModified() && !SaveIndex(project, project->GetFilename()))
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
            wxString filename = dialog.GetPath();
            project->SetFilename(filename);
            pxDocument* singleDoc = project->GetTemplate()->FindPrimaryDocument(project);
            wxASSERT(singleDoc != NULL);
            if (!singleDoc)
                return false;
            singleDoc->SetFilename(filename);
            singleDoc->SetName(pxProject::MakeNameFromFileName(filename));
            
            if (project->IsModified() && !SaveIndex(project, filename))
                return false;

            return true;
        }
        return false;
    }
    return true;
}

// Save project if it has been modified, prompting if prompt is true.
bool pxProjectSingleFileStorage::SaveProjectIfModified(pxProjectManager* manager, pxProject* project, bool prompt)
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
bool pxProjectSingleFileStorage::SaveProjectAs(pxProjectManager* manager, pxProject* project)
{
    pxProjectTemplate* projectTemplate = project->GetTemplate();
    wxASSERT (projectTemplate != NULL);
    if (!projectTemplate)
        return false;

    wxString projectName = projectTemplate->GetDisplayName();
    wxString wildcard = projectTemplate->GetFilter();
    wxString originalFilename = project->GetFilename();

    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save As"), wxPathOnly(project->GetFilename()), wxFileNameFromPath(project->GetFilename()),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_OK)
    {
        //pxDocument* singleDoc = projectTemplate->FindPrimaryDocument(project);

        // TODO: should probably load/set modified the primary document 
        bool success = false;
        success = SaveIndex(project, dialog.GetPath());
        if (success)
        {
            if (!project->GetFileLockInfo().GetSessionId().IsEmpty() && project->GetFileLockInfo().HasLock(project->GetFilename()))
            {
                wxString oldLockFile = wxFileLockInfo::GetLockFilename(originalFilename);
                wxString newLockFile = wxFileLockInfo::GetLockFilename(project->GetFilename());
                wxCopyFile(oldLockFile, newLockFile);
                wxRemoveFile(oldLockFile);
            }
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

            // Clear global auto-save info if present
            if (manager->GetAutoSaveRegistry().RemoveByOriginalFilename(originalFilename, true /* remove file */))
                manager->GetAutoSaveRegistry().SaveRegistry();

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
bool pxProjectSingleFileStorage::CancelProjectIndexChanges(pxProjectManager* manager, pxProject* project)
{
    project->SetAllModified(false);
    
    // Trashing the project, so remove related clipboard data
    manager->ClearClipboardIfFromProject(project);
    
    return true;
}

bool pxProjectSingleFileStorage::SaveIndex(pxProject* project, const wxString& filename)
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

    // Clear global auto-save info if present
    if (pxGetProjectManager().GetAutoSaveRegistry().RemoveByOriginalFilename(project->GetFilename(), true /* remove file */))
        pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();

    project->SetIndexModified(false);    
    project->SetContentModified(false);    
    project->SetFilename(filename);
    pxGetProjectManager().RefreshTitles();    
    pxGetProjectManager().GetFileHistory().AddFileToHistory(filename);
    
    return true;
}

// Save the project index
bool pxProjectSingleFileStorage::DoSaveIndex(pxProject* project, const wxString& filename, bool suppressHandlers, bool forceNoBackup)
{
    pxDocument* singleDoc = project->GetTemplate()->FindPrimaryDocument(project);
    wxASSERT( singleDoc != NULL );

    if (!singleDoc)
        return false;
    singleDoc->SetFilename(filename);
    singleDoc->SetName(pxProject::MakeNameFromFileName(filename));

    if (singleDoc->GetView())
        singleDoc->GetView()->TransferDataToDocument(singleDoc);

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

    while (!success)
    {
        {
            success = DoSaveDocument(& pxGetProjectManager(), project, singleDoc, tempFilename);
        }
        
        if (!success)
        {
            pxSaveFailureHandlingType handlingType = pxGetProjectManager().OnDocumentSaveFailure(singleDoc, tempFilename);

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
    
    singleDoc->SetModified(false);

    return true;
}

// Loads a single document. Obsolete?
pxDocument* pxProjectSingleFileStorage::OpenDocument(pxProjectManager* manager, pxProject* project, const wxString& name)
{
    return NULL;
}

// Reads a single document.
bool pxProjectSingleFileStorage::ReadDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc)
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
bool pxProjectSingleFileStorage::SaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags)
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
bool pxProjectSingleFileStorage::DoSaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, const wxString& filename)
{
    if (pxIsReadOnly(filename))
        pxNotifyReadOnly(project, filename);

    if (pxIsReadOnly(filename))
    {
        // wxLogError(wxString::Format(_("%s (%s) was read-only; could not save."), filename.c_str(), m_name.c_str()));
        return false;
    }

    bool success = false;
    {
        wxFileOutputStream outputStream(filename);
        if (!outputStream.IsOk())
        {
            wxString docName = doc->GetName();
            wxLogError(wxString::Format(_("Could not save %s (%s)."), filename.c_str(), docName.c_str()));
            return false;
        }

        success = doc->SaveStream(outputStream);
    }

    return success;
}

// Renames file when title changed
bool pxProjectSingleFileStorage::RenameOnTitleChange(pxView* view, const wxString& title)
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
bool pxProjectSingleFileStorage::InitializeNewDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags, pxDocumentData* data)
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
bool pxProjectSingleFileStorage::RecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    // N/A
    return true;
}

// Removes the underlying object from the add list.
bool pxProjectSingleFileStorage::UnrecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    // N/A

    return true;
}

// Schedules the underlying object for deletion (not done until
// the project is saved in case the user wants to revert changed).
// For file storage, it schedules the filename for deletion.
bool pxProjectSingleFileStorage::ScheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    // N/A

    return true;
}

// Unschedules the underlying object for deletion. That is, if the object
// was scheduled for deletion, removes it from the list.
bool pxProjectSingleFileStorage::UnscheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    // N/A

    return true;
}

// Purge all to-delete objects from the database, or just the children of the given document.
bool pxProjectSingleFileStorage::PurgeDeletingObjects(pxProject* project, pxDocument* childrenOnly)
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
wxString pxProjectSingleFileStorage::GetUniqueIdentifier(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* doc)
{
    return doc->GetFilename();
}

// Implement loading a custom object
bool pxProjectSingleFileStorage::LoadCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("LoadCustomObject not implemented for pxProjectSingleFileStorage."));
    return false;
}

// Implement saving a custom object
bool pxProjectSingleFileStorage::SaveCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("SaveCustomObject not implemented for pxProjectSingleFileStorage."));
    return false;
}

// Implement deleting a custom object immediately
bool pxProjectSingleFileStorage::DeleteCustomObject(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("DeleteCustomObject not implemented for pxProjectSingleFileStorage."));
    return false;
}

// Implement testing for custom object existence
bool pxProjectSingleFileStorage::CustomObjectExists(pxProject* WXUNUSED(project), pxCustomObject* WXUNUSED(customObject), const pxStorageContext& WXUNUSED(context))
{
    wxASSERT_MSG(false, wxT("CustomObjectExists not implemented for pxProjectSingleFileStorage."));
    return false;
}

// Gets an appropriate load, save or auto-save context
pxStorageContext pxProjectSingleFileStorage::GetStorageContext(pxProject* WXUNUSED(project), pxStorageContextType WXUNUSED(contextType)) const
{
    wxASSERT_MSG(false, wxT("GetStorageContext not implemented for pxProjectSingleFileStorage."));
    return pxStorageContext();
}

// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
bool pxProjectSingleFileStorage::GetChildren(pxProject* WXUNUSED(project), pxDocument* WXUNUSED(parent), wxArrayString& WXUNUSED(ids))
{
    wxASSERT_MSG(false, wxT("GetChildren not implemented for pxProjectSingleFileStorage."));
    return false;
}

// Supports thumbnails?
bool pxProjectSingleFileStorage::SupportsThumbnails(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project))
{
    return false;
}

// Gets a thumbnail bundle for the given document
bool pxProjectSingleFileStorage::GetThumbnailBundle(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* WXUNUSED(doc), pxThumbnailBundle& bundle, int WXUNUSED(flags))
{
    return false;
}

// Stores a thumbnail bundle for the given document
bool pxProjectSingleFileStorage::StoreThumbnailBundle(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* WXUNUSED(doc), const pxThumbnailBundle& WXUNUSED(bundle), int WXUNUSED(flags))
{
    return false;
}

// Get the auto-save file name from the current file name
wxString pxProjectSingleFileStorage::GetAutoSaveFile(pxProject* project) const
{
    wxString path, name, ext;
    wxFileName::SplitPath(project->GetFilename(), & path, & name, & ext);

    // Don't save auto-save files in tmp directory (can be cleared)
    wxString filenameToUse(path + wxFILE_SEP_PATH + name + wxT("-autosave"));
    filenameToUse += wxT(".") + ext;

    return filenameToUse;
}

// Auto-save project
bool pxProjectSingleFileStorage::AutoSaveProject(pxProjectManager* manager, pxProject* project)
{
    pxProjectTemplate* projectTemplate = project->GetTemplate();
    if (!projectTemplate)
        return false;

    pxDocument* doc = projectTemplate->FindPrimaryDocument(project);
    if (doc && doc->IsModified())
    {
        if (doc->GetView())
            doc->GetView()->TransferDataToDocument(doc);

        wxString autoSaveFilename = GetAutoSaveFile(project);

        if (!DoSaveDocument(manager, project, doc, autoSaveFilename))
            return false;

        /* No custom data possible for single-file projects
        if (doc->HasCustomData())
            doc->SaveCustomData(context);
         */

        pxGetProjectManager().GetAutoSaveRegistry().Add(project->GetFilename(), autoSaveFilename);

        project->SetLastAutoSavedTime(wxGetLocalTime());
    }
    return true;
}

IMPLEMENT_DYNAMIC_CLASS(pxProjectSingleFileStorageHandler, pxProjectStorageHandler)

// Returns a new project storage object for this project file.
pxProjectStorage* pxProjectSingleFileStorageHandler::CreateProjectStorage(const wxString& filename, pxProject* project)
{
    return new pxProjectSingleFileStorage;
}

// Recover this project (or revert to previous document) and remove from registry.
// Either way, this project should be loaded.
bool pxProjectSingleFileStorageHandler::RecoverProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry)
{
    wxFileName originalFileName(item.m_originalFilename);
    wxString strOriginalFileDate = _("unknown");
    if (originalFileName.GetModificationTime().IsValid())
        strOriginalFileDate = originalFileName.GetModificationTime().Format();

    wxFileName autoSaveFileName(item.m_autoSaveFilename);
    wxString strAutoSaveFileDate = _("unknown");
    if (autoSaveFileName.GetModificationTime().IsValid())
        strAutoSaveFileDate = autoSaveFileName.GetModificationTime().Format();

    // We want to ask the user if the auto-saved file should be used.
    // If so, copy to the original filename and open that file.
    // Make a backup of the original file and alert the user to it.
    // Replace this with a fancier dialog eventually.
    wxString msg;
    msg << _("The application terminated abnormally and the auto-saved data is newer\nthan the last saved file.\n\n");
    msg << _("Would you like to recover the auto-saved data?\n");
    msg << _("If you click on Yes, the original file will be saved with a .bak extension.\n\n");
    msg << _("If you click on No, auto-saved data will be permanently deleted.\n\n");
    msg << _("If you click on Cancel, the project will not be opened and the\n");
    msg << _("auto-save file will not be deleted.\n\n");

    msg << _("Original file: ") << item.m_originalFilename << wxT("\n");
    msg << _("Manually saved at ") << strOriginalFileDate << wxT(".\n\n");

    msg << _("Auto-save file: ") << item.m_autoSaveFilename << wxT("\n");
    msg << _("Auto-saved at ") << strAutoSaveFileDate << wxT(".");
    
    int ans = pxGetProjectManager().MsgBox(msg, _("Project File Recovery"), wxYES_NO|wxCANCEL|wxICON_QUESTION);
    if (ans == wxCANCEL)
    {
        registry.RemoveByOriginalFilename(item.m_originalFilename, true /* remove file */);
        return false;
    }

    bool success = true;
    if (ans == wxYES)
    {
        wxString bakFilename(item.m_originalFilename + wxT(".bak"));
        if (!wxCopyFile(item.m_originalFilename, bakFilename))
        {
            wxLogError(_("There was a problem copying to ") + bakFilename);
            success = false;
        }
        if (!wxCopyFile(item.m_autoSaveFilename, item.m_originalFilename))
        {
            wxLogError(_("There was a problem copying the auto-save file to ") + item.m_originalFilename);
            success = false;
        }
    }

    registry.RemoveByOriginalFilename(item.m_originalFilename, true /* remove file */);

    if (success)
    {
        wxFileLockInfo info;
        if (info.LoadLockForFile(item.m_originalFilename))
        {
            info.RemoveLockForFile(item.m_originalFilename);
        }
        return NULL != manager->Open(item.m_originalFilename, false /* don't replace */);
    }
    else
        return false;
}
