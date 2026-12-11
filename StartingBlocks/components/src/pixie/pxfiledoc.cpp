/////////////////////////////////////////////////////////////////////////////
// Name:        pxfiledoc.cpp
// Purpose:     Manages a file within the project file.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-08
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
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/dnd.h"
#include "wx/statline.h"
#include "wx/filename.h"

#include "fileutils/fileutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxfiledoc.h"

#include "variantutils/variantutils.h"

IMPLEMENT_CLASS(pxFileDocumentData, pxDocumentData)

/*
 * Drop target so we can drop files on the shortcut.
 */

class pxFileDocumentTarget: public wxFileDropTarget
{
public:
    pxFileDocumentTarget(pxFileDocumentView* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pxFileDocumentView* m_pOwner;
};

/*
 * pxFileDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxFileDocument, pxDocument)

pxFileDocument::pxFileDocument(const wxString& name, const wxString& descr):
	pxDocument(name)
{
    GetProperties()->m_description = descr;
    GetProperties()->m_dataSize = 0;

    m_usingMemoryStorage = false;

    SetIconName(wxT("fileobject"));
    SetTypeName(wxT("fileobject-document"));
}

pxFileDocument::~pxFileDocument()
{
    if (GetUsingMemoryStorage())
    {
        wxString tempFilename = GetObjectId();
        if (wxFileExists(tempFilename))
            wxRemoveFile(tempFilename);
    }
}

// Clone the document
pxDocument* pxFileDocument::Clone(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxFileDocument* doc = new pxFileDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->GetProperties()->m_description = GetProperties()->m_description;
    doc->GetProperties()->m_dataFilename = GetProperties()->m_dataFilename;
    if (GetUsingMemoryStorage())
    {
        wxString tempFilename = wxFileName::CreateTempFileName(wxT("mediadata"));
        wxCopyFile(GetObjectId(), tempFilename);
        doc->SetUsingMemoryStorage(true);
        doc->SetObjectId(tempFilename);
    }
    else
        doc->GetProperties()->m_objectId = doc->GenerateFileId();

    doc->GetProperties()->m_mimeType = GetProperties()->m_mimeType;
    doc->GetProperties()->m_dataSize = GetProperties()->m_dataSize;

    bool needsProject = (GetProject() == NULL);
    if (needsProject)
        SetProject(project);

    // Copy the file data to the new document
    if (!GetUsingMemoryStorage())
        CopyData(*doc);

    if (needsProject)
        SetProject(NULL);

    return doc;
}

// Clone the document to memory (optional). Must be implemented if the data is usually project-dependent.
pxDocument* pxFileDocument::CloneToMemory(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxFileDocument* doc = new pxFileDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);

    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->GetProperties()->m_description = GetProperties()->m_description;
    doc->GetProperties()->m_dataFilename = GetProperties()->m_dataFilename;
    //doc->m_objectId = doc->GenerateFileId();
    doc->GetProperties()->m_mimeType = GetProperties()->m_mimeType;
    doc->GetProperties()->m_dataSize = GetProperties()->m_dataSize;

    bool needsProject = (GetProject() == NULL);
    if (needsProject)
        SetProject(project);

    // Copy the file data to the new document
    CopyDataToMemory(*doc);

    if (needsProject)
        SetProject(NULL);

    return doc;
}

bool pxFileDocument::SaveToMemory(pxProject* project)
{
    if (GetUsingMemoryStorage())
        return true;

    wxString tempFilename = wxFileName::CreateTempFileName(wxT("mediadata"));
    bool success = SaveToFile(tempFilename, project);
    if (success)
    {
        m_savedObjectId = GetObjectId();
        SetObjectId(tempFilename);
        SetUsingMemoryStorage(true);
    }
    else
        wxRemoveFile(tempFilename);
    return success;
}

bool pxFileDocument::RestoreFromMemory(pxProject* project)
{
    if (!GetUsingMemoryStorage())
        return true;

    wxASSERT(!GetObjectId().IsEmpty());

    if (GetObjectId().IsEmpty() /* || m_savedObjectId.IsEmpty() */)
        return false;

    // If the saved object id really is empty, let's create one.
    // It's OK for this to be empty, because it means we pasted from
    // the clipboard which had previously been set by copying to memory
    // without saving the object id - because the clipboard object has no
    // project 'home' and no data object.
    if (m_savedObjectId.IsEmpty())
        m_savedObjectId = GenerateFileId();

    if (!wxFileExists(GetObjectId()))
    {
        wxLogError(wxString::Format(wxT("When restoring data managed by document '%s' from disk, the temporary file %s could not be found."), m_name.c_str(), GetProperties()->m_objectId.c_str()));
        return false;
    }

    wxFileInputStream stream(GetObjectId());
    GetProperties()->m_dataSize = stream.GetSize();
    
    if (!stream.IsOk())
        return false;

    pxFileDocumentCustomObject obj(this, m_savedObjectId, stream);
    
    if (project)
    {
        if (obj.Save(project->GetStorageContext(pxStorageContextSave)))
        {
            wxRemoveFile(GetObjectId());

            SetObjectId(m_savedObjectId);
            m_savedObjectId = wxEmptyString;

            SetUsingMemoryStorage(false);

            project->NotifyFileWritten();

            return true;
        }
        else
            return false;
    }
    else
        return false;
}

// Init the document
bool pxFileDocument::CreateNewDocument(int flags, pxDocumentData* data)
{
    pxFileDocumentData* fileData = wxDynamicCast(data, pxFileDocumentData);
    if (fileData)
    {
        if (fileData->m_sourceFilename.IsEmpty() || !wxFileExists(fileData->m_sourceFilename))
            return false;
        
        // Prompt for title if necessary
        if (!pxDocument::NewDocumentPrompt(wxTheApp->GetTopWindow(), flags, data))
            return false;

        if (!CreateFromFile(fileData->m_sourceFilename))
            return false;

        // FIXME: how does the id get allocated if pxProjectSQLStorage::InitializeNewDocument is
        // not called??
        // Should surely call pxDocument::CreateNewDocument first, removing the pxNEW_DOCUMENT_PROMPT_TITLE flag since should
        // have processed this already (and add pxNEW_DOCUMENT_QUIET).

        wxASSERT(m_id > 0);

        return true;
    }
    else
    {
        // Prompt for title and file
        if (!pxDocument::CreateNewDocument(flags, data))
            return false;
    }

    return true;
}

// Shows a new document prompt.
bool pxFileDocument::NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data)
{
    if (flags & pxNEW_DOCUMENT_QUIET)
        return true;

    // Can prompt for title _and_ document-specific information.
    if (flags & pxNEW_DOCUMENT_PROMPT_TITLE)
    {
        if (!pxDocument::NewDocumentPrompt(parent, flags, data))
            return false;
    }

    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    wxString filename = wxEmptyString;
    wxString path = GetProject()->GetProjectFolder();
    wxString wildcard = _T("All files (*)|*") ;
    
    wxFileDialog dialog(parent,
        _("Choose an existing file"),
        path, filename ,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString fullPath = dialog.GetPath();

        if (!CreateFromFile(fullPath))
            return false;
    }
    else
        return false;    
    
    return true;
}

/// Create silently from given filename
bool pxFileDocument::CreateFromFile(const wxString& filename)
{
    if (wxFileExists(filename))
    {
        GetProperties()->m_dataFilename = wxFileNameFromPath(filename);
        GetProperties()->m_objectId = GenerateFileId();
        GetProperties()->m_mimeType = GetMediaTypeForFile(filename);

        return LoadFromFile(filename, GetProject());
    }
    else
        return false;
}

// Extracts the data to a named file.
bool pxFileDocument::SaveToFile(const wxString& filename, pxProject* project)
{
    if (GetUsingMemoryStorage())
        return wxCopyFile(GetObjectId(), filename);

    wxFileOutputStream outputStream(filename);
    if (!outputStream.IsOk())
        return false;
    
    pxFileDocumentCustomObject obj(this, GetObjectId(), outputStream);
    return obj.Load(project->GetStorageContext(pxStorageContextLoad));
}

// Loads the file into the project; the current object id
// should already have been set.
bool pxFileDocument::LoadFromFile(const wxString& filename, pxProject* project, bool intoMemory)
{
    wxFileInputStream stream(filename);
    GetProperties()->m_dataSize = stream.GetSize();
    
    if (!stream.IsOk())
        return false;

    pxFileDocumentCustomObject obj(this, GetProperties()->m_objectId, stream);
    
    wxASSERT(project != NULL);
    
    if (project)
    {
        if (obj.Save(project->GetStorageContext(pxStorageContextSave)))
        {
            project->NotifyFileWritten();

            return true;
        }
        else
            return false;
    }
    else
        return false;
}

// Loads from the stream into the document.
bool pxFileDocument::LoadFromStream(wxInputStream& stream, pxProject* project)
{
    GetProperties()->m_dataSize = stream.GetSize();
    
    if (!stream.IsOk())
        return false;

    pxFileDocumentCustomObject obj(this, GetProperties()->m_objectId, stream);
    
    wxASSERT(GetProject() != NULL);
    
    if (GetProject())
    {
        if (obj.Save(project->GetStorageContext(pxStorageContextSave)))
        {
            project->NotifyFileWritten();

            return true;
        }
        else
            return false;
    }
    else
        return false;
}

// Copy file data to a different object
bool pxFileDocument::CopyData(pxFileDocument& dest)
{
    wxString tempFilename = wxFileName::CreateTempFileName(wxT("mediadata"));
    bool success = SaveToFile(tempFilename, GetProject());
    if (success)
    {
        success = dest.LoadFromFile(tempFilename, GetProject());
    }
    wxRemoveFile(tempFilename);
    return success;
}

// Copy file data to a different object, but store in memory
bool pxFileDocument::CopyDataToMemory(pxFileDocument& dest)
{
    // So far, we assume the memory storage is not active when being copied in this way.
    // If it is, then just copy the file.
    wxASSERT(!GetUsingMemoryStorage());

    wxString tempFilename = wxFileName::CreateTempFileName(wxT("mediadata"));
    bool success = SaveToFile(tempFilename, GetProject());
    if (success)
    {
        dest.SetObjectId(tempFilename);
        dest.SetUsingMemoryStorage(true);
    }
    else
        wxRemoveFile(tempFilename);
    return success;
}

bool pxFileDocument::DoAttach(pxProject* project, int flags)
{
    pxDocument::DoAttach(project, flags);

    // Convert from memory (actually file) storage to
    // object in the project
    if (GetUsingMemoryStorage() && project)
    {
        wxString tempFilename = GetObjectId();
        SetObjectId(GenerateFileId());
        SetUsingMemoryStorage(false);
        if (LoadFromFile(tempFilename, project))
        {
            wxRemoveFile(tempFilename);
            return true;
        }
        else
            return false;
    }

    return true;
}

// Deletion from index
bool pxFileDocument::Delete()
{
    return pxDocument::Delete();
}

// Override to schedule other objects for deletion
void pxFileDocument::ScheduleForDeletion()
{
    pxDocument::ScheduleForDeletion();
    if (GetProject())
    {
        if (!GetUsingMemoryStorage())
            GetProject()->AppendToDeleteList(GetProperties()->m_objectId);
    }
}

// Override to unschedule other objects for deletion
void pxFileDocument::UnscheduleForDeletion()
{
    pxDocument::UnscheduleForDeletion();
    if (GetProject())
        GetProject()->RemoveFromDeleteList(GetProperties()->m_objectId);
}

// Returns a unique id for the project, using document id and further allocated data id
wxString pxFileDocument::GenerateFileId()
{
    return wxString::Format(wxT("file %ld %ld"), GetId(), AllocateNewDataId());
}

// Save to stream
bool pxFileDocument::SaveStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(GetProperties()->GetDataFilename(), wxT("data-filename"));
    helper.Write(GetProperties()->GetDescription(), wxT("description"));
    helper.Write(GetProperties()->GetObjectId(), wxT("file-data-id"));
    helper.Write(GetProperties()->GetMIMEType(), wxT("mime-type"));
    helper.Write(GetProperties()->GetDataSize(), wxT("data-size"));
    helper.WriteEnd();

    return true;
}

// Load from stream
bool pxFileDocument::LoadStream(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant variant;
    while (helper.Read(variant))
    {
        wxString name(variant.GetName());
        if (name == wxT("data-filename"))
            GetProperties()->m_dataFilename = variant.GetString();
        else if (name == wxT("file-data-id"))
            GetProperties()->m_objectId = variant.GetString();
        else if (name == wxT("description"))
            GetProperties()->m_description = variant.GetString();
        else if (name == wxT("mime-type"))
            GetProperties()->m_mimeType = variant.GetString();
        else if (name == wxT("data-size"))
            GetProperties()->m_dataSize = variant.GetLong();

        variant.MakeNull();
    }

    return true;
}

// Save custom objects to stream: only used when serializing to an external file
bool pxFileDocument::SaveCustomObjectsToStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);

    wxASSERT(GetProject() != NULL);
    if (!GetProject())
    {
        dataStream << (int) 0;
        return false;
    }

    if (GetUsingMemoryStorage())
    {
        {
            wxLogNull log;
            wxFile file;
            if (!file.Open(GetObjectId()))
            {
                dataStream << (wxUint64) 0;
                return false;
            }
            dataStream << (wxUint64) file.Length();
        }
        return FileUtilities::CopyFileToStream(stream, GetObjectId());
    }
    else
    {
        dataStream << (wxUint64) GetProperties()->GetDataSize();

        pxFileDocumentCustomObject obj(this, GetObjectId(), stream);
        return obj.Load(GetProject()->GetStorageContext(pxStorageContextLoad));
    }
}

// Load custom objects from stream: only used when serializing from an external file
bool pxFileDocument::LoadCustomObjectsFromStream(wxInputStream& stream)
{
    wxASSERT(GetProject() != NULL);
    if (!GetProject())
    {
        return false;
    }

    wxDataInputStream dataStream(stream);
    wxUint64 dataSize = 0;
    dataStream >> dataSize;

    GetProperties()->m_dataSize = dataSize;

    if (GetUsingMemoryStorage())
    {
        if (wxFileExists(GetObjectId()))
            wxRemoveFile(GetObjectId());
        if (dataSize == 0)
        {
            wxFile file;
            file.Create(GetObjectId(), true);
            return true;
        }
        else
            return FileUtilities::CopyStreamToFile2(stream, GetObjectId(), dataSize);
    }
    else
    {
        if (GetProperties()->m_objectId.IsEmpty())
        {
            GetProperties()->m_objectId = GenerateFileId();
        }

        pxFileDocumentCustomObject obj(this, GetProperties()->m_objectId, stream, dataSize);

        if (obj.Save(GetProject()->GetStorageContext(pxStorageContextSave)))
        {
            GetProject()->NotifyFileWritten();

            return true;
        }
        else
            return false;
    }
    return true;
}

bool pxFileDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxDocument::EnumerateAttributes(attributes);

    // We want to keep this in the index so we can do a search for duplicate
    // ids without having to load the document
    attributes.Add(wxVariant(GetProperties()->m_objectId, wxT("file_object_id")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxFileDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (attribute.GetName() == wxT("file_object_id"))
    {
        GetProperties()->m_objectId = attribute.GetString();
        return true;
    }
    else
        return pxDocument::RecogniseAttribute(attribute);
}

long pxFileDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pxSEARCH_CASE_INSENS)
        target.MakeLower();

    // First search the filename
    wxString urlText(GetProperties()->GetDataFilename());
    if (flags & pxSEARCH_CASE_INSENS)
        urlText.MakeLower();

    int ret = urlText.Find(target);
    if (ret != -1)
        return (long) ret;

    // Then search description
    // If we switch back to using a file to store the info, uncomment this.
    if (!IsLoaded())
    {
        Load();
    }

    wxString toSearch(GetProperties()->m_description); // Cheap operation (reference counting)

    if (flags & pxSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    ret = toSearch.Find(target); // -1 or index in string

    return (long) ret;
}

bool pxFileDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if (!IsLoaded())
        Load();

    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    stream << wxT("<a href=\"") << GetFilename() << wxT("\" target=\"_new\">");
//    stream << wxT("<img src=\"url.gif\" border=0>");
    stream << GetFilename() << wxT("</a>\r\n");

    if (!GetProperties()->m_description.IsEmpty())
    {
        stream << wxT("<BR>\r\n");
        pxOutputTextAsHTML(stream, GetProperties()->m_description);
    }
    stream << wxT("<P>\r\n");

    return true;
}

/*
 * pxFileDocumentView represents a shortcut file note view
 */

IMPLEMENT_DYNAMIC_CLASS(pxFileDocumentView, pxView)

BEGIN_EVENT_TABLE(pxFileDocumentView, pxView)
END_EVENT_TABLE()

pxFileDocumentView::pxFileDocumentView():
  pxView(wxT("File Document"))
{
    m_filePanel = NULL;
}

pxFileDocumentView::~pxFileDocumentView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxFileDocumentView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

//    m_toolBar->Show(wxGetApp().m_showDocToolBar);

    pxFileDocument* doc = (pxFileDocument*) GetDocument();

    doc->Load();

    m_filePanel->Associate(doc);
    m_filePanel->TransferDataToView(this);

    doc->SetModified(false);

    m_window->Show(true);
    // textCtrl->SetFocus();

    return true ;
}

// Deactivate the view
bool pxFileDocumentView::Deactivate(int flags)
{
    //  pxFileDocument* doc = (pxFileDocument*) GetDocument();

    if (!pxView::Deactivate(flags))
        return false;

    m_filePanel->Associate(NULL);

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxFileDocumentView::TransferDataToDocument(pxDocument* doc)
{
    return m_filePanel->TransferDataToDocument(this);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxFileDocumentView::TransferDataToView(pxDocument* doc)
{
    return m_filePanel->TransferDataToView(this);
}

// Create the necessary windows for this view
bool pxFileDocumentView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pxFileDocumentView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_filePanel = new pxFileDocumentPanel(m_window, -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
    m_filePanel->SetDropTarget(new pxFileDocumentTarget(this));

    // TODO
#if 0
    m_filePanel->GetLocationCtrl()->SetDropTarget(new pxFileDocumentTarget(m_filePanel));
    m_filePanel->GetDescriptionCtrl()->SetDropTarget(new pxFileDocumentTarget(m_filePanel));
#endif

    viewContainer->SetContainerClientWindow(m_filePanel);
    viewContainer->SetView(this);

    m_filePanel->SetView(this);

    return true;
}

// Destroy the windows for this view
bool pxFileDocumentView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_filePanel = NULL;
    return true;
}

// Set the focus to the main content window
bool pxFileDocumentView::SetFocus()
{
    // TODO
    // m_urlTextCtrl->SetFocus();
    return true;
}

// Initialize the content-specific toolbar
void pxFileDocumentView::InitToolBar(wxToolBar* toolBar)
{
}

// Called when the view's appearance has been changed and needs refreshing
void pxFileDocumentView::RefreshAppearance()
{
    pxView::RefreshAppearance();

    // TODO
#if 0
    wxTextCtrl* textCtrl = m_filePanel->GetDescriptionCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
#endif
}

// Finish any editing so that it's safe to change the underlying data
bool pxFileDocumentView::FinishEditing()
{
    return true;
}

/*
 * pxFileDocumentDescriptionTextCtrl
 */

IMPLEMENT_CLASS(pxFileDocumentDescriptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxFileDocumentDescriptionTextCtrl, wxTextCtrl)
    EVT_CHAR(pxFileDocumentDescriptionTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pxFileDocumentDescriptionTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxFileDocumentDescriptionTextCtrl::pxFileDocumentDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

void pxFileDocumentDescriptionTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    parent->GetView()->GetDocument()->SetModified(true);
    //if (m_filename.IsEmpty()) // modifies project
        parent->GetView()->GetDocument()->GetProject()->SetIndexModified(true);

    event.Skip();
}

void pxFileDocumentDescriptionTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(true);
    }
    event.Skip();
}

/*
 * pxFileDocumentTextCtrl
 */

IMPLEMENT_CLASS(pxFileDocumentTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxFileDocumentTextCtrl, wxTextCtrl)
    EVT_CHAR(pxFileDocumentTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pxFileDocumentTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxFileDocumentTextCtrl::pxFileDocumentTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void pxFileDocumentTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = wxDynamicCast(GetParent()->GetParent(), pxViewContainerWindow);
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);

    event.Skip();
}

void pxFileDocumentTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pxViewContainerWindow* parent = wxDynamicCast(GetParent()->GetParent(), pxViewContainerWindow);
        if (parent && parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(true);
    }
    event.Skip();
}

/*
 * pxFileDocumentTemplate class
 *
 */

IMPLEMENT_CLASS(pxFileDocumentTemplate, pxDocumentTemplate)

pxFileDocumentTemplate::pxFileDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pxFileDocumentTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    return false;
}

pxDocument* pxFileDocumentTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    return NULL;
}

bool pxFileDocumentTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    size_t nFiles = filenames.GetCount();
    if (nFiles > 0)
    {
        wxString filename = filenames[0];
#ifdef __WXMSW__
        wxString path, file, ext;
        wxFileName::SplitPath(filename, & path, & file, & ext);
        if (ext.Lower() == wxT("lnk"))
        {
            wxString linkedFilename = pxGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif

        // TODO
        // m_pOwner->GetLocationCtrl()->SetValue(filename);
    }
    return true;
}

/*
 * pxFileDocumentPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( pxFileDocumentPanel, wxPanel )


/*
 * pxFileDocumentPanel event table definition
 */

BEGIN_EVENT_TABLE( pxFileDocumentPanel, wxPanel )

////@begin pxFileDocumentPanel event table entries
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_FILENAME, pxFileDocumentPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_MIMETYPE, pxFileDocumentPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_IMPORT, pxFileDocumentPanel::OnMediaObjectUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_MEDIAOBJECTPANEL_DESCRIPTION, pxFileDocumentPanel::OnMediaObjectUpdateEnableIfWritable )
////@end pxFileDocumentPanel event table entries

END_EVENT_TABLE()


/*
 * pxFileDocumentPanel constructors
 */

pxFileDocumentPanel::pxFileDocumentPanel()
{
    Init();
}

pxFileDocumentPanel::pxFileDocumentPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * pxFileDocumentPanel creator
 */

bool pxFileDocumentPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    return true;
}

/*
 * pxFileDocumentPanel destructor
 */

pxFileDocumentPanel::~pxFileDocumentPanel()
{
////@begin pxFileDocumentPanel destruction
////@end pxFileDocumentPanel destruction
}


/*
 * Member initialisation
 */

void pxFileDocumentPanel::Init()
{
    m_document = NULL;
    m_view = NULL;

////@begin pxFileDocumentPanel member initialisation
    m_filenameCtrl = NULL;
    m_mimeTypeCtrl = NULL;
    m_descriptionCtrl = NULL;
////@end pxFileDocumentPanel member initialisation
}


/*
 * Control creation for pxFileDocumentPanel
 */

void pxFileDocumentPanel::CreateControls()
{    
////@begin pxFileDocumentPanel content construction
    pxFileDocumentPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer5 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer4->Add(itemFlexGridSizer5, 1, wxALIGN_TOP|wxRIGHT, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel1, wxID_STATIC, _("File name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_filenameCtrl = new pxFileDocumentTextCtrl( itemPanel1, ID_MEDIAOBJECTPANEL_FILENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(100, -1)), 0 );
    itemFlexGridSizer5->Add(m_filenameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemPanel1, wxID_STATIC, _("Media type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_mimeTypeCtrlStrings;
    m_mimeTypeCtrl = new wxComboBox( itemPanel1, ID_MEDIAOBJECTPANEL_MIMETYPE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(100, -1)), m_mimeTypeCtrlStrings, wxCB_DROPDOWN );
    itemFlexGridSizer5->Add(m_mimeTypeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemFlexGridSizer5->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer10, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_IMPORT, _("Import File"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemBoxSizer10->Add(itemButton11, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_EXPORT, _("Export File"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer10->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemPanel1, ID_MEDIAOBJECTPANEL_OPEN, _("Open"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton14, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemPanel1, wxID_STATIC, _("Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_descriptionCtrl = new pxFileDocumentDescriptionTextCtrl( itemPanel1, ID_MEDIAOBJECTPANEL_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(-1, 31)), wxTE_MULTILINE );
    itemBoxSizer3->Add(m_descriptionCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end pxFileDocumentPanel content construction
}


/*
 * Should we show tooltips?
 */

bool pxFileDocumentPanel::ShowToolTips()
{
    return true;
}

/// Associates with the document, or resets validators
/// if NULL
void pxFileDocumentPanel::Associate(pxFileDocument* doc)
{
    m_document = doc;

    if (doc)
    {
        m_filenameCtrl->SetValidator(wxGenericValidator(doc->GetProperties()->GetDataFilenamePtr()));
        m_descriptionCtrl->SetValidator(wxGenericValidator(doc->GetProperties()->GetDescriptionPtr()));
        m_mimeTypeCtrl->SetValidator(wxGenericValidator(doc->GetProperties()->GetMIMETypePtr()));

        wxArrayString strings;
        doc->GetMediaTypeStrings(strings);
        m_mimeTypeCtrl->Append(strings);
    }
    else
    {
        m_filenameCtrl->SetValidator(wxDefaultValidator);
        m_descriptionCtrl->SetValidator(wxDefaultValidator);
        m_mimeTypeCtrl->SetValidator(wxDefaultValidator);
    }
}

/// Save any data from the view to the document. This may only be needed
/// if the view contains data not yet in the document, e.g. a text control.
bool pxFileDocumentPanel::TransferDataToDocument(pxFileDocumentView* WXUNUSED(view))
{
    TransferDataFromWindow();
    return true;
}

/// Load any data from the document to the view. This may only be needed
/// if the document contains data not yet in the view, e.g. a text control.
bool pxFileDocumentPanel::TransferDataToView(pxFileDocumentView* WXUNUSED(view))
{
    TransferDataToWindow();
    return true;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_MEDIAOBJECTPANEL_FILENAME
 */

void pxFileDocumentPanel::OnMediaObjectUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_document || !m_document->GetProject()->IsReadOnly());
}

/*
 * Get bitmap resources
 */

wxBitmap pxFileDocumentPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxFileDocumentPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxFileDocumentPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon pxFileDocumentPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxFileDocumentPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxFileDocumentPanel icon retrieval
}

IMPLEMENT_CLASS(pxFileDocumentCustomObject, pxCustomObject)

pxFileDocumentCustomObject::pxFileDocumentCustomObject(pxFileDocument* doc, const wxString& id,
                                               wxOutputStream& outputStream):
    pxCustomObject(doc)
{
    Init();

    m_doc = doc;
    m_pageId = id;
    m_outputStream = & outputStream;
}

pxFileDocumentCustomObject::pxFileDocumentCustomObject(pxFileDocument* doc, const wxString& id,
                                               wxInputStream& inputStream, wxLongLong dataSize):
    pxCustomObject(doc)
{
    Init();

    m_doc = doc;
    m_pageId = id;
    m_inputStream = & inputStream;
    m_dataSize = dataSize;
}

void pxFileDocumentCustomObject::Init()
{
    m_doc = NULL;
    m_inputStream = NULL;
    m_outputStream = NULL;
    m_dataSize = 0;
}

/// Called as a side-effect of Save
bool pxFileDocumentCustomObject::SaveStream(wxOutputStream& stream)
{
    wxASSERT(m_inputStream != NULL);

    if (m_inputStream)
    {
        if (m_dataSize > 0)
            return FileUtilities::BufferedCopy2(* m_inputStream, stream, m_dataSize);
        else
            return FileUtilities::BufferedCopy(* m_inputStream, stream);
    }
    else
        return false;
}

/// Called as a side-effect of Load
bool pxFileDocumentCustomObject::LoadStream(wxInputStream& stream)
{
    wxASSERT(m_outputStream != NULL);

    if (m_outputStream)
        return FileUtilities::BufferedCopy(stream, * m_outputStream);
    else
        return false;
}

/// Get the Id value
wxString pxFileDocumentCustomObject::GetId() const
{
    return m_pageId;
}

/// Get the DataType value
wxString pxFileDocumentCustomObject::GetDataType() const
{
    return wxT("File object");
}

/// Get the Title value
wxString pxFileDocumentCustomObject::GetTitle() const
{
    return m_doc->GetName();
}

/// Set modified
void pxFileDocumentCustomObject::SetModified(bool WXUNUSED(mod))
{
}

/// Get modified
bool pxFileDocumentCustomObject::GetModified() const
{
    return true;
}

/// Set loaded
void pxFileDocumentCustomObject::SetLoaded(bool WXUNUSED(loaded))
{
}

/// Get modified
bool pxFileDocumentCustomObject::GetLoaded() const
{
    return true;
}

void pxFileDocumentProperties::Copy(const pxFileDocumentProperties& properties)
{
    m_description = properties.m_description;
    m_objectId = properties.m_objectId;
    m_dataFilename = properties.m_dataFilename;
    m_mimeType = properties.m_mimeType;
    m_dataSize = properties.m_dataSize;
}

bool pxFileDocumentProperties::operator==(const pxFileDocumentProperties& properties) const
{
    return (m_description == properties.m_description &&
        m_objectId == properties.m_objectId &&
        m_dataFilename == properties.m_dataFilename &&
        m_mimeType == properties.m_mimeType &&
        m_dataSize == properties.m_dataSize);
}
