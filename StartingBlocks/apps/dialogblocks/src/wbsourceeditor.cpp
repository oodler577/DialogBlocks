/////////////////////////////////////////////////////////////////////////////
// Name:        wbsourceeditor.cpp
// Purpose:     Source code document/view classes
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-15
// RCS-ID:      $Id: wbsourceeditor.cpp,v 1.23 2008/01/21 04:58:02 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/txtstrm.h>
#include <wx/file.h>
#include <wx/variant.h>
#include <wx/notebook.h>
#include <wx/clipbrd.h>
#include <wx/filename.h>
#include <wx/fs_mem.h>
#include <wx/wizard.h>
#include <wx/xrc/xmlres.h>

#include "guide/pmprojman.h"
#include "guide/pmframe.h"
#include "guide/pmtreectrl.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmimage.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"

#include "wbmodule.h"
#include "wbnewdialog.h"
#include "wbutils.h"

#include "symbols.h"
#include "dialogblocks.h"
#include "wbsourceeditor.h"
#include "wbcodeeditorpropdlg.h"

/*
 * wbSourceEditorDocument
 */

IMPLEMENT_DYNAMIC_CLASS(wbSourceEditorDocument, pmDocument)

wbSourceEditorDocument::wbSourceEditorDocument(const wxString& name):
	pmDocument(name)
{
    m_currentFilePos = 0;
    m_currentCursorPos = 0;

    SetTypeName(_T("source-editor-document"));
    SetIconName(_T("source-editor"));
    
    SetOwnsFile(false);
    SetUseFileNameAsTitle(true);
    SetTitleMode(pmTITLE_MODE_READONLY);
}

/// Clone the document.
pmDocument* wbSourceEditorDocument::Clone()
{
    wbSourceEditorDocument* newDoc = new wbSourceEditorDocument(GetName());
    newDoc->CopyObject(*this);

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
    }
    return newDoc;
}
    
/// Helper for Clone
void wbSourceEditorDocument::CopyObject(const wbSourceEditorDocument& doc)
{
    m_language = doc.m_language;
    pmDocument::CopyObject(doc);
}

bool wbSourceEditorDocument::Link(pmDocument* parent, pmDocument* insertAt)
{
    if (!pmDocument::Link(parent, insertAt))
        return FALSE;
    return TRUE;
}

bool wbSourceEditorDocument::Unlink()
{
    return pmDocument::Unlink();
}

bool wbSourceEditorDocument::Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags)
{
    if (!pmDocument::Attach(parent, insertAt, project, flags))
        return FALSE;
    return TRUE;
}

/// Returns TRUE if this document can be pasted
/// as a child of parent, and in front of insertAt (or appended to the
/// end of parent's children if insertAt is NULL).
bool wbSourceEditorDocument::CanPaste(pmDocument* parent, pmDocument* insertAt)
{
    if (!pmDocument::CanPaste(parent, insertAt))
        return FALSE;
    return TRUE;
}

/// Returns TRUE if this document can be cut.
bool wbSourceEditorDocument::CanCut()
{
    if (!pmDocument::CanCut())
        return FALSE;
    return TRUE;
}

wbSourceEditorDocument::~wbSourceEditorDocument()
{
}

// Init the document
bool wbSourceEditorDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    wxString filename = wxEmptyString;
    wxString path = GetProject()->GetProjectFolder();
    wxString wildcard = _T("C/C++ files (*.cpp;*.c;*.cc;*.cxx;*.c++)|*.cpp;*.c;*.cc;*.cxx;*.c++|Header files (*.h;*.hpp;*.hxx;*.h++)|*.h;*.hpp;*.hxx;*.h++|All files (*)|*") ;
    
    wxFileDialog dialog(wxTheApp->GetTopWindow(),
        _("Choose a new or existing filename"),
        path, filename ,
        wildcard, wxFD_SAVE);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString fullPath = dialog.GetPath();
        wxFileName f(fullPath);
        
        if (f.MakeRelativeTo(GetProject()->GetProjectFolder()))
            fullPath = f.GetFullPath();

        if (!CreateFromFile(fullPath))
            return false;
    }
    else
        return false;    
    
    return true;
}

/// Create silently from given filename
bool wbSourceEditorDocument::CreateFromFile(const wxString& filename)
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    m_created = wxDateTime::Now(); // Set to current date

    SetFilename(filename);
    
    GetProject()->SetModified(TRUE);

    // No: we don't want to delete the file if we remove it from
    // the project (or delete the document)

    //GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());
    
    SetModified(FALSE);

    if (!wxFileExists(GetFullPath()))
    {
        // Create empty file
        wbWriteText(GetFullPath(), wxEmptyString);
#if 0
        // Doesn't set permissions correctly
        wxFile file;
        file.Create(GetFullPath(), false, wxFile::write);
#endif
    }

    if (wxFileExists(GetFullPath()))
    {
        Load();
    }
    SetLoaded(TRUE);
    return TRUE;
}

/// Prompt if it's necessary to reload
bool wbSourceEditorDocument::PromptForReload()
{
    wxString filename = GetFullPath();

    if (!filename.IsEmpty() && wxFileExists(filename))
    {
        wxLogNull logNull;
        wxDateTime lastMod = wxFileName(filename).GetModificationTime();
        if (m_lastModified.IsValid() && lastMod.IsValid())
        {
            if (lastMod > m_lastModified)
            {
                m_lastModified = lastMod;
                
                // Only prompt the user if there were changes that would
                // be overwritten.
                if (IsModified())
                {
                    bool promptForReload = true;
                    pmGetProjectManager().GetConfig()->Read(_T("General/PromptForReload"), & promptForReload);
                    if (!promptForReload)
                        return true;

                    wxString f(wxFileNameFromPath(filename));
                    wxString msg;
                    msg.Printf(_T("%s has been modified externally. Reload from external file? This will overwrite your edits."), (const wxChar*) f);
                    //                    if (wxYES == wxMessageBox(msg, _("Updated file"), wxICON_QUESTION|wxYES_NO, pmGetProjectManager().GetCurrentFrame()))
                    // For some reason, using pmGetProjectManager().GetCurrentFrame() causes a hang
                    // on Mac OS X
                    if (wxYES == wxMessageBox(msg, _("Updated file"), wxICON_QUESTION|wxYES_NO, wxTheApp->GetTopWindow()))
                        return TRUE;
                }
                else
                    return TRUE;
            }
        }
        else if (lastMod.IsValid())
        {
            m_lastModified = lastMod;
        }
    }
    return FALSE;
}

/// Check if the file has been updated externally.
/// Returns false if no reload was necessary.
bool wbSourceEditorDocument::CheckFileUpdated(const wxString& filename, bool suppressPromptForThisFile)
{
    if (GetView() && PromptForReload())
    {
        wbSourceEditorView* view = (wbSourceEditorView*) GetView();

        SetLoaded(false);
        SetModified(false);

        // Retrieve the line at the top of the display.
        int firstLine = view->GetCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
        int cursorPos = view->GetCodeWindow()->GetCodeCtrl()->GetCurrentPos();

        wxString filename(GetFullPath());
        view->GetCodeWindow()->DoLoad(filename);

        view->GetCodeWindow()->GetCodeCtrl()->ScrollToLine(firstLine);
        view->GetCodeWindow()->GetCodeCtrl()->GotoPos(cursorPos);

        wxLogNull logNull;
        wxDateTime lastMod = wxFileName(filename).GetModificationTime();
        if (lastMod.IsValid())
            m_lastModified = lastMod;

        SetLoaded(false); /* That is, not loaded into memory. */
        SetModified(false);
/*
        Load();
        if (GetView())
            GetView()->TransferDataToView(this);
*/
        return true;
    }
    return false;
}

// Remove the file from disk
bool wbSourceEditorDocument::RemoveFile()
{
    // Don't want to do this in general, since we may still
    // want to keep the file on disk.

    // GetProject()->AppendToDeleteList(GetFullPath());
    return TRUE;
}

// Delete a document
bool wbSourceEditorDocument::DeleteDocument(int flags)
{
    // All configurations will be out of date now
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);

    return pmDocument::DeleteDocument(flags);
}

// Save document to file, if necessary.
bool wbSourceEditorDocument::Save()
{
    wbSourceEditorView* view = (wbSourceEditorView*) GetView();
    if (view)
    {
        if (view->GetCodeWindow()->GetCodeCtrl()->IsModified())
        {
            wxString filename(GetFullPath());
            if (!filename.IsEmpty())
            {
                if (view->GetCodeWindow()->DoSave(filename))
                {
                    wxLogNull logNull;
                    wxDateTime lastMod = wxFileName(filename).GetModificationTime();
                    if (lastMod.IsValid())
                        m_lastModified = lastMod;

                    return true;
                }
            }
        }
        SetLoaded(false);
    }
    return true;
        
#if 0
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return TRUE;

    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Save"));

    wxString filename(GetFullPath());

    if (pmIsReadOnly(filename))
        pmNotifyReadOnly(GetProject(), filename);

    if (pmIsReadOnly(filename))
    {
        SetModified(false);
        return false;
    }

    // Write to a temporary file before renaming

    // This is the temporary copy of the backup
    wxString tempFilename(filename);
    tempFilename += wxT(".tmp");
    if (wxFileExists(tempFilename))
        wxRemoveFile(tempFilename);

    bool success = FALSE;

    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(GetProject());

        wxString str(m_text);
        success = wbWriteText(tempFilename, str, GetProject(), clientData->m_sourceEncoding);
#if 0

        wxFile file(tempFilename, wxFile::write);
        if (!file.IsOpened())
            return FALSE;

        wxString str(m_text);
#if defined(__WXMSW__)
        // Remove extra DOS carriage return character
        str.Replace(wxT("\r"), wxT(""));
#endif
        if (clientData->m_sourceEncoding.IsEmpty() || clientData->m_sourceEncoding == wxT("<System>"))
            file.Write(str);
        else
        {
            wxCSConv conv(clientData->m_sourceEncoding);
            file.Write(str, conv);
        }
#endif

        success = TRUE;
    }

    if (success)
    {
        wxRemoveFile(m_filename);
        
        // Finally, copy the temporary file to the proper filename
        if (!wxRenameFile(tempFilename, filename))
        {
            wxCopyFile(tempFilename, filename);
            wxRemoveFile(tempFilename);
        }        
    }
    else
        return FALSE;

    m_text = wxEmptyString;
    SetModified(FALSE);
    SetLoaded(FALSE);

    if (GetView())
    {
        wbSourceEditorView* v = (wbSourceEditorView*) GetView();
        if (v->GetCodeWindow())
        {
            if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
                v->GetCodeWindow()->GetCodeCtrl()->DiscardEdits();
        }
    }

    wxLogNull logNull;
    wxDateTime lastMod = wxFileName(filename).GetModificationTime();
    if (lastMod.IsValid())
        m_lastModified = lastMod;

    return TRUE;
#endif
}

// Load document from file, if necessary.
bool wbSourceEditorDocument::Load()
{
    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Load"));

    wxString filename(GetFullPath());

    if (!wxFileExists(filename))
    {
        m_text = wxEmptyString;
        return TRUE;
    }

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(GetProject());

    wxFile file(filename, wxFile::read);
    if (!file.IsOpened())
        return FALSE;

    int len = file.Length();
    char* buf = new char[len + 1];
    file.Read(buf, len);
    buf[len] = 0;

    wbDoEncodingConversion(buf, len, clientData->m_sourceEncoding, m_text, filename);

    delete[] buf;
    
    SetModified(FALSE);
    SetLoaded(TRUE);

    wxLogNull logNull;
    wxDateTime lastMod = wxFileName(filename).GetModificationTime();
    if (lastMod.IsValid())
        m_lastModified = lastMod;

    return TRUE;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool wbSourceEditorDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(m_language, _T("language")));
    return TRUE;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool wbSourceEditorDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (attribute.GetName() == wxT("language"))
    {
        m_language = attribute.GetString();
    }
    return pmDocument::RecogniseAttribute(attribute);
}


// Creates a suitable view object for this document.
pmView* wbSourceEditorDocument::CreateViewObject() const
{
    return new wbSourceEditorView;
}

long wbSourceEditorDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pmSEARCH_CASE_INSENS)
        target.MakeLower();

    if (!IsLoaded())
        Load();

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pmSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    int ret = toSearch.Find(target); // -1 or index in string
    if (!GetView())
    {
        m_text = wxEmptyString;
        SetLoaded(FALSE);
    }

    return (long) ret;
}

wxString wbSourceEditorDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    return content;
}

bool wbSourceEditorDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    pmOutputTextAsHTML(stream, m_text);

    if (!GetView())
    {
        SetLoaded(FALSE);
        m_text = wxEmptyString;
    }

    return TRUE;
}

/// Returns TRUE if the cut operation succeeded.
bool wbSourceEditorDocument::Cut()
{
    // All configurations will be out of date now
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);

    // Can't put it on its own command processor stack,
    // so delete.
    return pmDocument::Cut();
}

/// Returns TRUE if the cut operation succeeded.
bool wbSourceEditorDocument::Delete()
{
    // All configurations will be out of date now
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);

    // Can't put it on its own command processor stack,
    // so delete.
    return pmDocument::Delete();
}

/// Returns TRUE if the copy operation succeeded.
bool wbSourceEditorDocument::Copy()
{
    return pmDocument::Copy();
}

/// Returns TRUE if the paste operation succeeded.
bool wbSourceEditorDocument::Paste(pmDocument* parent, pmDocument* insertAt)
{
    if (parent->GetProject())
        parent->GetProject()->SetModified(TRUE);

    // All configurations will be out of date now
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    dialogModule->SetMakefileDirty(parent->GetProject(), NULL, true, true);

    return pmDocument::Paste(parent, insertAt);
}

/*
 * wbSourceEditorView represents a source file editor
 */

IMPLEMENT_DYNAMIC_CLASS(wbSourceEditorView, pmView)

BEGIN_EVENT_TABLE(wbSourceEditorView, pmView)
    EVT_MENU(wxID_UNDO, wbSourceEditorView::OnUndo)
    EVT_MENU(wxID_REDO, wbSourceEditorView::OnRedo)
    EVT_UPDATE_UI(wxID_UNDO, wbSourceEditorView::OnUpdateUndo)
    EVT_UPDATE_UI(wxID_REDO, wbSourceEditorView::OnUpdateRedo)

    EVT_STC_MODIFIED(-1, wbSourceEditorView::OnCodeUpdated)

/*
    EVT_MENU(wxID_CUT, wbSourceEditorView::OnCut)
    EVT_MENU(wxID_COPY, wbSourceEditorView::OnCopy)
    EVT_MENU(wxID_PASTE, wbSourceEditorView::OnPaste)

    EVT_UPDATE_UI(wxID_CUT, wbSourceEditorView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, wbSourceEditorView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, wbSourceEditorView::OnUpdatePaste)
*/
END_EVENT_TABLE()

wbSourceEditorView::wbSourceEditorView():
  pmView(_T("Dialog"))
{
    m_codeWindow = NULL;
    m_noModify = false;
}

wbSourceEditorView::~wbSourceEditorView()
{
}

// Activate the view.
bool wbSourceEditorView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->Show(TRUE);

    if (!wbHasSmallScreen())
        containerWindow->ShowHeader(GetDocument()->GetName());

    bool show = FALSE;
    pmGetProjectManager().GetConfigValue(_T("ShowDocToolBar"), show);
    if (m_toolBar)
        m_toolBar->Show(show);

    wbSourceEditorDocument* doc = (wbSourceEditorDocument*) GetDocument();
    if (GetCodeWindow())
        GetCodeWindow()->SetDocument(doc);

    wxString filename(doc->GetFullPath());

    doc->SetLoaded(false); /* That is, not loaded into memory. */
    if (wxFileExists(filename))
    {
        LoadFileIntoView(doc);
    }

    if (GetCodeWindow())
        GetCodeWindow()->GetCodeCtrl()->ScrollToColumn(0);
#if 0
    bool justLoaded = FALSE;
    if (!doc->IsLoaded())
    {
        justLoaded = TRUE;
        doc->Load();
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(FALSE);
#endif

    return TRUE ;
}

// Deactivate the view
bool wbSourceEditorView::Deactivate(bool hideWindows)
{
    wbSourceEditorDocument* doc = wxDynamicCast(GetDocument(), wbSourceEditorDocument);

    // TransferDataToDocument(doc);

    if (GetCodeWindow())
    {
        doc->m_currentFilePos = GetCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
        doc->m_currentCursorPos = m_codeWindow->GetCodeCtrl()->GetCurrentPos();

        if (doc->IsModified())
        {
            doc->Save();
        }

        // TODO: maybe reinstate this (prompt to save)
        // Or make it an option to prompt to save.

//        GetCodeWindow()->SaveIfModified(TRUE, FALSE);
//        GetCodeWindow()->Show(false);

    }

    // TODO: possibly prompt before saving/switching away

    if (doc->IsModified() /* && doc->IsLoaded() */ )
    {
        // Only save if we don't want to reload from an external file
        if (!doc->PromptForReload())
            doc->Save();
    }
    doc->SetModified(false);
    doc->SetLoaded(false);

    if (GetCodeWindow())
        GetCodeWindow()->SetDocument(NULL);

    if (hideWindows)
    {
        GetWindow()->Show(FALSE);
    }

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool wbSourceEditorView::TransferDataToDocument(pmDocument* doc)
{
    if (GetCodeWindow())
    {        
        wbCodeEditorCtrl* textCtrl = (wbCodeEditorCtrl*) GetCodeWindow()->GetCodeCtrl();
        
        wxASSERT_MSG( (textCtrl != (wbCodeEditorCtrl*) NULL), _T("Content window not found in Deactivate"));
        
        wbSourceEditorDocument* textDoc = (wbSourceEditorDocument*) doc;
        textDoc->SetText(textCtrl->GetValue());
        textDoc->SetLoaded(TRUE);
    }
    
    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool wbSourceEditorView::TransferDataToView(pmDocument* doc)
{
    if (GetCodeWindow())
    {        
        wbSourceEditorDocument* sourceDoc = (wbSourceEditorDocument*) doc;

        wbCodeEditorCtrl* textCtrl = (wbCodeEditorCtrl*) GetCodeWindow()->GetCodeCtrl();
        
        wxASSERT_MSG( (textCtrl != (wbCodeEditorCtrl*) NULL), _T("Content window not found in TransferDataToView"));
        
        GetCodeWindow()->SetFilename(sourceDoc->GetFullPath());

        wxString lang = wxGetApp().GetEditorSettings().FindLanguageNameForFilename(sourceDoc->GetFullPath());
        GetCodeWindow()->GetCodeCtrl()->SetLanguage(lang, true);

        textCtrl->SetValue(sourceDoc->GetText());
        GetCodeWindow()->GetCodeCtrl()->ScrollToLine(sourceDoc->m_currentFilePos);
        GetCodeWindow()->GetCodeCtrl()->GotoPos(sourceDoc->m_currentCursorPos);

        GetCodeWindow()->Show(TRUE);
    }
    
    return TRUE;
}

// Load file into view (not m_text data)
bool wbSourceEditorView::LoadFileIntoView(pmDocument* doc)
{
    if (GetCodeWindow())
    {        
        wbSourceEditorDocument* sourceDoc = (wbSourceEditorDocument*) doc;
#ifdef __WXDEBUG__
        wbCodeEditorCtrl* textCtrl = (wbCodeEditorCtrl*) GetCodeWindow()->GetCodeCtrl();
#endif
        
        wxASSERT_MSG( (textCtrl != (wbCodeEditorCtrl*) NULL), _T("Content window not found in TransferDataToView"));
        
        wxString filename(sourceDoc->GetFullPath());
        GetCodeWindow()->SetFilename(filename);

        wxString lang = wxGetApp().GetEditorSettings().FindLanguageNameForFilename(sourceDoc->GetFullPath());
        GetCodeWindow()->GetCodeCtrl()->SetLanguage(lang, true);

        GetCodeWindow()->DoLoad(filename);

        wxLogNull logNull;
        wxDateTime lastMod = wxFileName(filename).GetModificationTime();
        if (lastMod.IsValid())
            sourceDoc->m_lastModified = lastMod;

        GetCodeWindow()->GetCodeCtrl()->ScrollToLine(sourceDoc->m_currentFilePos);
        GetCodeWindow()->GetCodeCtrl()->GotoPos(sourceDoc->m_currentCursorPos);

        GetCodeWindow()->Show(TRUE);
    }
    
    return TRUE;
}


// Create the necessary windows for this view
bool wbSourceEditorView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for wbSourceEditorView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for wbSourceEditorView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxPoint(-100, -100),
        // Try to ensure window sizes don't get too small
        // because I suspect Xlib crashes due to this
#ifdef __WXGTK__
        wxSize(400, 100),
#else
        wxSize(100, 100),
#endif
        wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    if (wbHasSmallScreen())
        viewContainer->HideHeader();

    m_codeWindow = new wbSourceEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        wxT("C++"),
#else
        wbLANG_CPP,
#endif
        m_window, -1, wxDefaultPosition,
        wxSize(200, 100), wxNO_BORDER);
    viewContainer->SetContainerClientWindow(m_codeWindow);

    return TRUE;
}

// Destroy the windows for this view
bool wbSourceEditorView::DestroyWindows(pmContainerWindow* container)
{
    if (m_toolBar)
        m_toolBar->Destroy();
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_toolBar = NULL;
    return TRUE;
}

/// Show the properties for this view/document.
bool wbSourceEditorView::ShowProperties(wxWindow* window)
{
    wbSourceEditorDocument* textDoc = (wbSourceEditorDocument*) GetDocument();
    if (textDoc)
    {
        wbCodeEditorData data;
        data.m_filename = textDoc->GetFullPath();
        data.m_language = m_codeWindow->GetCodeCtrl()->GetLanguage();
        data.m_lineCount = m_codeWindow->GetCodeCtrl()->GetNumberOfLines();
        int pos = m_codeWindow->GetCodeCtrl()->GetCurrentPos();
        int linePos = m_codeWindow->GetCodeCtrl()->LineFromPosition(pos) + 1;
        data.m_currentLine = linePos;

        wbCodeEditorPropertiesDialog dialog(data, window, ID_CODE_EDITOR_PROPERTIES_DIALOG, _("Document properties"));
        if (dialog.ShowModal() == wxID_OK)
        {
            wbCodeEditorData newData = dialog.GetData();

            if (newData.m_language != data.m_language)
            {
                textDoc->SetLanguage(newData.m_language);
                m_codeWindow->GetCodeCtrl()->SetLanguage(newData.m_language, true);
                textDoc->SetModified(true);
                textDoc->GetProject()->SetModified(true);
            }
            return true;
        }
        else
            return false;
    }
    else
        return false;
}

// Set the focus to the main content window
bool wbSourceEditorView::SetFocus()
{
    if (m_codeWindow && m_codeWindow->GetCodeCtrl())
        m_codeWindow->GetCodeCtrl()->SetFocus();
    return TRUE;
}

// Initialize the content-specific toolbar
void wbSourceEditorView::InitToolBar(wxBestToolBar* toolBar)
{
}

// Import, prompting for a file to import.
bool wbSourceEditorView::Import(wxWindow* parent)
{
    return FALSE;
}

/// Intercept text modification
void wbSourceEditorView::OnCodeUpdated(wxStyledTextEvent& event)
{
    // Can't use this since it gets called at
    // all sorts of strange times e.g. during painting
/*
    if (!GetNoModify())
    {
        wxMessageBox(wxT("Modified"));
    }
*/
}

void wbSourceEditorView::OnUndo(wxCommandEvent& event)
{
    if (GetCodeWindow())
        GetCodeWindow()->GetCodeCtrl()->Undo();
}

void wbSourceEditorView::OnRedo(wxCommandEvent& event)
{
    if (GetCodeWindow())
        GetCodeWindow()->GetCodeCtrl()->Redo();
}

void wbSourceEditorView::OnUpdateUndo(wxUpdateUIEvent& event)
{
    if (GetCodeWindow())
        event.Enable(GetCodeWindow()->GetCodeCtrl()->CanUndo());
}

void wbSourceEditorView::OnUpdateRedo(wxUpdateUIEvent& event)
{
    if (GetCodeWindow())
        event.Enable(GetCodeWindow()->GetCodeCtrl()->CanRedo());
}

/*
 * wbSourceEditorTemplate class
 *
 */

IMPLEMENT_CLASS(wbSourceEditorTemplate, pmDocumentTemplate)

wbSourceEditorTemplate::wbSourceEditorTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, TRUE)
{
}

bool wbSourceEditorTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
#if 0
    if (wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            canPaste = TRUE;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

pmDocument* wbSourceEditorTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    return doc;
}

/*!
 * wbSourceEditorCodeWindow represents a page showing code
 * (.h, .cpp, XRC, ...) and a panel with a Copy to Clipboard
 * button.
 */

IMPLEMENT_CLASS(wbSourceEditorCodeWindow, wxPanel)

BEGIN_EVENT_TABLE(wbSourceEditorCodeWindow, wxPanel)
    EVT_BUTTON(wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD, wbSourceEditorCodeWindow::OnCopyToClipboard)
    EVT_BUTTON(wbID_SOURCE_EDITOR_RELOAD, wbSourceEditorCodeWindow::OnReload)
    EVT_BUTTON(wbID_SOURCE_EDITOR_SAVE, wbSourceEditorCodeWindow::OnSaveText)
    EVT_UPDATE_UI(wbID_SOURCE_EDITOR_SAVE, wbSourceEditorCodeWindow::OnUpdateSaveText)
END_EVENT_TABLE()

wbSourceEditorCodeWindow::wbSourceEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
                                                   const wxString& lang,
#else
                                                   int lang,
#endif
                                                   wxWindow* parent, wxWindowID id,
                                                   const wxPoint& pos, const wxSize& size, long style):
    wxPanel(parent, id, pos, size, style)
{
    m_codeCtrl = NULL;
    m_filenameCtrl = NULL;
    m_doc = NULL;
    CreateWindows(lang);
}

wbSourceEditorCodeWindow::~wbSourceEditorCodeWindow()
{
}

/// Initialise the windows.
void wbSourceEditorCodeWindow::CreateWindows(
#if wbUSE_EDITOR_SETTINGS
                                             const wxString& lang
#else
                                             int lang
#endif
                                             )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item2 = new wxBoxSizer( wxHORIZONTAL );
    item0->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    wxButton *item1 = new wxButton( this, wbID_SOURCE_EDITOR_SAVE, _("&Save"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    item1->SetHelpText(_("Saves any changes you made in this editor."));

    wxButton *item3 = new wxButton( this, wbID_SOURCE_EDITOR_RELOAD, _("&Reload"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item3->SetHelpText(_("Reloads the file."));

    wxButton *item4 = new wxButton( this, wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item4->SetHelpText(_("Copies the selection or whole file to the clipboard."));

    m_filenameCtrl = new wxTextCtrl(this, -1, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER|wxTE_READONLY);
    item2->Add( m_filenameCtrl, 1, /* wxGROW| */ wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    m_filenameCtrl->SetHelpText(_("Shows the filename where the code is being saved."));

    // The code editor
    m_codeCtrl = new wbSourceEditorCtrl(lang, this, -1, wxEmptyString, wxDefaultPosition, wxSize(100, 100), wxTE_RICH|wxTE_MULTILINE|wxSUNKEN_BORDER);
    item0->Add( m_codeCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    SetAutoLayout( TRUE );
    SetSizer( item0 );
}

/// Copies the text to the clipboard.
void wbSourceEditorCodeWindow::OnCopyToClipboard(wxCommandEvent& event)
{
    // Try to copy the selection first
    long int selFrom, selTo;
    m_codeCtrl->GetSelection(& selFrom, & selTo);
    if (selFrom != selTo)
    {
        m_codeCtrl->Copy();
        return;
    }

    // Copy the whole amount
    if (!wxTheClipboard->Open())
    {
        wxMessageBox(_("Sorry, could not open the clipboard."), _("Clipboard problem"), wxICON_EXCLAMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
        return;
    }
    
    wxString value(m_codeCtrl->GetValue());
#ifdef __WXMSW__
    value.Replace(_T("\n"), _T("\r\n"));
#endif
    wxTextDataObject *data = new wxTextDataObject( value );
    
    if (!wxTheClipboard->SetData( data ))
    {
        wxTheClipboard->Close();
        wxMessageBox(_("Sorry, could not copy to the clipboard."), _("Clipboard problem"), wxICON_EXCLAMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
    }
    else
    {
        wxTheClipboard->Close();
    }
}

/// Sets the code in the text control.
void wbSourceEditorCodeWindow::SetText(const wxString& text)
{
    if (m_codeCtrl)
    {
        // Retrieve the line at the top of the display.
        int firstLine = m_codeCtrl->GetFirstVisibleLine();
//        int currentPos = m_codeCtrl->GetCurrentPos();

        m_codeCtrl->SetValue(text);
        // Restore the view
        m_codeCtrl->ScrollToLine(firstLine);

        // Loses focus anyway
#if 0
        m_codeCtrl->SetCurrentPos(currentPos);
        m_codeCtrl->SetSelectionStart(currentPos);
        m_codeCtrl->SetSelectionEnd(currentPos);
#endif
    }
}

/// Sets the filename.
void wbSourceEditorCodeWindow::SetFilename(const wxString& filename)
{
    if (m_filenameCtrl)
        m_filenameCtrl->SetValue(filename);
}

/// Saves the file.
void wbSourceEditorCodeWindow::OnSaveText(wxCommandEvent& event)
{
    if (m_codeCtrl->IsModified())
    {
        wxString filename(m_filenameCtrl->GetValue());
        if (!filename.IsEmpty())
        {
            DoSave(filename);
        }
    }
}

void wbSourceEditorCodeWindow::OnUpdateSaveText(wxUpdateUIEvent& event)
{
    event.Enable(m_codeCtrl && m_codeCtrl->IsModified());
}

/// Do the saving, taking source encoding into account
bool wbSourceEditorCodeWindow::DoSave(const wxString& filename)
{
    if (!m_codeCtrl->IsModified())
        return true;

    wxString fname = filename;
    if (fname.IsEmpty())
    {
        fname = m_filenameCtrl->GetValue();
    }
    if (!fname.IsEmpty())
    {
        wxString projectFilename, encoding;
        if (GetDocument() != NULL)
        {
            pmProject* project = GetDocument()->GetProject();
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
            projectFilename = project->GetFilename();
            encoding = clientData->GetSourceEncoding();

            GetDocument()->SetModified(false);
        }

        m_codeCtrl->SaveFile(fname, projectFilename, encoding);

        if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
            m_codeCtrl->DiscardEdits();

        wbDialogModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

        // Problem with this is that an element reloading its files
        // could write them again, causing a recursive prompt as this
        // file gets checked again.
        if (module)
            module->CheckFilesUpdated(GetDocument());        
        
        return true;
    }
    return false;
}

/// Do the loading, taking source encoding into account
bool wbSourceEditorCodeWindow::DoLoad(const wxString& filename)
{
    wxString fname = filename;
    if (fname.IsEmpty())
    {
        fname = m_filenameCtrl->GetValue();
    }
    if (!fname.IsEmpty())
    {
        wxString projectFilename, encoding;
        if (GetDocument() != NULL)
        {
            pmProject* project = GetDocument()->GetProject();
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
            projectFilename = project->GetFilename();
            encoding = clientData->GetSourceEncoding();

            GetDocument()->SetModified(false);
        }

        return m_codeCtrl->LoadFile(fname, encoding);
    }
    return false;
}


/// Reloads the file.
void wbSourceEditorCodeWindow::OnReload(wxCommandEvent& event)
{
    // Retrieve the line at the top of the display.
    int firstLine = m_codeCtrl->GetFirstVisibleLine();
    int cursorPos = m_codeCtrl->GetCurrentPos();
    
    wxString filename(m_filenameCtrl->GetValue());
    if (!filename.IsEmpty())
    {
        if (m_codeCtrl->IsModified())
        {
            if (wxNO == wxMessageBox(_("Discard edits?"), _("Reload source"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
            {
                return;
            }
            m_codeCtrl->DiscardEdits();
        }
        DoLoad(filename);

        // wbSourceEditorDocument* doc = (wbSourceEditorDocument*) GetDocument();

        // Restore the view
        m_codeCtrl->ScrollToLine(firstLine);
        m_codeCtrl->GotoPos(cursorPos);
        m_codeCtrl->SetFocus();
    }
}

/// Save file if changed. Abort operation if returns FALSE.
bool wbSourceEditorCodeWindow::SaveIfModified(bool prompt, bool allowCancel)
{
    wxString filename(m_filenameCtrl->GetValue());
    if (m_codeCtrl->IsModified() && !filename.IsEmpty())
    {
        bool saveIt = TRUE;

        if (prompt)
        {
            wxString msg;
            msg.Printf(_("Save edits to %s?"), (const wxChar*) filename);
            int style = wxYES_NO|wxICON_QUESTION;
            if (allowCancel)
                style |= wxCANCEL;
            int ans = wxMessageBox(msg, _("Save File"), style, pmGetProjectManager().GetCurrentFrame());
            if (ans == wxYES)
                saveIt = TRUE;
            else if (ans == wxNO)
                saveIt = FALSE;
            else if (ans == wxCANCEL)
                return FALSE;
        }
        
        if (saveIt)
        {
            DoSave(filename);
            return TRUE;
        }
    }
    return FALSE;
}

/*
 * wbSourceEditorCtrl
 */

IMPLEMENT_CLASS(wbSourceEditorCtrl, wbCodeEditorCtrl)

BEGIN_EVENT_TABLE(wbSourceEditorCtrl, wbCodeEditorCtrl)
    EVT_CHAR(wbSourceEditorCtrl::OnChar)
    EVT_KEY_DOWN(wbSourceEditorCtrl::OnKeyDown)
    EVT_MENU(wxID_CUT, wbSourceEditorCtrl::OnCut)
    EVT_MENU(wxID_PASTE, wbSourceEditorCtrl::OnPaste)
    EVT_MENU(wxID_COPY, wbSourceEditorCtrl::OnCopy)
    EVT_MENU(wxID_UNDO, wbSourceEditorCtrl::OnUndo)
    EVT_MENU(wxID_REDO, wbSourceEditorCtrl::OnRedo)
    EVT_IDLE(wbSourceEditorCtrl::OnIdle)
END_EVENT_TABLE()

wbSourceEditorCtrl::wbSourceEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
                                       const wxString& defaultLang,
#else
                                       int defaultLang,
#endif
                                       wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wbCodeEditorCtrl(defaultLang, parent, id, value, pos, size, style)
{
}

void wbSourceEditorCtrl::OnChar(wxKeyEvent& event)
{
    SetDocModified();

    event.Skip();
}

void wbSourceEditorCtrl::OnKeyDown(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_DELETE || event.GetKeyCode() == WXK_BACK)
    {
        SetDocModified();
    }

    event.Skip();
}

void wbSourceEditorCtrl::OnPaste(wxCommandEvent& event)
{
    if (CanPaste())
    {
        Paste();
        SetDocModified();
    }
}

void wbSourceEditorCtrl::OnCut(wxCommandEvent& event)
{
    if (CanCut())
    {
        Cut();
        SetDocModified();
    }
}

void wbSourceEditorCtrl::OnCopy(wxCommandEvent& WXUNUSED(event))
{
    Copy();
}

void wbSourceEditorCtrl::OnUndo(wxCommandEvent& WXUNUSED(event))
{
    SetDocModified();
    Undo();
}

void wbSourceEditorCtrl::OnRedo(wxCommandEvent& WXUNUSED(event))
{
    SetDocModified();
    Redo();
}

void wbSourceEditorCtrl::SetDocModified()
{
    wbSourceEditorCodeWindow* codeWindow = wxDynamicCast(GetParent(), wbSourceEditorCodeWindow);
    if (codeWindow && codeWindow->GetDocument() && codeWindow->GetDocument()->GetView())
    {
        wbSourceEditorView* dialogView = (wbSourceEditorView*) codeWindow->GetDocument()->GetView();
        if (!dialogView->GetNoModify())
        {
//            wxMessageBox(wxT("Modified"));
            codeWindow->GetDocument()->SetModified(TRUE);
        }
    }
}

void wbSourceEditorCtrl::OnIdle(wxIdleEvent& event)
{
    wbSourceEditorCodeWindow* codeWindow = wxDynamicCast(GetParent(), wbSourceEditorCodeWindow);
    if (codeWindow && codeWindow->GetDocument() && !codeWindow->GetDocument()->IsModified() && codeWindow->GetDocument()->GetView())
    {
        wbSourceEditorView* dialogView = (wbSourceEditorView*) codeWindow->GetDocument()->GetView();
        if (!dialogView->GetNoModify() && dialogView->GetCodeWindow()->GetCodeCtrl()->IsModified())
            codeWindow->GetDocument()->SetModified(true);
    }
    event.Skip();
}
