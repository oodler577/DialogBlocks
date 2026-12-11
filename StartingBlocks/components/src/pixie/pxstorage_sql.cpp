/////////////////////////////////////////////////////////////////////////////
// Name:        pxstorage_sql.cpp
// Purpose:     SQLite storage for project data management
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
#include "wx/mstream.h"
#include "wx/variant.h"
#include "wx/filename.h"
#include "wx/tokenzr.h"

#include "wx/xml/xml.h"

#include "wxsqlite3/wxsqlite3.h"
#include "wxsqlite3/sqlite3.h"

#include "fileutils/fileutils.h"

#include "pixie/pxobjectstore.h"
#include "pixie/pxstorage_sql.h"
#include "pixie/pxmodule.h"
#include "pixie/pxtxtstrmex.h"
#include "pixie/pxsqlstream.h"
#include "pixie/pxprojecttemplate.h"

#if 0
// Not used
static wxString UTF8toWxString(const char* localValue)
{
#if wxUSE_UNICODE
  return wxString(localValue, wxConvUTF8);
#else
  return wxString(wxConvUTF8.cMB2WC(localValue), *wxConvCurrent);
#endif
}
#endif

IMPLEMENT_DYNAMIC_CLASS(pxProjectSQLStorage, pxProjectStorage)

pxProjectSQLStorage::pxProjectSQLStorage()
{
    m_db = NULL;
}

pxProjectSQLStorage::~pxProjectSQLStorage()
{
    delete m_db;
}

pxProjectStorage* pxProjectSQLStorage::Clone()
{
    pxProjectSQLStorage* storage = new pxProjectSQLStorage;
    return storage;
}

// Initialises data for new project.
bool pxProjectSQLStorage::NewProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxDocumentData* WXUNUSED(data))
{
    project->SetFilename(filename);
    project->SetProjectNamed(true);

    if (!InitialiseDatabase(project, filename))
        return false;

    if (!m_db->IsOpen())
    {
        delete m_db;
        m_db = NULL;

        return false;
    }

    project->SetAllModified(true);

    return true;
}

// Loads the project.
bool pxProjectSQLStorage::OpenProject(pxProjectManager* manager, pxProject* project, const wxString& filename, pxProject::pxProjectFailureReason& failureReason)
{
    failureReason = pxProject::pxProjectFailure_Unknown;

    pxProjectTemplate* projectTemplate = project->GetTemplate();
    wxASSERT (projectTemplate != NULL);
    if (!projectTemplate)
        return false;
    wxString projectName = projectTemplate->GetDisplayName();

    if (!wxFileExists(filename))
    {
        pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()),
            pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    wxString actualFilename = filename;
    if (!project->GetTempFilename().IsEmpty())
    {
        actualFilename = project->GetTempFilename();
        project->SetFileTimeStampWhenCopied(wxFileName(filename).GetModificationTime());
        if (!wxCopyFile(filename, actualFilename))
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()),
                pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }
    }
        
    if (!m_db)
        m_db = new wxSQLite3Database;
    
    wxBusyCursor cursor;

    m_db->Open(actualFilename);

    if (!m_db->IsOpen())
    {
        delete m_db;
        m_db = NULL;
        pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    m_metaData.m_dbFormatVersion = pxPIXIE_SQL_FORMAT_VERSION;
    if (!LoadMetaData(project, m_metaData))
    {
        pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot read the metadata in this %s file. It may be corrupt."), projectName.c_str()), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
#if 1 // ndef __WXDEBUG__
        delete m_db;
        m_db = NULL;
        failureReason = pxProject::pxProjectFailure_BadMetaData;
        return false;
#endif
    }

    // Don't ask if we knowingly open a read-only file
    if (!project->IsReadOnly() && (pxIsReadOnly(filename) || FileUtilities::IsDirReadOnly(wxPathOnly(filename))))
    {
        int ans = pxGetProjectManager().MsgBox(wxString::Format(_("This %s file is read-only. Do you still want to open it?"), projectName.c_str()),
            pxGetProjectManager().GetAppTitle(), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow());
        if (ans == wxNO)
        {
            delete m_db;
            m_db = NULL;
            failureReason = pxProject::pxProjectFailure_Cancelled;
            return false;
        }

        project->SetReadOnly(true);
    }

    // Check if there is data to recover. If the user cancelled it,
    // don't continue with opening the project.
    if (!project->IsReadOnly() && !RecoverFromAutoSaveData(project))
    {
        delete m_db;
        m_db = NULL;
        failureReason = pxProject::pxProjectFailure_Cancelled;
        return false;
    }

    // Use binary stream only for this file storage implementation - not much
    // point in storing as XML.

    wxsqlite_int64 rowId = 0;
    if (RowExists(wxT("ProjectIndex"), wxT("index"), & rowId))
    {
        wxSQLBlobInputStream blobStream(m_db, wxT("ProjectIndex"), wxT("Data"), rowId);
    
        if (!project->ReadIndexBinary(blobStream))
        {
            delete m_db;
            m_db = NULL;

            // So far, the only reason to return false from ReadIndexBinary.
            failureReason = pxProject::pxProjectFailure_UnknownDocumentType;
            return false;
        }

        if (project->CanSaveProjectData())
        {
            if (!project->LoadProjectData(blobStream))
            {
                // TODO: error message?
            }
        }

        // Checks with the specific project whether there is a file version conflict.
        // By default, this simply returns true.
        // We assume that the UI is taken care of in PerformVersionCheck and the project open then silently fails.
        if (!project->PerformVersionCheck())
        {
            delete m_db;
            m_db = NULL;

            failureReason = pxProject::pxProjectFailure_Cancelled;

            return false;
        }
    }

    wxsqlite_int64 memoRowId = 0;
    if (project->CanSaveMemoData() && !IsSingleFileBasedStorage() && RowExists(wxT("ProjectIndex"), wxT("memo"), & memoRowId))
    {
        wxSQLBlobInputStream blobStream(m_db, wxT("ProjectIndex"), wxT("Data"), memoRowId);
    
        if (!project->LoadMemoData(blobStream))
        {
            // TODO: error message?
        }
    }

    project->SetLastAutoSavedTime(wxGetLocalTime());

    return true;
}

// Cleans up the project.
bool pxProjectSQLStorage::CleanUpProject(pxProjectManager* manager, pxProject* project)
{
    PurgeDeletingObjects(project);
    if (m_db)
        delete m_db;
    m_db = NULL;

    CopyFromTemporaryFileIfNecessary(project, true /* delete old file */);
    project->SetTempFilename(wxEmptyString);

    return true;
}

// Saves the project.
bool pxProjectSQLStorage::SaveProject(pxProjectManager* manager, pxProject* project, int flags)
{
    if (!m_db)
        return false;

    bool wasModified = project->IsModified();

    if (project->IsProjectNamed())
    {
        if (project->IsContentModified() && !project->SaveDocuments(flags))
            return false;

        if (project->IsIndexModified() && !SaveIndex(project))
            return false;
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

            if (project->IsIndexModified() && !SaveIndex(project))
                return false;

            if (project->IsContentModified() && !project->SaveDocuments())
                return false;            
        }
        else
            return false;
    }

    project->SetLastAutoSavedTime(wxGetLocalTime());

    if (wasModified)
    {
        project->NotifyCombinedSave();

        FillMetaData(project, m_metaData, false /* for save, not autosave */);
        SaveMetaData(project, m_metaData);

        // Clear global auto-save info if present
        if (manager->GetAutoSaveRegistry().RemoveByOriginalFilename(project->GetFilename()))
            manager->GetAutoSaveRegistry().SaveRegistry();
    }

    if (!IsSingleFileBasedStorage())
        SaveMemoData(project);

    if (!project->GetTempFilename().IsEmpty() && pxGetProjectManager().GetTemporaryEditingSyncOnSaveProject())
    {
        // Copy back to the original file if we're editing in a temporary location
        CopyFromTemporaryFileIfNecessary(project, false);
    }

    return true;
}

// Save project if it has been modified, prompting if prompt is true.
bool pxProjectSQLStorage::SaveProjectIfModified(pxProjectManager* manager, pxProject* project, bool prompt)
{
    if (!m_db)
        return false;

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
    {
        // See if there is auto-save info, and clear if necessary, because
        // at this point with no index changes and about to quit we should
        // have no auto-save info.
        bool changed = false;
        wxUnusedVar(changed);
        if (!project->IsReadOnly())
        {
            pxSQLMetaData metaData;
            if (LoadMetaData(project, metaData))
            {
                if (metaData.m_hasAutoSave)
                {
                    ClearAutoSaveData(project);
                    
                    metaData.m_hasAutoSave = false;
                    metaData.m_deletedObjects.Clear();
                    metaData.m_addedObjects.Clear();
                    
                    SaveMetaData(project, metaData);
                    changed = true;
                }
            }
        }

        if (!IsSingleFileBasedStorage())
        {
            SaveMemoData(project);
            changed = true;
        }

        return true;
    }
}

// Copies from temporary file to original file if required
bool pxProjectSQLStorage::CopyFromTemporaryFileIfNecessary(pxProject* project, bool deleteFile)
{
    if (!project->IsReadOnly() && !project->GetTempFilename().IsEmpty())
    {
        bool success = false;
        wxString tmpFilename = project->GetTempFilename();
        wxString filename = project->GetFilename();

        // Let's not report the errors because they will appear AFTER we successfully
        // copy the file after an initial failure, and confuse the user.
        {
            wxLogNull noLog;
            while (!(success = wxCopyFile(tmpFilename, filename)))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), filename.c_str());
                if (wxNO == pxGetProjectManager().MsgBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                    break;
            }
        }

        if (!success)
        {
            wxString msg;
            msg.Printf(_("Could not copy %s to %s.\nPlease manually copy it."), tmpFilename.c_str(), filename.c_str());
            pxGetProjectManager().MsgBox(msg, _("File Save Problem"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());            
        }

        if (success && deleteFile)
        {
            bool success2 = wxRemoveFile(tmpFilename);
            wxUnusedVar(success2);
            wxASSERT(success2);
        }
        return success;
    }
    else if (project->IsReadOnly() && !project->GetTempFilename().IsEmpty() && deleteFile)
    {
        wxString tmpFilename = project->GetTempFilename();
        bool success = wxRemoveFile(tmpFilename);
        wxASSERT(success);
        return success;
    }

    return true;
}

// Saves the project to a new location.
bool pxProjectSQLStorage::SaveProjectAs(pxProjectManager* manager, pxProject* project)
{
    pxProjectTemplate* projectTemplate = project->GetTemplate();
    wxASSERT (projectTemplate != NULL);
    if (!projectTemplate)
        return false;

    wxString projectName = projectTemplate->GetDisplayName();
        wxString wildcard = projectTemplate->GetFilter();
    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save As"), wxPathOnly(project->GetFilename()), wxFileNameFromPath(project->GetFilename()),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();

        wxString tempFilename;
        bool copiedTempFile = false;
        wxString currentActualFilename = project->GetFilename();
        if (!project->GetTempFilename().IsEmpty())
            currentActualFilename = project->GetTempFilename();

        if (project->IsModified() && !project->IsReadOnly())
        {
            // Make a copy of the original file so we can restore it after saving
            tempFilename = FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), wxFileNameFromPath(project->GetFilename()) + wxT(".tmp"));
            copiedTempFile = wxCopyFile(currentActualFilename, tempFilename);

            if (!project->Save(pxSAVE_QUIET))
            {
                if (copiedTempFile)
                    wxRemoveFile(tempFilename);
                return false;
            }
        }
        else if (!project->IsModified() && !project->IsReadOnly() && !project->GetTempFilename().IsEmpty())
        {
            // Make sure we return any edits in the temporary folder, to the actual file.
            wxCopyFile(project->GetTempFilename(), project->GetFilename());

            pxGetProjectManager().GetAutoSaveRegistry().RemoveRelocatedByOriginalFilename(project->GetFilename());
            pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();
        }

        wxString f1 = project->GetFilename();
        wxString f2 = filename;

#ifdef __WXMSW__
        if (f1.Lower() == f2.Lower())
#else
        if (f1 == f2)
#endif
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot save to the same location.")), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            if (copiedTempFile)
                wxRemoveFile(tempFilename);
            return false;
        }

        wxString newTempEditingFilename, actualNewFilename;
        if (pxGetProjectManager().GetTemporaryEditingFile(filename, newTempEditingFilename) && !newTempEditingFilename.IsEmpty() && newTempEditingFilename != filename)
            actualNewFilename = newTempEditingFilename;
        else
            actualNewFilename = filename;

        if (!wxCopyFile(currentActualFilename, actualNewFilename))
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            if (copiedTempFile)
                wxRemoveFile(tempFilename);
            return false;
        }

        if (!project->GetFileLockInfo().GetSessionId().IsEmpty() && project->GetFileLockInfo().HasLock(project->GetFilename()))
        {
            wxString oldLockFile = wxFileLockInfo::GetLockFilename(project->GetFilename());
            wxString newLockFile = wxFileLockInfo::GetLockFilename(filename);
            wxCopyFile(oldLockFile, newLockFile);
            wxRemoveFile(oldLockFile);
        }

        if (m_db)
        {
            delete m_db;
            m_db = NULL;
        }

        if (!newTempEditingFilename.IsEmpty() && newTempEditingFilename != filename)
            project->SetTempFilename(newTempEditingFilename);
        else
        {
            if (!project->GetTempFilename().IsEmpty())
                wxRemoveFile(project->GetTempFilename());
            project->SetTempFilename(wxEmptyString);
        }

        m_db = new wxSQLite3Database;

        if (!project->GetTempFilename().IsEmpty())
            m_db->Open(project->GetTempFilename());
        else
            m_db->Open(filename);

        project->SetFilename(filename);

        if (copiedTempFile && wxFileExists(tempFilename))
        {
            // Copy back the original file in case we made modifications
            // before calling SaveAs
            if (wxRemoveFile(f1))
            {
                if (!wxRenameFile(tempFilename, f1))
                {
                    wxCopyFile(tempFilename, f1);
                    wxRemoveFile(tempFilename);
                }
            }
        }
        
        if (!m_db->IsOpen())
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, cannot open this %s file."), projectName.c_str()), pxGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        if (!project->GetTempFilename().IsEmpty())
        {
            pxGetProjectManager().GetAutoSaveRegistry().AddRelocated(project->GetFilename(), project->GetTempFilename());
            pxGetProjectManager().GetAutoSaveRegistry().SaveRegistry();
        }

        project->RefreshProjectTitle();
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
    return false;
}

// Cancel index changes for this project (e.g. when closing without saving)
bool pxProjectSQLStorage::CancelProjectIndexChanges(pxProjectManager* manager, pxProject* project)
{
    project->SetAllModified(false);
    
    // Trashing the project, so remove related clipboard data
    manager->ClearClipboardIfFromProject(project);

    // Delete added objects here
    size_t i;
    for (i = 0; i < project->GetAddList().GetCount(); i++)
    {
        wxString id = project->GetAddList()[i];
        DeleteDocumentObject(wxT("ProjectObjects"), id);
    }

    project->ClearAddList();

    // Forget about deleting the files for the notes we have removed
    // since last saving
    project->ClearDeleteList();

    // See if there is auto-save info, and clear if necessary
    {
        pxSQLMetaData metaData;
        if (LoadMetaData(project, metaData))
        {
            if (metaData.m_hasAutoSave)
            {
                ClearAutoSaveData(project);

                metaData.m_hasAutoSave = false;
                metaData.m_deletedObjects.Clear();
                metaData.m_addedObjects.Clear();

                SaveMetaData(project, metaData);
            }
        }
    }

    return true;
}

// Auto-save project
bool pxProjectSQLStorage::AutoSaveProject(pxProjectManager* manager, pxProject* project)
{
    // If content or index are modified, save changed objects and index in the auto-save tables
    // and save meta-data.
    if (project->IsModified())
    {
        bool savedIndex = false;
        int saveCount = 0;
        int mustSaveCount = 0;

        if (project->GetLastAutoSavedTime() < project->GetLastModified())
        {
            mustSaveCount ++;
        }

        pxDocumentPtrArray docs;
        if (project->FindModifiedDocuments(docs, false))
        {
            size_t i;
            for (i = 0; i < docs.GetCount(); i++)
            {
                pxDocument* doc = docs[i];
                if (doc->GetTimeLastSaved() < doc->GetTimeLastModified())
                {
                    mustSaveCount ++;
                }
            }
        }

        if (mustSaveCount > 0)
        {
            wxBusyCursor busy;
            if (pxGetProjectManager().GetMainFrame() && pxGetProjectManager().GetMainFrame()->GetStatusBar())
                pxGetProjectManager().GetMainFrame()->GetStatusBar()->PushStatusText(_("Auto-saving..."));

            pxStorageContext context = GetStorageContext(project, pxStorageContextAutoSave);

            if (project->GetLastAutoSavedTime() < project->GetLastModified())
            {
                savedIndex = true;
                saveCount ++;
                if (!DoSaveIndex(project, wxT("ProjectIndexAutoSave"), true, true))
                    return false;
            }

            if (project->FindModifiedDocuments(docs, false))
            {
                size_t i;
                for (i = 0; i < docs.GetCount(); i++)
                {
                    pxDocument* doc = docs[i];
                    if (doc->GetTimeLastSaved() < doc->GetTimeLastModified())
                    {
                        if (doc->GetView())
                            doc->GetView()->TransferDataToDocument(doc);
                        DoSaveDocument(manager, project, doc, wxT("ProjectObjectsAutoSave"), 0);

                        if (doc->HasCustomData())
                            doc->SaveCustomData(context);

                        doc->SetTimeLastSaved(wxGetLocalTime());

                        saveCount ++;
                    }
                }
            }

            if (saveCount > 0)
            {
                FillMetaData(project, m_metaData, true /* for auto-save */);
                SaveMetaData(project, m_metaData);
            }

            if (savedIndex)
            {
                project->SetLastAutoSavedTime(wxGetLocalTime());
                manager->GetAutoSaveRegistry().Add(project->GetFilename(), project->GetFilename());
            }

            if (!project->GetTempFilename().IsEmpty() && pxGetProjectManager().GetTemporaryEditingSyncOnAutoSave())
            {
                // Copy back to the original file if we're editing in a temporary location
                CopyFromTemporaryFileIfNecessary(project, false);
            }

            if (pxGetProjectManager().GetMainFrame() && pxGetProjectManager().GetMainFrame()->GetStatusBar())
                pxGetProjectManager().GetMainFrame()->GetStatusBar()->PopStatusText();
        }
    }

    return true;
}

// Clear auto-save data
bool pxProjectSQLStorage::ClearAutoSaveData(pxProject* project)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    bool success = true;

    // Delete auto-save documents
    pxObjectStore store(m_db);
    if (store.HasTable(wxT("ProjectObjectsAutoSave")) && store.TableContainsData(wxT("ProjectObjectsAutoSave")))
    {
        try
        {
            wxString sql;
            sql << wxT("DELETE FROM ProjectObjectsAutoSave") << wxT(" ;");
            int ret = m_db->ExecuteUpdate(sql);
            if (ret != SQLITE_OK)
                success = false;
        }
        catch (wxSQLite3Exception& e)
        {
            wxLogError(wxT("pxProjectSQLStorage::ClearAutoSaveData - ") + e.GetMessage());
            return false;
        }
    }

    if (store.HasTable(wxT("ProjectIndexAutoSave")) && store.TableContainsData(wxT("ProjectIndexAutoSave")))
    {
        try
        {
            wxString sql;
            sql << wxT("DELETE FROM ProjectIndexAutoSave") << wxT(" ;");
            int ret = m_db->ExecuteUpdate(sql);
            if (ret != SQLITE_OK)
                success = false;
        }
        catch (wxSQLite3Exception& e)
        {
            wxLogError(wxT("pxProjectSQLStorage::ClearAutoSaveData - ") + e.GetMessage());
            return false;
        }
    }
    
    return success;
}

// Recover data from auto-save.
// We want to:
// (1) Transfer the auto-saved objects to ProjectObjects.
// (2) Copy the auto-saved index to ProjectIndex.
// (3) Clear auto-save data.
// This function returns false if recovery was cancelled, meaning
// 'don't open this file'.
bool pxProjectSQLStorage::RecoverFromAutoSaveData(pxProject* project)
{
    if (m_metaData.m_hasAutoSave)
    {
        // Replace this with a fancier dialog eventually.
        wxString msg;
        msg << _("The application may have terminated abnormally and\nauto-save data is available.\n\n");
        msg << _("Would you like to recover the auto-saved data?\nIf you click on No, auto-saved data will be permanently deleted.\n\n");
        msg << _("If you click on Cancel, the project will not be opened\nand you will be prompted again next time.\n\n");
        msg << _("The project was last manually saved at ") << m_metaData.m_lastSaveTime << wxT(".\n");
        msg << _("The project was auto-saved at ") << m_metaData.m_lastAutoSaveTime << wxT(".");

        int ans = pxGetProjectManager().MsgBox(msg, _("Project File Recovery"), wxYES_NO|wxCANCEL|wxICON_QUESTION);
        if (ans == wxCANCEL)
            return false;
        if (ans == wxYES)
        {
            // Recover data

            // First delete the objects that had been deleted after the last manual save but
            // before the last auto-save, since this represents the more up-to-date state.
            size_t i;
            for (i = 0; i < m_metaData.m_deletedObjects.GetCount(); i++)
            {
                wxString key = m_metaData.m_deletedObjects[i];
                DeleteDocumentObject(wxT("ProjectObjects"), key);
                DeleteDocumentObject(wxT("ProjectObjectsAutoSave"), key);
            }

            RestoreAutoSaveIndex();
            RestoreAutoSaveDocuments();
        }
        else
        {
            // Delete the objects that had been added between the last manual
            // save and last auto-save, since the user wants to revert to the
            // previous state (as if he has closed the project and discarded changes).
            size_t i;
            for (i = 0; i < m_metaData.m_addedObjects.GetCount(); i++)
            {
                wxString key = m_metaData.m_addedObjects[i];
                DeleteDocumentObject(wxT("ProjectObjects"), key);
                DeleteDocumentObject(wxT("ProjectObjectsAutoSave"), key);
            }
        }

        // Remove auto-save data if either Yes or No was clicked.
        ClearAutoSaveData(project);

        m_metaData.m_hasAutoSave = false;
        m_metaData.m_deletedObjects.Clear();
        m_metaData.m_addedObjects.Clear();
        
        SaveMetaData(project, m_metaData);
    }
    else
    {
        // Delete any old auto-save data, just in case.
        if (!project->IsReadOnly())
            ClearAutoSaveData(project);
    }

    return true;
}

// Copy auto-saved index to regular index
bool pxProjectSQLStorage::RestoreAutoSaveIndex()
{
    try
    {
        wxString sql = wxT("INSERT OR REPLACE INTO ProjectIndex SELECT * FROM ProjectIndexAutoSave WHERE Id='index';");
        int rowsModified = m_db->ExecuteUpdate(sql);
        return (rowsModified == 1);
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxProjectSQLStorage::RestoreAutoSaveIndex - ") + e.GetMessage());
        return false;
    }
    
    return true;
}

// Copy auto-saved docuemnts to regular data store
bool pxProjectSQLStorage::RestoreAutoSaveDocuments()
{
    try
    {
        wxArrayString ids;
        wxString selectQuery = wxT("SELECT Id FROM ProjectObjectsAutoSave;");
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(selectQuery);
        
        while (resultSet.NextRow())
        {                            
            wxString id = resultSet.GetString(wxT("Id"));
            ids.Add(id);
        }

        size_t i;
        for (i = 0; i < ids.GetCount(); i++)
        {
            wxString id = ids[i];
            wxString sql = wxString(wxT("INSERT OR REPLACE INTO ProjectObjects SELECT * FROM ProjectObjectsAutoSave WHERE Id='")) << id << wxT("';");
            int rowsModified = m_db->ExecuteUpdate(sql);
            wxUnusedVar(rowsModified);
        }
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxProjectSQLStorage::RestoreAutoSaveDocuments - ") + e.GetMessage());
        return false;
    }
    return true;
}

bool pxProjectSQLStorage::SaveDocumentsAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
    wxASSERT(false);
    return true;
}

// Save to new folder.
bool pxProjectSQLStorage::SaveAs(pxDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
    wxASSERT(false);
    return false;
}

bool pxProjectSQLStorage::SaveIndex(pxProject* project)
{
    if (!m_db)
    {
        wxASSERT (project->IsProjectNamed());

        if (!project->IsProjectNamed())
            return false;
        InitialiseDatabase(project, project->GetFilename());
    }

    wxBusyCursor cursor;
    bool success = DoSaveIndex(project);

    pxGetProjectManager().ClearClipboardIfFromProject(project);

    // Delete removed objects here
    PurgeDeletingObjects(project);

    // We can forget about deleting any added files now.
    project->ClearAddList();

    if (success)
        project->SetIndexModified(false);
    
    pxGetProjectManager().RefreshTitles();    
    pxGetProjectManager().GetFileHistory().AddFileToHistory(project->GetFilename());

    if (success)
        SaveMemoData(project);

    return success;
}

// Save the project index
bool pxProjectSQLStorage::DoSaveIndex(pxProject* project, const wxString& tableName, bool suppressHandlers, bool forceNoBackup)
{
    // Give modules a chance to do something
    pxModuleList::Node *node;
    if (!suppressHandlers)
    {
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePre(project, project->GetFilename()))
                return false;
        }
    }

    bool success = true;

    {
        wxMemoryOutputStream memStream;
        {
            wxDataOutputStream dataStream(memStream);
            success = project->SaveIndex(memStream, dataStream);
        }
        
        if (!success)
            return false;

        if (project->CanSaveProjectData())
        {
            if (!project->SaveProjectData(memStream))
            {
                // TODO: error message?
            }
        }
        
        if (RowExists(tableName, wxT("index")))
        {
            success = UpdateRow(tableName, wxT("index"), wxEmptyString, wxT("Index"), project->GetProjectName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
        else
        {
            success = InsertRow(tableName, wxT("index"), wxEmptyString, wxT("Index"), project->GetProjectName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
    }
    
    if (!suppressHandlers)
    {
        // Give modules a chance to do something
        for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
        {
            if (!node->GetData()->OnProjectSavePost(project, project->GetFilename()))
                return false;
        }
    }

    if (!success)
    {
        wxString label(_("this project"));
        // At least allow the user to quit if the project can't be saved.
        wxString msg;
        msg.Printf(_("Could not save %s.\nIgnore the error and continue? Pressing Yes may result in data loss."), label.c_str());
        msg += wxT("\n");
        msg += _("You may be able to fix the project by compacting it.");
        if (wxNO == pxGetProjectManager().MsgBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
            return false;
    }

    return true;
}

// Purge all to-delete objects, or just the children of the given document.
bool pxProjectSQLStorage::PurgeDeletingObjects(pxProject* project, pxDocument* childrenOnly)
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
                DeleteDocumentObject(wxT("ProjectObjects"), id);
                project->GetDeleteList().Remove(id);
            }
        }
    }
    else
    {
        // Delete removed objects here
        size_t i;
        for (i = 0; i < project->GetDeleteList().GetCount(); i++)
        {
            wxString id = project->GetDeleteList()[i];
            DeleteDocumentObject(wxT("ProjectObjects"), id);
        }
        project->ClearDeleteList();
    }
    return true;
}

// Save project memo data
bool pxProjectSQLStorage::SaveMemoData(pxProject* project)
{
    wxString filename = project->GetFilename();

    // Save memo data - a small amount of optional project-related data such as last-opened document,
    // window layout etc, unconnected with whether the actual project has been modified.
    if (!project->IsReadOnly() && !pxIsReadOnly(filename) && project->CanSaveMemoData() && project->MemoDataChanged())
    {
        wxMemoryOutputStream memStream;
        
        bool success = false;
        wxUnusedVar(success);
        {
            success = project->SaveMemoData(memStream);
        }
        
        if (RowExists(wxT("ProjectIndex"), wxT("memo")))
        {
            UpdateRow(wxT("ProjectIndex"), wxT("memo"), wxEmptyString, wxT("Memo"), project->GetProjectName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
        else
        {
            InsertRow(wxT("ProjectIndex"), wxT("memo"), wxEmptyString, wxT("Memo"), project->GetProjectName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
    }
    
    return true;
}

// Loads a single document.
pxDocument* pxProjectSQLStorage::OpenDocument(pxProjectManager* manager, pxProject* project, const wxString& name)
{
    return NULL;
}

// Reads a single document.
bool pxProjectSQLStorage::ReadDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    wxASSERT(doc->GetId() != 0);

    wxString key = GetDocumentKey(doc);

    wxsqlite_int64 rowId = 0;

    bool success = false;

    if (RowExists(wxT("ProjectObjects"), key, & rowId))
    {
        wxSQLBlobInputStream blobStream(m_db, wxT("ProjectObjects"), wxT("Data"), rowId);
        if (!blobStream.IsOk())
        {
            success = false;
        }

        if (doc->LoadStream(blobStream))
        {
            doc->SetModified(false);
            doc->SetLoaded(true);
            
            success = true;
        }
        else
        {
            success = false;
        }
    }

    if (!success)
    {
        if (!doc->HandleLoadFailure())
        {
            wxString docName = doc->GetName();
            wxLogError(wxString::Format(_("Could not load %s."), docName.c_str()));
            return false;
        }
        else
        {
            doc->SetModified(false);
            doc->SetLoaded(true);

            wxString docName = doc->GetName();
            wxLogError(wxString::Format(_("Could not load %s; the document was reset."), docName.c_str()));
            return true;
        }
    }

    return true;
}

// Saves a single document.
bool pxProjectSQLStorage::SaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags)
{
    if (!doc->ShouldSave())
        return true;

    bool success = DoSaveDocument(manager, project, doc, wxT("ProjectObjects"), flags);
    if (success)
    {
        if (doc->HasCustomData())
            doc->SaveCustomData(project->GetStorageContext(pxStorageContextSave));

        doc->SetModified(false);

        // If this was saved individually, we don't want the older auto-save info
        // to be used if it crashed soon after and we then recovered data,
        // since the newer data would be overridden by older.
        // So delete any auto-save info associated with this document.
        // JACS 2013-01-15: always do this regardless of flag passed.

        if (m_metaData.m_hasAutoSave /* && (flags & pxSAVE_INDIVIDUAL) */)
        {
            DeleteDocumentObject(wxT("ProjectObjectsAutoSave"), GetDocumentKey(doc));

            // TODO: should also delete the auto-saved custom data
        }

        return true;
    }
    else
        return false;
}

// Save document to db
bool pxProjectSQLStorage::DoSaveDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, const wxString& tableName, int flags)
{
    {
        wxMemoryOutputStream memStream;
        
        bool success = doc->SaveStream(memStream);

        if (success)
        {

            // Actually, don't need this, done in pxProjectSQLStorage::SaveDocument
#if 0
            if ((flags & pxSAVE_AUTOSAVE) == 0)
                doc->SetModified(false);
#endif
            wxString className = doc->GetClassInfo()->GetClassName();
            wxString key = GetDocumentKey(doc);
            wxString parentKey;
            if (doc->GetParent())
                parentKey = GetDocumentKey(doc->GetParent());

            if (RowExists(tableName, key))
            {
                success = UpdateRow(tableName, key, parentKey, className, doc->GetName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
            }
            else
            {
                success = InsertRow(tableName, key, parentKey, className, doc->GetName(), (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
            }
        }
        
        if (!success)
        {
            wxString docName = doc->GetName();
#if 1
            // At least allow the user to quit if the document can't be saved.
            wxString msg;
            msg.Printf(_("Could not save %s.\nIgnore the error and continue? Pressing Yes may result in data loss."), docName.c_str());
            msg += wxT("\n");
            msg += _("You may be able to fix the project by compacting it.");
            if (wxNO == pxGetProjectManager().MsgBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                return false;
            else
            {
                doc->SetModified(false);
                return true;
            }
#else
            wxLogError(wxString::Format(_("Could not save %s."), docName.c_str()));
            return false;
#endif
        }
        else
            return true;
    }
    return false;
}

// Deletes the document object by key, if it exists
bool pxProjectSQLStorage::DeleteDocumentObject(const wxString& tableName, const wxString& id)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    pxObjectStore store(m_db);
    return store.DeleteObject(tableName, id);
}

// Renames file when title changed
bool pxProjectSQLStorage::RenameOnTitleChange(pxView* view, const wxString& title)
{
    // Not relevant for SQL storage
    return false;
}

// Returns the key for storing/retrieving the document.
wxString pxProjectSQLStorage::GetDocumentKey(pxDocument* doc) const
{
    wxString idStr = wxString::Format(wxT("%ld"), doc->GetId());
    return idStr;
}

// Returns the key for storing/retrieving the document.
wxString pxProjectSQLStorage::GetDocumentKey(long id) const
{
    wxString idStr = wxString::Format(wxT("%ld"), id);
    return idStr;
}

// Initializes new document
bool pxProjectSQLStorage::InitializeNewDocument(pxProjectManager* manager, pxProject* project, pxDocument* doc, int flags, pxDocumentData* data)
{
    doc->SetCreationDate(wxDateTime::Now()); // Set to current date

    // Save the empty file to mark the fact we've allocated ourselves
    // this filename
    doc->SetModified(true);
    doc->SetLoaded(true);

    // NB watch out for project not being saved after we've allocated a new
    // id. When might this happen? Project index must save current id.
    // Or, to be save, could save it in a table.
    doc->SetId(project->AllocateNewId());

    if (!doc->NewDocumentPrompt(wxTheApp->GetTopWindow() /* TODO: find parent frame */, flags, data))
        return false;

    project->SetIndexModified(true);

    if (doc->ShouldSave())
    {
        wxASSERT_MSG( (project != (pxProject*) NULL), _T("Project cannot be NULL in InitializeNewDocument"));

        if (project)
        {
            wxString key = GetDocumentKey(doc);
            
            project->AppendToAddList(key);
            project->RemoveFromDeleteList(key);
            
            return doc->Save(pxSAVE_QUIET);
        }
    }

    return true;
}

// Adds the underlying new object that was added, in case it needs
// to be deleted.
bool pxProjectSQLStorage::RecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave())
    {
        wxString key = GetDocumentKey(doc);
        project->AppendToAddList(key);
        project->RemoveFromDeleteList(key);
    }
    return true;
}

// Removes the underlying object from the add list.
bool pxProjectSQLStorage::UnrecordNewObject(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave())
    {
        wxString key = GetDocumentKey(doc);
        project->RemoveFromAddList(key);
    }
    return true;
}

// Schedules the underlying object for deletion (not done until
// the project is saved in case the user wants to revert changes).
// For file storage, it schedules the filename for deletion.
bool pxProjectSQLStorage::ScheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave())
    {
        wxString key = GetDocumentKey(doc);
        project->AppendToDeleteList(key);
    }
    return true;
}

// Unschedules the underlying object for deletion. That is, if the object
// was scheduled for deletion, removes it from the list.
bool pxProjectSQLStorage::UnscheduleObjectForDeletion(pxProjectManager* manager, pxProject* project, pxDocument* doc)
{
    if (doc->GetOwnsFile() && doc->ShouldSave())
    {
        wxString key = GetDocumentKey(doc);
        project->RemoveFromDeleteList(key);
    }
    return true;
}

// Returns a unique string identifier for the object - may be a file name, or string
// based on the id.
wxString pxProjectSQLStorage::GetUniqueIdentifier(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project), pxDocument* doc)
{
    return GetDocumentKey(doc);
}

// Implement loading a custom object
bool pxProjectSQLStorage::LoadCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context)
{
    wxString key = customObject->GetId();
    wxString title = customObject->GetTitle();
    wxString tableName = context.GetLocation();

    wxsqlite_int64 rowId = 0;

    if (RowExists(tableName, key, & rowId))
    {
        wxSQLBlobInputStream blobStream(m_db, tableName, wxT("Data"), rowId);
        if (!blobStream.IsOk())
        {
            wxLogError(wxString::Format(_("Could not load custom object %s."), title.c_str()));
            return false;
        }

        if (customObject->LoadStream(blobStream))
        {
            customObject->SetModified(false);
            customObject->SetLoaded(true);
            
            return true;
        }
        else
        {
            wxLogError(wxString::Format(_("Could not load custom object %s."), title.c_str()));
            return false;
        }
    }

    return false;
}

// Implement saving a custom object
bool pxProjectSQLStorage::SaveCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context)
{
    {
        wxMemoryOutputStream memStream;
        
        bool success = customObject->SaveStream(memStream);
        if (!success)
            return false;

        wxString tableName = context.GetLocation();
        wxString key = customObject->GetId();
        wxString dataType = customObject->GetDataType();
        wxString title = customObject->GetTitle();
        wxString parentKey;
        if (customObject->GetParentDocument())
            parentKey = GetDocumentKey(customObject->GetParentDocument());
        
        if (RowExists(tableName, key))
        {
            success = UpdateRow(tableName, key, parentKey, dataType, title, (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
        else
        {
            // This object is new - add to the Add list if the parent is also in the add
            // list, so we know to delete it if we don't save the parent.
            if (project->GetAddList().Index(parentKey) != wxNOT_FOUND && project->GetAddList().Index(key) == wxNOT_FOUND)
                project->GetAddList().Add(key);

            success = InsertRow(tableName, key, parentKey, dataType, title, (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
        }
        
        if (!success)
        {
            wxLogError(wxString::Format(_("Could not save custom object %s."), title.c_str()));
            return false;
        }
        else
            return true;
    }
    return false;
}

// Implement deleting a custom object immediately
bool pxProjectSQLStorage::DeleteCustomObject(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context)
{
    wxString tableName = context.GetLocation();
    wxString key = customObject->GetId();

    return DeleteDocumentObject(tableName, key);
}

// Implement testing for custom object existence
bool pxProjectSQLStorage::CustomObjectExists(pxProject* project, pxCustomObject* customObject, const pxStorageContext& context)
{
    wxString key = customObject->GetId();
    wxString title = customObject->GetTitle();
    wxString tableName = context.GetLocation();

    wxsqlite_int64 rowId = 0;

    return RowExists(tableName, key, & rowId);
}

// Gets an appropriate load, save or auto-save context
pxStorageContext pxProjectSQLStorage::GetStorageContext(pxProject* project, pxStorageContextType contextType) const
{
    if (contextType == pxStorageContextAutoSave)
        return pxStorageContext(project, wxT("ProjectObjectsAutoSave"));
    else
        return pxStorageContext(project, wxT("ProjectObjects"));
}

// Initialise a new database
bool pxProjectSQLStorage::InitialiseDatabase(pxProject* project, const wxString& filename)
{
    if (m_db)
    {
        delete m_db;
        m_db = NULL;
    }

    if (wxFileExists(filename))
    {
        if (!wxRemoveFile(filename))
            return false;
    }

    wxString filenameToUse = filename;
    if (!project->GetTempFilename().IsEmpty())
    {
        filenameToUse = project->GetTempFilename();
        if (wxFileExists(filenameToUse))
        {
            if (!wxRemoveFile(filenameToUse))
                return false;
        }
    }

    if (!m_db)
        m_db = new wxSQLite3Database;
    
    wxBusyCursor cursor;

    try
    {
        // Create database.
        m_db->Open(filenameToUse);
	    m_db->ExecuteUpdate(_T("CREATE TABLE ProjectObjects (\
  Id TEXT PRIMARY KEY,\
  ParentId TEXT,\
  DataType TEXT,\
  Title TEXT,\
  Data BLOB,\
  Thumbnail BLOB\
   );"));
	    m_db->ExecuteUpdate(_T("CREATE TABLE ProjectObjectsAutoSave (\
  Id TEXT PRIMARY KEY,\
  ParentId TEXT,\
  DataType TEXT,\
  Title TEXT,\
  Data BLOB,\
  Thumbnail BLOB\
   );"));
	    m_db->ExecuteUpdate(_T("CREATE TABLE ProjectIndex (\
  Id TEXT PRIMARY KEY,\
  ParentId TEXT,\
  DataType TEXT,\
  Title TEXT,\
  Data BLOB\
   );"));
	    m_db->ExecuteUpdate(_T("CREATE TABLE ProjectIndexAutoSave (\
  Id TEXT PRIMARY KEY,\
  ParentId TEXT,\
  DataType TEXT,\
  Title TEXT,\
  Data BLOB\
   );"));

        // N.B. to change the table, can use ALTER TABLE to add a column
        // or change name. Otherwise, store data in a temp table
        // and create new table.
        // E.g. ALTER TABLE test1 ADD COLUMN bar TEXT;
        CreateMetaDataTable(project);
    }
    catch (wxSQLite3Exception& e)
    {
        //int errorCode = e.GetErrorCode();
        wxString errMsg = e.GetMessage();

        wxLogError(wxT("pxProjectSQLStorage::InitialiseDatabase - ") + errMsg);

        return false;
    }
    return true;
}

#if 0
// Get the non-blob values from the row of an index or document table
bool pxProjectSQLStorage::GetDataRecordInfo(const wxString& tableName, wxString* id, wxString* dataType, wxString* title)
{
    return true;
}
#endif

// Load meta data
bool pxProjectSQLStorage::LoadMetaData(pxProject* project, pxSQLMetaData& metaData)
{
    wxString tableName = wxT("ProjectVariables");
    if (!HasTable(tableName))
    {
        metaData.m_valid = false;
        return false;
    }

    wxString sql;    
    sql << wxT("SELECT DbFormatVersion, HasAutoSave, LastSaveTime, LastAutoSaveTime, AutoSaveAddedObjects, AutoSaveDeletedObjects FROM '") << tableName << wxT("' WHERE Id = 'Current';") ;

    try
    {
        wxSQLite3ResultSet resultSet = m_db->ExecuteQuery(sql);
        
        if (resultSet.NextRow())
        {
            metaData.m_dbFormatVersion = resultSet.GetDouble(wxT("DbFormatVersion"));
            metaData.m_hasAutoSave = resultSet.GetInt(wxT("HasAutoSave")) != 0;
            metaData.m_lastSaveTime = resultSet.GetString(wxT("LastSaveTime"));
            metaData.m_lastAutoSaveTime = resultSet.GetString(wxT("LastAutoSaveTime"));
            
            wxString addedObjects = resultSet.GetString(wxT("AutoSaveAddedObjects"));
            metaData.StringToArray(addedObjects, metaData.m_addedObjects);
            
            wxString deletedObjects = resultSet.GetString(wxT("AutoSaveDeletedObjects"));
            metaData.StringToArray(deletedObjects, metaData.m_deletedObjects);
            
            metaData.m_valid = true;
            
            return true;
        }
        else
        {
            metaData.m_valid = false;
            return false;
        }
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxProjectSQLStorage::LoadMetaData - ") + e.GetMessage());
        metaData.m_valid = false;
        return false;
    }

    return true;
}

// Save meta data
bool pxProjectSQLStorage::SaveMetaData(pxProject* project, const pxSQLMetaData& metaData)
{
    wxString tableName = wxT("ProjectVariables");

    // Create table if necessary
    if (!HasTable(tableName))
    {
        if (!CreateMetaDataTable(project))
            return false;
    }

    wxString addedObjects, deletedObjects;

    int hasAutoSave = (int) metaData.m_hasAutoSave; 
    metaData.ArrayToString(metaData.m_addedObjects, addedObjects);
    metaData.ArrayToString(metaData.m_deletedObjects, deletedObjects);

    wxString sql;

    if (!RowExists(tableName, wxT("Current")))
    {
        sql = wxT("INSERT INTO ") + tableName + wxT(" VALUES ('Current', ?, ?, ?, ?, ?, ?);");
    }
    else
    {
        sql = wxT("UPDATE ") + tableName +
            wxT(" SET DbFormatVersion = ?, HasAutoSave = ?, LastSaveTime = ?, LastAutoSaveTime = ?, AutoSaveAddedObjects = ?, AutoSaveDeletedObjects = ? WHERE Id = 'Current';");
    }

    bool success = false;

    try
    {
        wxSQLite3Statement stmt = m_db->PrepareStatement(sql);
        stmt.Bind(1, metaData.m_dbFormatVersion);
        stmt.Bind(2, hasAutoSave);
        stmt.Bind(3, metaData.m_lastSaveTime);
        stmt.Bind(4, metaData.m_lastAutoSaveTime);
        stmt.Bind(5, addedObjects);
        stmt.Bind(6, deletedObjects);
        
        int rowsChanged = stmt.ExecuteUpdate();
        success = (rowsChanged == 1);
        stmt.Reset();
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxProjectSQLStorage::SaveMetaData - ") + e.GetMessage());
        return false;
    }

    return success;
}

// Fill meta data with current info
bool pxProjectSQLStorage::FillMetaData(pxProject* project, pxSQLMetaData& metaData, bool forAutoSave)
{
    metaData.m_valid = true;
    metaData.m_dbFormatVersion = pxPIXIE_SQL_FORMAT_VERSION;
    metaData.m_addedObjects.Clear();
    metaData.m_deletedObjects.Clear();

    if (forAutoSave)
    {
        metaData.m_addedObjects = project->GetAddList();
        metaData.m_deletedObjects = project->GetDeleteList();
        metaData.m_lastAutoSaveTime = wxDateTime::Now().Format();
        metaData.m_hasAutoSave = true;
    }
    else
    {
        // No added or deleted objects if not auto-saving.
        metaData.m_lastSaveTime = wxDateTime::Now().Format();
        metaData.m_hasAutoSave = false;
    }

    return true;
}

// Create ProjectVariables (metadata) table
bool pxProjectSQLStorage::CreateMetaDataTable(pxProject* project)
{
    try
    {
        m_db->ExecuteUpdate(_T("CREATE TABLE ProjectVariables (\
                                                             Id TEXT PRIMARY KEY,\
                                                             DbFormatVersion DOUBLE,\
                                                             HasAutoSave INTEGER,\
                                                             LastSaveTime TEXT,\
                                                             LastAutoSaveTime TEXT,\
                                                             AutoSaveAddedObjects TEXT,\
                                                             AutoSaveDeletedObjects TEXT\
                                                             );"));
    }
    catch (wxSQLite3Exception& e)
    {
        wxLogError(wxT("pxProjectSQLStorage::CreateMetaDataTable - ") + e.GetMessage());
        return false;
    }
    return true;
}

// Does this table exists?
bool pxProjectSQLStorage::HasTable(const wxString& tableName) const
{
    pxObjectStore store(m_db);
    return store.HasTable(tableName);
}


// Insert a row
bool pxProjectSQLStorage::InsertRow(const wxString& tableName, const wxString& id, const wxString& parentId, const wxString& dataType,
               const wxString& title, const unsigned char* blob, int blobSize)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    pxObjectStore store(m_db);
    return store.InsertRow(tableName, id, parentId, dataType, title, blob, blobSize);
}

// Update a row
bool pxProjectSQLStorage::UpdateRow(const wxString& tableName, const wxString& id,
               const wxString& parentId, const wxString& dataType, const wxString& title, const unsigned char* blob, int blobSize, bool updateBlob)
{
    wxASSERT (m_db != NULL);
    if (!m_db)
        return false;

    pxObjectStore store(m_db);
    return store.UpdateRow(tableName, id, parentId, dataType, title, blob, blobSize, updateBlob);
}

/// Returns the row id for the given table/main id
wxsqlite_int64 pxProjectSQLStorage::FindRowId(const wxString& tableName, const wxString& id)
{
    pxObjectStore store(m_db);
    return store.FindRowId(tableName, id);
}

// Returns true if the row exists, false otherwise.
bool pxProjectSQLStorage::RowExists(const wxString& tableName, const wxString& id, wxsqlite_int64* rid)
{
    pxObjectStore store(m_db);
    return store.RowExists(tableName, id, rid);
}

// Gets the identifiers of objects (custom or other objects) that are children of the given parent id.
bool pxProjectSQLStorage::GetChildren(pxProject* project, pxDocument* parent, wxArrayString& ids)
{
    pxObjectStore store(m_db);
    wxString parentId = GetDocumentKey(parent);
    return store.GetChildren(wxT("ProjectObjects"), parentId, ids);
}

// Supports thumbnails?
bool pxProjectSQLStorage::SupportsThumbnails(pxProjectManager* WXUNUSED(manager), pxProject* WXUNUSED(project))
{
    return true;
}

// Gets a thumbnail bundle for the given document
bool pxProjectSQLStorage::GetThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, pxThumbnailBundle& bundle, int flags)
{
    wxString tableName(wxT("ProjectObjects"));
    wxsqlite_int64 rid;
    wxString id = GetDocumentKey(doc);
    if (RowExists(tableName, id, & rid))
    {
        wxLogNull logNull;
        wxSQLBlobInputStream blobStream(m_db, tableName, wxT("Thumbnail"), rid);
        if (!blobStream.IsOk())
            return false;
    
        return (bundle.LoadStream(blobStream) && bundle.GetCount() > 0);
    }

    return false;
}

// Stores a thumbnail bundle for the given document
bool pxProjectSQLStorage::StoreThumbnailBundle(pxProjectManager* manager, pxProject* project, pxDocument* doc, const pxThumbnailBundle& bundle, int flags)
{
    wxString tableName(wxT("ProjectObjects"));
    wxMemoryOutputStream memStream;
    
    bool success = bundle.SaveStream(memStream);
    if (!success)
        return false;
    
    wxString key = GetDocumentKey(doc);
    
    if (RowExists(tableName, key))
    {
        pxObjectStore objectStore(m_db);
        return objectStore.WriteBlob(tableName, key, wxT("Thumbnail"),
            (const unsigned char*) memStream.GetOutputStreamBuffer()->GetBufferStart(), memStream.GetSize());
    }
    return false;
}

// Compact the project file
bool pxProjectSQLStorage::Compact(pxProjectManager* manager, pxProject* project)
{
    pxObjectStore store(m_db);
    if (store.Vacuum())
    {
        if (!project->GetTempFilename().IsEmpty() && pxGetProjectManager().GetTemporaryEditingSyncOnSaveProject())
        {
            // Copy back to the original file if we're editing in a temporary location
            CopyFromTemporaryFileIfNecessary(project, false);
        }

        return true;
    }
    else
        return false;
}


IMPLEMENT_DYNAMIC_CLASS(pxProjectSQLStorageHandler, pxProjectStorageHandler)

// Returns a new project storage object for this project file.
pxProjectStorage* pxProjectSQLStorageHandler::CreateProjectStorage(const wxString& filename, pxProject* project)
{
    return new pxProjectSQLStorage;
}

// Recover this project (or revert to previous document) and remove from registry.
// Either way, this project should be loaded.
bool pxProjectSQLStorageHandler::RecoverProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry)
{
    // Remove lock file if the user matched
    wxFileLockInfo info;
    if (info.LoadLockForFile(item.m_originalFilename) && info.LoadLockForFile(item.m_originalFilename))
    {
        if (info.GetSystemUserName() == wxGetUserName())
            info.RemoveLockForFile(item.m_originalFilename);
    }

    // Note that the calling code should make a copy of the item
    registry.RemoveByOriginalFilename(item.m_originalFilename);

    if (manager->FindProjectByFilename(item.m_originalFilename))
        // Already loaded, don't try again
        return true;
    else
        // We just open the project to trigger file recovery
        return NULL != manager->Open(item.m_originalFilename, false /* don't replace */);
}

// Recover this project that was being edited in a temporary file, and remove from registry.
// Either way, this project should be loaded.
bool pxProjectSQLStorageHandler::RecoverRelocatedProject(pxProjectManager* manager, const pxAutoSaveItem& item, pxAutoSaveRegistry& registry)
{
    // Remove lock file if the user matched
    wxFileLockInfo info;
    if (info.LoadLockForFile(item.m_originalFilename) && info.LoadLockForFile(item.m_originalFilename))
    {
        if (info.GetSystemUserName() == wxGetUserName())
            info.RemoveLockForFile(item.m_originalFilename);
    }

    if (item.m_originalFilename.IsEmpty() || item.m_autoSaveFilename.IsEmpty() || !wxFileExists(item.m_autoSaveFilename))
    {
        registry.RemoveRelocatedByOriginalFilename(item.m_originalFilename);
        return false;
    }

    if (!item.m_originalFilename.IsEmpty() && pxIsReadOnly(item.m_originalFilename))
    {
        // We were editing a read-only file, so don't recover.
        // TODO: consider still making it an option to save the file somewhere in case
        // the file somehow became read-only after editing.
        registry.RemoveRelocatedByOriginalFilename(item.m_originalFilename);
        return false;
    }

    wxDateTime originalFileModTime, tempFileModTime;
    if (!item.m_originalFilename.IsEmpty() && wxFileExists(item.m_originalFilename))
        originalFileModTime = wxFileName(item.m_originalFilename).GetModificationTime();
    tempFileModTime = wxFileName(item.m_autoSaveFilename).GetModificationTime();

    bool copyFileOverOriginal = false;
    bool saveToNewLocation = false;

    wxString generalMsg(_("For compatibility with the file syncing service you are using, your project was being edited in a temporary location when the application terminated abnormally."));
    generalMsg += wxT("\n\n");
    generalMsg += _("The original location was:");
    generalMsg += wxT("\n");
    if (!item.m_originalFilename.IsEmpty())
        generalMsg += item.m_originalFilename;
    generalMsg += wxT("\n");
    generalMsg += wxT("\n");
    generalMsg += _("The temporary location was:");
    generalMsg += wxT("\n");
    generalMsg += item.m_autoSaveFilename;
    generalMsg += wxT("\n\n");

    wxString choiceMsg = _("Do you want to copy the file from the temporary location to the original location (Yes), or save the temporary file to a new location (No), or do nothing (Cancel)?");

    if (item.m_originalFilename.IsEmpty() || !wxFileExists(item.m_originalFilename))
    {
        // We don't need any UI, we just copy the file to the required location
        copyFileOverOriginal = true;
    }
    else
    {
        wxString msg = generalMsg;
        if (originalFileModTime > tempFileModTime)
        {
            msg += _("The original file was modified more recently than the temporary editing file. It may have been synchronised from another computer, so you may wish to click 'No' to save the file in another location while you resolve the two modified files.");
            msg += wxT("\n\n");
            msg += choiceMsg;
        }
        else if (originalFileModTime < tempFileModTime)
        {
            msg += _("The temporary file was modified more recently than the original file. Clicking 'Yes' is recommended, to restore the temporary file as the application would have done before it crashed.");
            msg += wxT("\n\n");
            msg += choiceMsg;
        }
        else if (originalFileModTime == tempFileModTime)
        {
            msg += _("The temporary file and original file have identical last-modified times.");
            msg += wxT("\n\n");
            msg += choiceMsg;
        }

        int ans = pxGetProjectManager().MsgBox(msg, wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, pxGetProjectManager().GetMainFrame());
        if (ans == wxCANCEL)
        {
            registry.RemoveRelocatedByOriginalFilename(item.m_originalFilename);
            return false;
        }
        if (ans == wxYES)
            copyFileOverOriginal = true;
        else
            saveToNewLocation = true;
    }

    if (copyFileOverOriginal)
    {
        if (!wxCopyFile(item.m_autoSaveFilename, item.m_originalFilename))
        {
            pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, could not copy %s to %s."), item.m_autoSaveFilename.c_str(), item.m_originalFilename.c_str()));
            registry.RemoveRelocatedByOriginalFilename(item.m_originalFilename);
            return false;
        }
        else
        {
            wxRemoveFile(item.m_autoSaveFilename);
        }

        return NULL != manager->Open(item.m_originalFilename, false /* don't replace */);
    }
    else if (saveToNewLocation)
    {
        registry.RemoveRelocatedByOriginalFilename(item.m_originalFilename);

        wxString projectName = wxT("Project");
        wxString projectNameUpper;
        
        wxString wildcard;

        pxProjectTemplate* templ = pxGetProjectManager().FindProjectTemplateByExtension(FileUtilities::GetExtension(item.m_originalFilename));
        if (templ)
        {
            projectName = templ->GetDisplayName();
            wildcard = templ->GetFilter();
        }

        projectNameUpper = projectName;
        projectNameUpper[0] = wxToupper(projectName[0]);

        wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save ") + projectNameUpper, wxPathOnly(item.m_originalFilename), wxFileNameFromPath(item.m_originalFilename),
            wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            wxString copyTo = dialog.GetPath();
            if (!wxCopyFile(item.m_autoSaveFilename, copyTo))
            {
                pxGetProjectManager().MsgBox(wxString::Format(_("Sorry, could not copy %s to %s."), item.m_autoSaveFilename.c_str(), copyTo.c_str()));
                return false;
            }
            else
            {
                if (item.m_autoSaveFilename != copyTo)
                    wxRemoveFile(item.m_autoSaveFilename);
            }
            return NULL != manager->Open(copyTo, false /* don't replace */);
        }
        else
            return false;
    }
    return true;
}

// Metadata

pxSQLMetaData::pxSQLMetaData(const pxSQLMetaData& metaData)
{
    Init();

    Copy(metaData);
}

void pxSQLMetaData::operator=(const pxSQLMetaData& metaData)
{
    Copy(metaData);
}

void pxSQLMetaData::Init()
{
    m_dbFormatVersion = 0.0;
    m_hasAutoSave = false;
    m_valid = false;
}

void pxSQLMetaData::Copy(const pxSQLMetaData& metaData)
{
    m_dbFormatVersion = metaData.m_dbFormatVersion;
    m_hasAutoSave = metaData.m_hasAutoSave;
    m_lastSaveTime = metaData.m_lastSaveTime;
    m_lastAutoSaveTime = metaData.m_lastAutoSaveTime;
    m_addedObjects = metaData.m_addedObjects;
    m_deletedObjects = metaData.m_deletedObjects;
    m_valid = metaData.m_valid;
}

bool pxSQLMetaData::StringToArray(const wxString& str, wxArrayString& arr) const
{
    wxStringTokenizer tokenizer(str, wxT("|"));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        arr.Add(token);
    }
    return true;
}

bool pxSQLMetaData::ArrayToString(const wxArrayString& arr, wxString& str) const
{
    str = wxEmptyString;
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        str << arr[i];
        if (i != (arr.GetCount()-1))
            str << wxT("|");
    }
    return true;
}
