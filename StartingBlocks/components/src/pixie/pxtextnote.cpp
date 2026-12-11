/////////////////////////////////////////////////////////////////////////////
// Name:        pxtextnote.cpp
// Purpose:     Text note document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxtextnote.cpp,v 1.5 2007/11/07 08:01:14 anthemion Exp $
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
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

/*
 * pxTextNoteDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxTextNoteDocument, pxDocument)

pxTextNoteDocument::pxTextNoteDocument(const wxString& name):
	pxDocument(name)
{
    m_text = wxEmptyString;
    m_faceName = wxT("Arial");
    m_family = wxSWISS;
    m_pointSize = 10;
    m_insertionPoint = 0;
    SetTypeName(wxT("text-document"));
    SetIconName(wxT("text"));
    SetDefaultExtension(wxT("fol"));
}

pxTextNoteDocument::~pxTextNoteDocument()
{
}

/// Clone the document.
pxDocument* pxTextNoteDocument::Clone(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxTextNoteDocument* newDoc = new pxTextNoteDocument(GetName());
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
    newDoc->m_insertionPoint = m_insertionPoint;

    // If we're dragging we don't wish to change the filename.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
    }
    return newDoc;
}

// Save to stream
bool pxTextNoteDocument::SaveStream(wxOutputStream& stream)
{
    wxTextOutputStream textStream(stream);
    textStream << m_text;

    return true;
}

// Unload the data from the document, to free up memory.
bool pxTextNoteDocument::Unload()
{
    m_text = wxEmptyString;
    SetLoaded(false);
    return true;
}

// Load from stream
bool pxTextNoteDocument::LoadStream(wxInputStream& stream)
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
bool pxTextNoteDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(m_faceName, wxT("facename")));
    attributes.Add(wxVariant((long) m_pointSize, wxT("pointsize")));
    attributes.Add(wxVariant((long) m_family, wxT("family")));
    // attributes.Add(wxVariant((long) m_insertionPoint, wxT("insertionpoint")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxTextNoteDocument::RecogniseAttribute(const wxVariant& attribute)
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
#if 0
    else if (name == wxT("insertionpoint"))
    {
        m_insertionPoint = attribute.GetLong();
        return true;
    }
#endif
    return false;
}

long pxTextNoteDocument::SearchContent(const wxString& str, long searchFrom, int flags)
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
        Unload();
    }

    return (long) ret;
}

wxString pxTextNoteDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    return content;
}

bool pxTextNoteDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    pxOutputTextAsHTML(stream, m_text);

    if (!GetView())
        Unload();

    return true;
}

/*
 * pxTextNoteView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxTextNoteView, pxView)

BEGIN_EVENT_TABLE(pxTextNoteView, pxView)
    EVT_COMBOBOX(pxID_NOTES_POINT_SIZE_COMBOBOX, pxTextNoteView::OnPointSize)
    EVT_COMBOBOX(pxID_NOTES_FACENAME_COMBOBOX, pxTextNoteView::OnFacename)
END_EVENT_TABLE()

pxTextNoteView::pxTextNoteView():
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

pxTextNoteView::~pxTextNoteView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxTextNoteView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = wxDynamicCast(m_window, pxViewContainerWindow);
    containerWindow->Show(true);
    containerWindow->ShowHeader(GetDocument()->GetName());

#if 0
    bool show = false;
    pxGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);
    m_toolBar->Show(show);
#endif

    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();
//    textCtrl->SetValue(wxEmptyString);

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));

    pxTextNoteDocument* doc = (pxTextNoteDocument*) GetDocument();

    bool justLoaded = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        bool success = doc->Load();
        wxUnusedVar(success);
        wxASSERT_MSG(success, wxT("Load failed"));
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(false);

    textCtrl->Refresh();

    return true ;
}

// Deactivate the view
bool pxTextNoteView::Deactivate(int flags)
{
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pxTextNoteDocument* doc = (pxTextNoteDocument*) GetDocument();

    doc->SetInsertionPoint(textCtrl->GetInsertionPoint());

    if (!pxView::Deactivate(flags))
        return false;

    textCtrl->ChangeValue(wxEmptyString);

    return true;
}

//// Called when the view's appearance has been changed and needs refreshing
void pxTextNoteView::RefreshAppearance()
{
    pxView::RefreshAppearance();
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxTextNoteView::TransferDataToDocument(pxDocument* doc)
{
    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pxTextNoteDocument* textDoc = (pxTextNoteDocument*) doc;
    textDoc->SetText(textCtrl->GetValue());
    textDoc->SetLoaded(true);

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxTextNoteView::TransferDataToView(pxDocument* doc)
{
    wxASSERT( doc->IsLoaded() );

    if (!doc->IsLoaded())
        doc->Load();

    pxTextNoteCtrl* textCtrl = (pxTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    pxTextNoteDocument* textDoc = (pxTextNoteDocument*) doc;

    textCtrl->ChangeValue(textDoc->GetText());
    textCtrl->SetInsertionPoint(textDoc->GetInsertionPoint());

    return true;
}

// Create the necessary windows for this view
bool pxTextNoteView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxTextNoteView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxTextNoteView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6),
        wxCLIP_CHILDREN|wxNO_BORDER);

    m_window = viewContainer;
    m_window->Show(false);
    viewContainer->SetView(this);

    if (pxGetProjectManager().SupportsTags(NULL))
    {
        // There's no toolbar, so make sure there's a simulated tag button
        viewContainer->CreateHeader(pxHEADER_OPTION_SHOW_TAG_BUTTON);
    }

    m_textCtrl = new pxTextNoteCtrl(viewContainer, pxID_NOTES_WINDOW, wxEmptyString, wxDefaultPosition, wxSize(100, 100),
       wxTE_MULTILINE|wxTE_RICH2);
    m_textCtrl->SetHelpText(_("Type text into this control."));
    viewContainer->SetContainerClientWindow(m_textCtrl);

    return true;
}

// Destroy the windows for this view
bool pxTextNoteView::DestroyWindows(pxContainerWindow* container)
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
bool pxTextNoteView::SetFocus()
{
    if (m_textCtrl)
        m_textCtrl->SetFocus();
    return true;
}

// Initialize the content-specific toolbar
void pxTextNoteView::InitToolBar(wxToolBar* toolBar)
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
void pxTextNoteView::OnPointSize(wxCommandEvent& event)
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

            ((pxTextNoteDocument*) GetDocument())->SetPointSize(pointSize);
            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetAllModified(true);
        }
    }
}

// The user has selected a new facename
void pxTextNoteView::OnFacename(wxCommandEvent& event)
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

            ((pxTextNoteDocument*) GetDocument())->SetFacename(str);

            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetAllModified(true);

            // TODO: What about family? Hmm.
        }
    }
}

// Import, prompting for a file to import.
bool pxTextNoteView::Import(wxWindow* parent)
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
wxWindow* pxTextNoteView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = wxDynamicCast(m_window, pxViewContainerWindow);

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return m_textCtrl;
}

/*
 * pxTextNoteCtrl
 */

IMPLEMENT_CLASS(pxTextNoteCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxTextNoteCtrl, wxTextCtrl)
    EVT_CHAR(pxTextNoteCtrl::OnChar)
    EVT_MENU(wxID_CUT, pxTextNoteCtrl::OnCut)
    EVT_MENU(wxID_PASTE, pxTextNoteCtrl::OnPaste)
    EVT_TEXT(-1, pxTextNoteCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxTextNoteCtrl::pxTextNoteCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

static pxViewContainerWindow* pxGetContainerWindow(wxWindow* win)
{
    while (win && !win->IsKindOf(CLASSINFO(pxViewContainerWindow)))
        win = win->GetParent();
    return wxDynamicCast(win, pxViewContainerWindow);
}

void pxTextNoteCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = wxDynamicCast(pxGetContainerWindow(this), pxViewContainerWindow) ;
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);

    event.Skip();
}

void pxTextNoteCtrl::OnPaste(wxCommandEvent& event)
{
    pxViewContainerWindow* parent = wxDynamicCast(pxGetContainerWindow(this), pxViewContainerWindow) ;
    if (parent && CanPaste())
    {
        Paste();
        parent->GetView()->GetDocument()->SetModified(true);
    }
}

void pxTextNoteCtrl::OnCut(wxCommandEvent& event)
{
    pxViewContainerWindow* parent = wxDynamicCast(pxGetContainerWindow(this), pxViewContainerWindow) ;
    if (parent && CanCut())
    {
        Cut();
        parent->GetView()->GetDocument()->SetModified(true);
    }
}

void pxTextNoteCtrl::OnTextUpdated(wxCommandEvent& event)
{
    pxViewContainerWindow* parent = wxDynamicCast(pxGetContainerWindow(this), pxViewContainerWindow) ;
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);
    event.Skip();
}

/*
 * pxTextNoteTemplate class
 *
 */

IMPLEMENT_CLASS(pxTextNoteTemplate, pxDocumentTemplate)

pxTextNoteTemplate::pxTextNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pxTextNoteTemplate::CanPasteNewFromClipboard(pxDocument* parent)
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

pxDocument* pxTextNoteTemplate::PasteNewFromClipboard(pxDocument* parent)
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
            str = str.BeforeFirst(_T('\n'));
            str = str.BeforeFirst(_T('\r'));

            if (str.Len() > 40)
            {
                str = str.Left(40) + _T("...");
            }

            doc = CreateDocument();
            doc->SetName(str);
            ((pxTextNoteDocument*)doc)->SetText(text);

        }
        wxTheClipboard->Close();
    }
    return doc;
}
