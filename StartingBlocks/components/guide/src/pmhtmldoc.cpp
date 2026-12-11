/////////////////////////////////////////////////////////////////////////////
// Name:        pmhtmldoc.cpp
// Purpose:     Simple, read-only HTML page document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-30
// RCS-ID:      $Id: pmhtmldoc.cpp,v 1.3 2007/12/02 16:42:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/html/htmlwin.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmhtmldoc.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

/*
 * pmHTMLDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmHTMLDocument, pmDocument)
IMPLEMENT_DYNAMIC_CLASS(pmHTMLDocumentNonPersistent, pmHTMLDocument)

pmHTMLDocument::pmHTMLDocument(const wxString& name):
	pmDocument(name)
{
    m_text = wxEmptyString;
    SetIconName(_T("text"));
    SetTypeName(_T("html-document"));
    SetTransient(TRUE);
}

pmHTMLDocument::~pmHTMLDocument()
{
}

/// Clone the document.
pmDocument* pmHTMLDocument::Clone()
{
    pmHTMLDocument* doc = new pmHTMLDocument(GetName());
    doc->CopyObject(*this);

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
        doc->m_originalFilename = wxEmptyString;
    }
    return doc;
}

/// Helper for Clone
void pmHTMLDocument::CopyObject(const pmHTMLDocument& doc)
{
    pmDocument::CopyObject(doc);
    m_text = doc.m_text;
    m_cwd = doc.m_cwd;
}

// Init the document
bool pmHTMLDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    wxString filename = GetProject()->GenerateDocumentFilename(wxT("doc-"), wxT("htn"));
    SetFilename(filename);
    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(TRUE);
    GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());

    // Save the empty file to mark the fact we've allocated ourselves
    // this filename
    SetLoaded(TRUE);
    SetModified(TRUE);

    // If we copied the original source file, we don't need
    // to save it.
    if (!CopyOriginalFile())
    {
        Save();
    }

    return TRUE;
}

// Remove the file from disk
bool pmHTMLDocument::RemoveFile()
{
    if (GetOwnsFile())
        GetProject()->AppendToDeleteList(GetFullPath());
    return TRUE;
}

// Save document to file, if necessary.
bool pmHTMLDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return TRUE;

//    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Save"));

    if (m_filename.IsEmpty())
        return TRUE;

    wxString filename(GetFullPath());

    bool success = false;

    while (!success)
    {
        {
            success = DoSave(filename);
        }
        
        if (!success)
        {
            pmSaveFailureHandlingType handlingType = pmGetProjectManager().OnDocumentSaveFailure(this, filename);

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

    m_text = wxEmptyString;
    SetModified(FALSE);
    SetLoaded(FALSE);

    return TRUE;
}

// Save document to file
bool pmHTMLDocument::DoSave(const wxString& filename)
{
    if (pmIsReadOnly(filename))
        pmNotifyReadOnly(GetProject(), filename);

    if (pmIsReadOnly(filename))
    {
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
        wxFileOutputStream* stream = NULL;        

        if (!pmSafelyCreateFileOutputStream(& stream, tempFilename, pmGetProjectManager().GetMainFrame()))
            return false;

        {
            wxDataOutputStream dataStream(*stream);
            
            success = TRUE;
            
#if wxUSE_UNICODE
            pmWriteAttributeValue(wxVariant(wxT("utf8"), wxT("encoding")), dataStream);
#endif
            pmWriteAttributeValue(wxVariant(m_text, wxT("text")), dataStream);
            pmWriteAttributeValue(wxVariant(GetTypeName(), wxT("type")), dataStream);
            pmWriteAttributeValue(wxVariant(GetCwd(), wxT("cwd")), dataStream);
            pmWriteAttributeEnd(dataStream);
        }
        
        delete stream;
    }

    if (success)
    {
        if (!pmSafelyCopyFile(tempFilename, filename, wxEmptyString, false /* no backup */))
            return false;
    }
    else
        return false;

    return TRUE;
}

// Load document from file, if necessary.
bool pmHTMLDocument::Load()
{
//    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Load"));

    // We don't have to have a filename if we're
    // simply storing the HTML permanently.
    if (m_filename.IsEmpty())
    {
        SetModified(FALSE);
        SetLoaded(TRUE);
        return TRUE;
    }

    wxString filename(GetFullPath());

    if (!wxFileExists(filename))
    {
        m_text = wxEmptyString;
        return TRUE;
    }

    wxFileInputStream stream(filename);
    pmDataInputStream dataStream(stream);

    if (stream.Ok())
    {
        wxVariant attr;

        bool isUnicode = false;

        // Get project properties
        while (pmReadAttributeValue(attr, dataStream, isUnicode))
        {
            wxString name(attr.GetName());
            if (name == wxT("text"))
                m_text = attr.GetString();
            else if (name == wxT("cwd"))
                m_cwd = attr.GetString();
            else if (name == wxT("encoding"))
            {
                if (attr.GetString() == wxT("utf8"))
                    isUnicode = true;
            }
        }

        SetModified(FALSE);
        SetLoaded(TRUE);

        return TRUE;
    }
    else
        return FALSE;

    return TRUE;
}

long pmHTMLDocument::SearchContent(const wxString& str, long searchFrom, int flags)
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

wxString pmHTMLDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    return m_text;
}

bool pmHTMLDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    stream << m_text;

    if (!GetView())
    {
        SetLoaded(FALSE);
    }

    return TRUE;
}

/*
 * Non-persistent version.
 */

/// Clone the document.
pmDocument* pmHTMLDocumentNonPersistent::Clone()
{
    pmHTMLDocumentNonPersistent* doc = new pmHTMLDocumentNonPersistent(GetName());
    doc->CopyObject(*this);
    return doc;
}

// Init the document
bool pmHTMLDocumentNonPersistent::CreateNewDocument()
{
    SetModified(TRUE);
    SetLoaded(TRUE);
    return TRUE;
}

/*
 * pmHTMLView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pmHTMLView, pmView)

BEGIN_EVENT_TABLE(pmHTMLView, pmView)
END_EVENT_TABLE()

pmHTMLView::pmHTMLView():
  pmView(_T("HTML View"))
{
    m_htmlWindow = NULL;
}

pmHTMLView::~pmHTMLView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmHTMLView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->Show(TRUE);
    containerWindow->ShowHeader(GetDocument()->GetName());

    wxASSERT_MSG( (m_htmlWindow != NULL), _T("Content window not found in Activate"));

    pmHTMLDocument* doc = (pmHTMLDocument*) GetDocument();

    bool justLoaded = FALSE;
    if (!doc->IsLoaded())
    {
        justLoaded = TRUE;
        doc->Load();
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(FALSE);

    m_htmlWindow->Show(TRUE);

    return TRUE ;
}

// Deactivate the view
bool pmHTMLView::Deactivate(bool hideWindows)
{
    wxASSERT_MSG( (m_htmlWindow != NULL), _T("Content window not found in Deactivate"));

    pmHTMLDocument* doc = (pmHTMLDocument*) GetDocument();

    if (doc->IsModified() && doc->IsLoaded())
    {
        doc->Save();
        doc->SetModified(FALSE);
    }

    if (hideWindows)
    {
        GetWindow()->Show(FALSE);
    }

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmHTMLView::TransferDataToDocument(pmDocument* doc)
{
    doc->SetLoaded(TRUE);
    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmHTMLView::TransferDataToView(pmDocument* doc)
{
    wxASSERT_MSG( (m_htmlWindow != NULL), _T("Content window not found in TransferDataToView"));

    pmHTMLDocument* textDoc = (pmHTMLDocument*) doc;

    if (!textDoc->GetCwd().IsEmpty() && wxDirExists(textDoc->GetCwd()))
        wxSetWorkingDirectory(textDoc->GetCwd());

    m_htmlWindow->SetPage(textDoc->GetText());

    return TRUE;
}

// Create the necessary windows for this view
bool pmHTMLView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmHTMLView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pmHTMLView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxDefaultPosition, wxSize(200, 100), wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    m_htmlWindow = new wxHtmlWindow(viewContainer, -1, wxDefaultPosition, wxSize(200, 100), pmGetControlBorderStyle() /* wxSUNKEN_BORDER */);
#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    m_htmlWindow->SetStandardFonts(fontSize);
#endif
    viewContainer->SetContainerClientWindow(m_htmlWindow);

    return TRUE;
}

// Destroy the windows for this view
bool pmHTMLView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_htmlWindow = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmHTMLView::SetFocus()
{
    if (m_htmlWindow)
        m_htmlWindow->SetFocus();
    return TRUE;
}

// Import, prompting for a file to import.
bool pmHTMLView::Import(wxWindow* parent)
{
#if 0
    wxString wildcard;

    wildcard = _T("HTML files (*.htm*)|*.htm*|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import HTML file"), wxEmptyString, wxEmptyString,
        wildcard, wxOPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        GetDocument()->SetModified(TRUE);
        return m_htmlWindow->LoadFile(str);
    }
#endif
    return FALSE;
}

// Find the text control that has the focus.
wxTextCtrl* pmHTMLView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pmViewContainerWindow* viewContainer = (pmViewContainerWindow*) m_window;

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return NULL;
}

/*
 * pmHTMLTemplate class
 *
 */

IMPLEMENT_CLASS(pmHTMLTemplate, pmDocumentTemplate)

pmHTMLTemplate::pmHTMLTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, visible)
{
}

bool pmHTMLTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            canPaste = TRUE;
        }
        wxTheClipboard->Close();
    }
    return canPaste;
}

pmDocument* pmHTMLTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            wxString str(text);
            str.Trim(FALSE);
            str.Trim(TRUE);
            str = str.BeforeFirst('\n');
            str = str.BeforeFirst('\r');

            if (str.Len() > 40)
            {
                str = str.Left(40) + _T("...");
            }

            doc = new pmHTMLDocument(str);
            ((pmHTMLDocument*)doc)->SetText(text);

        }
        wxTheClipboard->Close();
    }
    return doc;
}

