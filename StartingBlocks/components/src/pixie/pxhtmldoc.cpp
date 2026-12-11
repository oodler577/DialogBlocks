/////////////////////////////////////////////////////////////////////////////
// Name:        pxhtmldoc.cpp
// Purpose:     Simple, read-only HTML page document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-30
// RCS-ID:      $Id: pxhtmldoc.cpp,v 1.3 2007/12/02 16:42:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include "wx/txtstrm.h"
#include <wx/textfile.h>
#include <wx/variant.h>
#include <wx/html/htmlwin.h>

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxhtmldoc.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

/*
 * pxHTMLDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxHTMLDocument, pxDocument)
IMPLEMENT_DYNAMIC_CLASS(pxHTMLDocumentNonPersistent, pxHTMLDocument)

pxHTMLDocument::pxHTMLDocument(const wxString& name):
	pxDocument(name)
{
    m_text = wxEmptyString;
    SetIconName(_T("text"));
    SetTypeName(_T("html-document"));
    SetDefaultExtension(wxT("htn"));
}

pxHTMLDocument::~pxHTMLDocument()
{
}

/// Clone the document.
pxDocument* pxHTMLDocument::Clone(pxProject* project)
{
    pxHTMLDocument* doc = new pxHTMLDocument(GetName());
    doc->CopyObject(*this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    // If we're dragging we don't wish to change the filename.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
        doc->m_originalFilename = wxEmptyString;
    }
    return doc;
}

/// Helper for Clone
void pxHTMLDocument::CopyObject(const pxHTMLDocument& doc)
{
    pxDocument::CopyObject(doc);
    m_text = doc.m_text;
    m_cwd = doc.m_cwd;
}

// Save to stream
bool pxHTMLDocument::SaveStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);

    if (!dataStream.IsOk())
        return false;
    
    pxWriteAttributeValue(wxVariant(wxT("utf8"), wxT("encoding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_text, wxT("text")), dataStream);
    pxWriteAttributeValue(wxVariant(GetTypeName(), wxT("type")), dataStream);
    pxWriteAttributeValue(wxVariant(GetCwd(), wxT("cwd")), dataStream);
    pxWriteAttributeEnd(dataStream);

    return true;
}

// Unload the data from the document, to free up memory.
bool pxHTMLDocument::Unload()
{
    m_text = wxEmptyString;
    m_cwd = wxEmptyString;

    SetLoaded(false);
    return true;
}

// Load from stream
bool pxHTMLDocument::LoadStream(wxInputStream& stream)
{
    pxDataInputStream dataStream(stream);

    if (stream.IsOk())
    {
        wxVariant attr;

        bool isUnicode = true;

        // Get project properties
        while (pxReadAttributeValue(attr, dataStream, isUnicode))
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

        SetModified(false);
        SetLoaded(true);

        return true;
    }
    else
        return false;

    return true;
}

long pxHTMLDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pxSEARCH_CASE_INSENS)
        target.MakeLower();

    if (!IsLoaded())
        Load();

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pxSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    int ret = toSearch.Find(target); // -1 or index in string
    if (!GetView())
    {
        m_text = wxEmptyString;
        SetLoaded(false);
    }

    return (long) ret;
}

wxString pxHTMLDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    return m_text;
}

bool pxHTMLDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    stream << m_text;

    if (!GetView())
    {
        SetLoaded(false);
    }

    return true;
}

/*
 * Non-persistent version.
 */

/// Clone the document.
pxDocument* pxHTMLDocumentNonPersistent::Clone()
{
    pxHTMLDocumentNonPersistent* doc = new pxHTMLDocumentNonPersistent(GetName());
    doc->CopyObject(*this);
    return doc;
}

/*
 * pxHTMLView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxHTMLView, pxView)

BEGIN_EVENT_TABLE(pxHTMLView, pxView)
END_EVENT_TABLE()

pxHTMLView::pxHTMLView():
  pxView(_T("HTML View"))
{
    m_htmlWindow = NULL;
}

pxHTMLView::~pxHTMLView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxHTMLView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->Show(true);
    containerWindow->ShowHeader(GetDocument()->GetName());

    wxASSERT_MSG( (m_htmlWindow != NULL), _T("Content window not found in Activate"));

    pxHTMLDocument* doc = (pxHTMLDocument*) GetDocument();

    bool justLoaded = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        doc->Load();
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(false);

    m_htmlWindow->Show(true);

    return true ;
}

// Deactivate the view
bool pxHTMLView::Deactivate(int flags)
{
    if (!pxView::Deactivate(flags))
        return false;

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxHTMLView::TransferDataToDocument(pxDocument* doc)
{
    doc->SetLoaded(true);
    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxHTMLView::TransferDataToView(pxDocument* doc)
{
    wxASSERT_MSG( (m_htmlWindow != NULL), _T("Content window not found in TransferDataToView"));

    pxHTMLDocument* textDoc = (pxHTMLDocument*) doc;

    if (!textDoc->GetCwd().IsEmpty() && wxDirExists(textDoc->GetCwd()))
        wxSetWorkingDirectory(textDoc->GetCwd());

    m_htmlWindow->SetPage(textDoc->GetText());

    return true;
}

// Create the necessary windows for this view
bool pxHTMLView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxHTMLView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxHTMLView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1,
        wxDefaultPosition, wxSize(100, 100), wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    m_htmlWindow = new wxHtmlWindow(viewContainer, -1, wxDefaultPosition, wxSize(100, 100), pxGetControlBorderStyle() /* wxSUNKEN_BORDER */);
#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    m_htmlWindow->SetStandardFonts(fontSize);
#endif
    viewContainer->SetContainerClientWindow(m_htmlWindow);

    return true;
}

// Destroy the windows for this view
bool pxHTMLView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_htmlWindow = NULL;
    return true;
}

// Set the focus to the main content window
bool pxHTMLView::SetFocus()
{
    if (m_htmlWindow)
        m_htmlWindow->SetFocus();
    return true;
}

// Import, prompting for a file to import.
bool pxHTMLView::Import(wxWindow* parent)
{
#if 0
    wxString wildcard;

    wildcard = _T("HTML files (*.htm*)|*.htm*|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import HTML file"), wxEmptyString, wxEmptyString,
        wildcard, wxOPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        GetDocument()->SetModified(true);
        return m_htmlWindow->LoadFile(str);
    }
#endif
    return false;
}

// Find the text control that has the focus.
wxWindow* pxHTMLView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = (pxViewContainerWindow*) m_window;

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return win;
    else
        return NULL;
}

/*
 * pxHTMLTemplate class
 *
 */

IMPLEMENT_CLASS(pxHTMLTemplate, pxDocumentTemplate)

pxHTMLTemplate::pxHTMLTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, visible)
{
    SetTransient(true);
}

bool pxHTMLTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    bool canPaste = false;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
    return canPaste;
}

pxDocument* pxHTMLTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    pxDocument* doc = (pxDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            wxString str(text);
            str.Trim(false);
            str.Trim(true);
            str = str.BeforeFirst('\n');
            str = str.BeforeFirst('\r');

            if (str.Len() > 40)
            {
                str = str.Left(40) + _T("...");
            }

            doc = new pxHTMLDocument(str);
            ((pxHTMLDocument*)doc)->SetText(text);

        }
        wxTheClipboard->Close();
    }
    return doc;
}

