/////////////////////////////////////////////////////////////////////////////
// Name:        pxtextfolder.cpp
// Purpose:     Text folder document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxtextfolder.cpp,v 1.5 2007/11/07 08:01:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/txtstrm.h>
#include <wx/file.h>
#include <wx/variant.h>

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxtextnote.h"
#include "pixie/pxtextfolder.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

/*
 * pxTextFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxTextFolderDocument, pxFolderDocument)

pxTextFolderDocument::pxTextFolderDocument(const wxString& name):
	pxFolderDocument(name)
{
    m_text = wxEmptyString;
    m_faceName = wxT("Arial");
    m_family = wxSWISS;
    m_pointSize = 10;
    SetTypeName(wxT("text-folder-document"));
    SetIconName(wxT("folder"));
    SetDefaultExtension(wxT("fol"));
}

pxTextFolderDocument::~pxTextFolderDocument()
{
}

/// Clone the document.
pxDocument* pxTextFolderDocument::Clone(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxTextFolderDocument* newDoc = new pxTextFolderDocument(GetName());
    newDoc->CopyObject(* this);
    newDoc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        newDoc->SetId(GetId());
    else
        newDoc->SetId(project->AllocateNewId());

    newDoc->m_text = m_text;
    newDoc->m_faceName = m_faceName;
    newDoc->m_pointSize = m_pointSize;
    newDoc->m_family = m_family;

    // If we're dragging we don't wish to change the filename.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
        newDoc->m_originalFilename = wxEmptyString;
    }
    return newDoc;
}

// Unload the data from the document, to free up memory.
bool pxTextFolderDocument::Unload()
{
    m_text = wxEmptyString;
    SetLoaded(false);
    return true;
}

// Save to stream
bool pxTextFolderDocument::SaveStream(wxOutputStream& stream)
{
    wxTextOutputStream textStream(stream);
    textStream << m_text;

    return true;
}

// Load from stream
bool pxTextFolderDocument::LoadStream(wxInputStream& stream)
{
    unsigned char *buf = new unsigned char[stream.GetSize()+1];
    stream.Read((void*) buf, stream.GetSize());
    buf[stream.GetSize()] = 0;

    wxString str;
    bool success = pxDoEncodingConversion((char*) buf, stream.GetSize(), wxEmptyString, str, _("this file"), pxREAD_TEXT_TRY_ENCODINGS_SILENTLY);

    delete[] buf;

    if (success)
    {
        m_text = str;
    }
    else
        return false;

    return true;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pxTextFolderDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(m_faceName, wxT("facename")));
    attributes.Add(wxVariant((long) m_pointSize, wxT("pointsize")));
    attributes.Add(wxVariant((long) m_family, wxT("family")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxTextFolderDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pxDocument::RecogniseAttribute(attribute))
        return true;

    wxString name(attribute.GetName());
    if (name == wxT("facename"))
    {
        m_faceName = attribute.GetString();
        return true;
    }
    else if (name == wxT("family"))
    {
        m_family = attribute.GetLong();
        return true;
    }
    else if (name == wxT("pointsize"))
    {
        m_pointSize = attribute.GetLong();
        return true;
    }

    return false;
}

long pxTextFolderDocument::SearchContent(const wxString& str, long searchFrom, int flags)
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

wxString pxTextFolderDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    return content;
}

bool pxTextFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    pxOutputTextAsHTML(stream, m_text);

    if (!GetView())
    {
        SetLoaded(false);
        m_text = wxEmptyString;
    }

    return true;
}

/*
 * pxTextFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxTextFolderView, pxView)

BEGIN_EVENT_TABLE(pxTextFolderView, pxView)
    EVT_COMBOBOX(pxID_NOTES_POINT_SIZE_COMBOBOX, pxTextFolderView::OnPointSize)
    EVT_COMBOBOX(pxID_NOTES_FACENAME_COMBOBOX, pxTextFolderView::OnFacename)
END_EVENT_TABLE()

pxTextFolderView::pxTextFolderView():
  pxView(_T("Notes"))
{
    m_facenameComboBox = (wxComboBox*) NULL;
    m_pointSizeComboBox = (wxComboBox*) NULL;
    m_textCtrl = NULL;

    // Get the available facenames
    pxFontEnumerator enumerator;
    enumerator.EnumerateFacenames();

    m_faceNames = enumerator.GetFacenames();
}

pxTextFolderView::~pxTextFolderView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxTextFolderView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = wxDynamicCast(m_window, pxViewContainerWindow);
    containerWindow->Show(true);
    containerWindow->ShowHeader(GetDocument()->GetName());

    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));

    pxTextFolderDocument* doc = (pxTextFolderDocument*) GetDocument();

    bool justLoaded = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        doc->Load();
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(false);

    textCtrl->Refresh();

    return true ;
}

// Deactivate the view
bool pxTextFolderView::Deactivate(int flags)
{
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    if (!pxView::Deactivate(flags))
        return false;

    textCtrl->ChangeValue(wxEmptyString);

    return true;
}

//// Called when the view's appearance has been changed and needs refreshing
void pxTextFolderView::RefreshAppearance()
{
    pxView::RefreshAppearance();
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxTextFolderView::TransferDataToDocument(pxDocument* doc)
{
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pxTextFolderDocument* textDoc = (pxTextFolderDocument*) doc;
    textDoc->SetText(textCtrl->GetValue());
    textDoc->SetLoaded(true);

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxTextFolderView::TransferDataToView(pxDocument* doc)
{
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    pxTextFolderDocument* textDoc = (pxTextFolderDocument*) doc;

    textCtrl->SetValue(textDoc->GetText());
    textCtrl->SetInsertionPoint(0);

    return true;
}

// Create the necessary windows for this view
bool pxTextFolderView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxTextFolderView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxTextFolderView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6),
        wxCLIP_CHILDREN|wxNO_BORDER);

    m_window = viewContainer;
    m_window->Show(false);
    viewContainer->SetView(this);

    m_textCtrl = new pxTextNoteCtrl(viewContainer, pxID_NOTES_WINDOW, wxEmptyString, wxDefaultPosition, wxSize(100, 100),
       wxTE_MULTILINE|wxTE_RICH2);
    m_textCtrl->SetHelpText(_("Type text into this control."));
    viewContainer->SetContainerClientWindow(m_textCtrl);

    return true;
}

// Destroy the windows for this view
bool pxTextFolderView::DestroyWindows(pxContainerWindow* container)
{
    if (m_toolBar)
        m_toolBar->Destroy();
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_textCtrl = NULL;
    m_toolBar = NULL;
    return true;
}

// Set the focus to the main content window
bool pxTextFolderView::SetFocus()
{
    if (m_textCtrl)
        m_textCtrl->SetFocus();
    return true;
}

// Initialize the content-specific toolbar
void pxTextFolderView::InitToolBar(wxToolBar* toolBar)
{
    // Create a combobox for point size
    int maxPointSize = 30;

    m_pointSizeComboBox = new wxComboBox(toolBar, pxID_NOTES_POINT_SIZE_COMBOBOX,
        wxEmptyString, wxPoint(1, 1), wxSize(40, 100), 0, (wxString*) NULL, wxCB_READONLY);

    int i;
    wxString str;
    for (i = 5; i <= maxPointSize; i++)
    {
        str.Printf(_T("%d"), i);
        m_pointSizeComboBox->Append(str);
        // pointSizes[i-1].Printf(_T("%d"), i);
    }

//    delete[] pointSizes;

    m_pointSizeComboBox->SetSelection(10 - 1);

    // Init the facename combobox.
    // NB: the height is not used in MSW. It's not even used for the list height,
    // so there's no way of specifying that. It seems that to get a decent
    // scrolling list height, you need to create the combobox with no strings,
    // then append them.
    m_facenameComboBox = new wxComboBox(toolBar, pxID_NOTES_FACENAME_COMBOBOX,
        wxEmptyString, wxPoint(44, 1), wxSize(170, 100), 0, (wxString*) NULL, wxCB_READONLY);

    m_facenameComboBox->Freeze();
    wxArrayString names;
    for (i = 0; i < (int) GetFacenames().GetCount(); i++)
    {
        wxString str(GetFacenames()[i]);
        names.Add(str);
    }
    names.Sort();
    m_facenameComboBox->Append(names);
    m_facenameComboBox->SetSelection(0);
    m_facenameComboBox->Thaw();
}

// The user has selected a new point size
void pxTextFolderView::OnPointSize(wxCommandEvent& event)
{
    int sel = m_pointSizeComboBox->GetSelection();
    if (sel != -1)
    {
        wxString str = m_pointSizeComboBox->GetString(sel);
        if (str != wxEmptyString)
        {
            int pointSize = wxAtoi((const wxChar*) str);
            wxFont font = m_textCtrl->GetFont();
            font.SetPointSize(pointSize);

            m_textCtrl->SetFont(font);
            m_textCtrl->Refresh();

            ((pxTextFolderDocument*) GetDocument())->SetPointSize(pointSize);
            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetAllModified(true);
        }
    }
}

// The user has selected a new facename
void pxTextFolderView::OnFacename(wxCommandEvent& event)
{
    int sel = m_facenameComboBox->GetSelection();
    if (sel != -1)
    {
        wxString str = m_facenameComboBox->GetString(sel);
        if (str != wxEmptyString)
        {
            wxFont font = m_textCtrl->GetFont();
            font.SetFaceName(str);

            m_textCtrl->SetFont(font);
            m_textCtrl->Refresh();

            ((pxTextFolderDocument*) GetDocument())->SetFacename(str);

            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetAllModified(true);

            // TODO: What about family? Hmm.
        }
    }
}

// Import, prompting for a file to import.
bool pxTextFolderView::Import(wxWindow* parent)
{
    wxString wildcard;

    wildcard = _T("Text files (*.txt)|*.txt|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import text file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) m_textCtrl;
        GetDocument()->SetModified(true);
        return textCtrl->LoadFile(str);
    }

    return false;
}

// Find the text control that has the focus,
// or the main text control if none.
wxWindow* pxTextFolderView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = wxDynamicCast(m_window, pxViewContainerWindow);

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return win;
    else
        return m_textCtrl;
}

/*
 * pxTextFolderTemplate class
 *
 */

IMPLEMENT_CLASS(pxTextFolderTemplate, pxDocumentTemplate)

pxTextFolderTemplate::pxTextFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

