/////////////////////////////////////////////////////////////////////////////
// Name:        pmtextfolder.cpp
// Purpose:     Text folder document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmtextfolder.cpp,v 1.5 2007/11/07 08:01:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/file.h"
#include "wx/variant.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmtextnote.h"
#include "guide/pmtextfolder.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

/*
 * pmTextFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmTextFolderDocument, pmFolderDocument)

pmTextFolderDocument::pmTextFolderDocument(const wxString& name):
	pmFolderDocument(name)
{
    m_text = wxEmptyString;
    m_faceName = wxT("Arial");
    m_family = wxSWISS;
    m_pointSize = 10;
    SetTypeName(wxT("text-folder-document"));
    SetIconName(wxT("folder"));
}

pmTextFolderDocument::~pmTextFolderDocument()
{
}

/// Clone the document.
pmDocument* pmTextFolderDocument::Clone()
{
    if (!IsLoaded())
        Load();

    pmTextFolderDocument* newDoc = new pmTextFolderDocument(GetName());
    newDoc->CopyObject(* this);

    newDoc->m_text = m_text;
    newDoc->m_faceName = m_faceName;
    newDoc->m_pointSize = m_pointSize;
    newDoc->m_family = m_family;

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
        newDoc->m_originalFilename = wxEmptyString;
    }
    return newDoc;
}

// Init the document
bool pmTextFolderDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    wxString filename = GetProject()->GenerateDocumentFilename(_T("doc-"), _T("fol"));
    SetFilename(filename);
    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(TRUE);
    GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());

    // Save the empty file to mark the fact we've allocated ourselves
    // this filename
    SetModified(TRUE);
    SetLoaded(TRUE);
    Save();

    return TRUE;
}

// Remove the file from disk
bool pmTextFolderDocument::RemoveFile()
{
    if (GetOwnsFile())
        GetProject()->AppendToDeleteList(GetFullPath());
    return TRUE;
}

// Save document to file, if necessary.
bool pmTextFolderDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return TRUE;

    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Save"));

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

// Save document to file, if necessary.
bool pmTextFolderDocument::DoSave(const wxString& filename)
{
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
        wxFile* file = NULL;
        if (!pmSafelyCreateFile(& file, tempFilename))
            return false;

        file->Write(m_text);
        delete file;
    
        success = TRUE;
    }

    if (success)
    {
        if (!pmSafelyCopyFile(tempFilename, filename, wxEmptyString, false /* no backup */))
            return false;
    }
    else
        return FALSE;

    return TRUE;
}

// Load document from file, if necessary.
bool pmTextFolderDocument::Load()
{
    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Load"));

    wxString filename(GetFullPath());

    if (!wxFileExists(filename))
    {
        m_text = wxEmptyString;
        return TRUE;
    }

    /// Read the text from a file to a string
    if (!pmReadText(filename, m_text, wxEmptyString /* assume UTF-8, but try ISO-8859-1 etc. */, pmREAD_TEXT_TRY_ENCODINGS_SILENTLY))
        return false;

#if 0
    wxFile file(filename, wxFile::read);
    if (!file.IsOpened())
        return FALSE;

    char* buf = new char[file.Length() + 1];
    file.Read(buf, file.Length());
    buf[file.Length()] = 0;    
    m_text = wxString::FromAscii(buf);
    delete[] buf;
#endif
    
    SetModified(FALSE);
    SetLoaded(TRUE);

    return TRUE;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pmTextFolderDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(m_faceName, wxT("facename")));
    attributes.Add(wxVariant((long) m_pointSize, wxT("pointsize")));
    attributes.Add(wxVariant((long) m_family, wxT("family")));

    return TRUE;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pmTextFolderDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pmDocument::RecogniseAttribute(attribute))
        return TRUE;

    wxString name(attribute.GetName());
    if (name == wxT("facename"))
    {
        m_faceName = attribute.GetString();
        return TRUE;
    }
    else if (name == wxT("family"))
    {
        m_family = attribute.GetLong();
        return TRUE;
    }
    else if (name == wxT("pointsize"))
    {
        m_pointSize = attribute.GetLong();
        return TRUE;
    }

    return FALSE;
}

long pmTextFolderDocument::SearchContent(const wxString& str, long searchFrom, int flags)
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

wxString pmTextFolderDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    return content;
}

bool pmTextFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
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

/*
 * pmTextFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pmTextFolderView, pmView)

BEGIN_EVENT_TABLE(pmTextFolderView, pmView)
    EVT_COMBOBOX(pmID_NOTES_POINT_SIZE_COMBOBOX, pmTextFolderView::OnPointSize)
    EVT_COMBOBOX(pmID_NOTES_FACENAME_COMBOBOX, pmTextFolderView::OnFacename)
END_EVENT_TABLE()

pmTextFolderView::pmTextFolderView():
  pmView(_T("Notes"))
{
    m_facenameComboBox = (wxComboBox*) NULL;
    m_pointSizeComboBox = (wxComboBox*) NULL;
    m_textCtrl = NULL;

    // Get the available facenames
    pmFontEnumerator enumerator;
    enumerator.EnumerateFacenames();

    m_faceNames = enumerator.GetFacenames();
}

pmTextFolderView::~pmTextFolderView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmTextFolderView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = wxDynamicCast(m_window, pmViewContainerWindow);
    containerWindow->Show(TRUE);
    containerWindow->ShowHeader(GetDocument()->GetName());

#if 0
    bool show = FALSE;
    pmGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);
    m_toolBar->Show(show);
#endif

    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));

    pmTextFolderDocument* doc = (pmTextFolderDocument*) GetDocument();

    bool justLoaded = FALSE;
    if (!doc->IsLoaded())
    {
        justLoaded = TRUE;
        doc->Load();
    }

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(FALSE);

    textCtrl->Refresh();

    return TRUE ;
}

// Deactivate the view
bool pmTextFolderView::Deactivate(bool hideWindows)
{
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pmTextFolderDocument* doc = (pmTextFolderDocument*) GetDocument();

    if (doc->IsModified() /* && doc->IsLoaded() */)
    {
        doc->Save();
        doc->SetModified(FALSE);
    }

    textCtrl->SetValue(wxEmptyString);

    if (hideWindows)
    {
        GetWindow()->Show(FALSE);
    }

    return TRUE;
}

//// Called when the view's appearance has been changed and needs refreshing
void pmTextFolderView::RefreshAppearance()
{
    pmView::RefreshAppearance();
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmTextFolderView::TransferDataToDocument(pmDocument* doc)
{
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pmTextFolderDocument* textDoc = (pmTextFolderDocument*) doc;
    textDoc->SetText(textCtrl->GetValue());
    textDoc->SetLoaded(TRUE);

    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmTextFolderView::TransferDataToView(pmDocument* doc)
{
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    pmTextFolderDocument* textDoc = (pmTextFolderDocument*) doc;

    textCtrl->SetValue(textDoc->GetText());
    textCtrl->SetInsertionPoint(0);

    return TRUE;
}

// Create the necessary windows for this view
bool pmTextFolderView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmTextFolderView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pmTextFolderView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6),
        wxCLIP_CHILDREN|wxNO_BORDER);

    m_window = viewContainer;
    m_window->Show(FALSE);
    viewContainer->SetView(this);

    m_textCtrl = new pmTextNoteCtrl(viewContainer, pmID_NOTES_WINDOW, wxEmptyString, wxDefaultPosition, wxSize(100, 100),
       wxTE_MULTILINE|wxTE_RICH2);
    m_textCtrl->SetHelpText(_("Type text into this control."));
    viewContainer->SetContainerClientWindow(m_textCtrl);

    return TRUE;
}

// Destroy the windows for this view
bool pmTextFolderView::DestroyWindows(pmContainerWindow* container)
{
    if (m_toolBar)
        m_toolBar->Destroy();
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_textCtrl = NULL;
    m_toolBar = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmTextFolderView::SetFocus()
{
    if (m_textCtrl)
        m_textCtrl->SetFocus();
    return TRUE;
}

// Initialize the content-specific toolbar
void pmTextFolderView::InitToolBar(wxBestToolBar* toolBar)
{
    // Create a combobox for point size
    int maxPointSize = 30;

    m_pointSizeComboBox = new wxComboBox(toolBar, pmID_NOTES_POINT_SIZE_COMBOBOX,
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
    m_facenameComboBox = new wxComboBox(toolBar, pmID_NOTES_FACENAME_COMBOBOX,
        wxEmptyString, wxPoint(44, 1), wxSize(170, 100), 0, (wxString*) NULL, wxCB_SORT|wxCB_READONLY);

    m_facenameComboBox->Show(FALSE);
    for (i = 0; i < (int) GetFacenames().GetCount(); i++)
    {
        wxString str(GetFacenames()[i]);
        m_facenameComboBox->Append(str);
    }
    m_facenameComboBox->SetSelection(0);
    m_facenameComboBox->Show(TRUE);

}

// The user has selected a new point size
void pmTextFolderView::OnPointSize(wxCommandEvent& event)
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

            ((pmTextFolderDocument*) GetDocument())->SetPointSize(pointSize);
            GetDocument()->SetModified(TRUE);
            GetDocument()->GetProject()->SetModified(TRUE);
        }
    }
}

// The user has selected a new facename
void pmTextFolderView::OnFacename(wxCommandEvent& event)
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

            ((pmTextFolderDocument*) GetDocument())->SetFacename(str);

            GetDocument()->SetModified(TRUE);
            GetDocument()->GetProject()->SetModified(TRUE);

            // TODO: What about family? Hmm.
        }
    }
}

// Import, prompting for a file to import.
bool pmTextFolderView::Import(wxWindow* parent)
{
    wxString wildcard;

    wildcard = _T("Text files (*.txt)|*.txt|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import text file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) m_textCtrl;
        GetDocument()->SetModified(TRUE);
        return textCtrl->LoadFile(str);
    }

    return FALSE;
}

// Find the text control that has the focus,
// or the main text control if none.
wxTextCtrl* pmTextFolderView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pmViewContainerWindow* viewContainer = wxDynamicCast(m_window, pmViewContainerWindow);

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return m_textCtrl;
}

/*
 * pmTextFolderTemplate class
 *
 */

IMPLEMENT_CLASS(pmTextFolderTemplate, pmDocumentTemplate)

pmTextFolderTemplate::pmTextFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, TRUE)
{
}

