/////////////////////////////////////////////////////////////////////////////
// Name:        pmtextnote.cpp
// Purpose:     Text note document and view
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmtextnote.cpp,v 1.5 2007/11/07 08:01:14 anthemion Exp $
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
#include "wx/file.h"
#include "wx/variant.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmtextnote.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

/*
 * pmTextNoteDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmTextNoteDocument, pmDocument)

pmTextNoteDocument::pmTextNoteDocument(const wxString& name):
	pmDocument(name)
{
    m_text = wxEmptyString;
    m_faceName = wxT("Arial");
    m_family = wxSWISS;
    m_pointSize = 10;
    m_insertionPoint = 0;
    SetTypeName(wxT("text-document"));
    SetIconName(wxT("text"));
}

pmTextNoteDocument::~pmTextNoteDocument()
{
}

/// Clone the document.
pmDocument* pmTextNoteDocument::Clone()
{
    if (!IsLoaded())
        Load();

    pmTextNoteDocument* newDoc = new pmTextNoteDocument(GetName());
    newDoc->CopyObject(* this);


    newDoc->m_text = m_text;
    newDoc->m_faceName = m_faceName;
    newDoc->m_pointSize = m_pointSize;
    newDoc->m_family = m_family;
    newDoc->m_insertionPoint = m_insertionPoint;

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
    }
    return newDoc;
}

// Init the document
bool pmTextNoteDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    wxString filename = GetProject()->GenerateDocumentFilename(_T("doc-"), _T("txt"));
    SetFilename(filename);
    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(true);
    GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());

    // Save the empty file to mark the fact we've allocated ourselves
    // this filename
    SetModified(true);

    SetLoaded(true);

    // If we copied the original source file, we don't need
    // to save it.
    if (!CopyOriginalFile())
    {
        Save();
    }

    return true;
}

// Remove the file from disk
bool pmTextNoteDocument::RemoveFile()
{
    if (GetOwnsFile())
        GetProject()->AppendToDeleteList(GetFullPath());
    return true;
}

// Save document to file, if necessary.
bool pmTextNoteDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return true;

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
    SetModified(false);
    SetLoaded(false);

    return true;
}

// Save document to file
bool pmTextNoteDocument::DoSave(const wxString& filename)
{
    if (pmIsReadOnly(filename))
        pmNotifyReadOnly(GetProject(), filename);

    if (pmIsReadOnly(filename))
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
        wxFile* file = NULL;
        if (!pmSafelyCreateFile(& file, tempFilename))
        {
            wxLogError(wxString::Format(_("Could not save %s (%s)."), tempFilename.c_str(), m_name.c_str()));
            return false;
        }

        file->Write(m_text);
        delete file;
    
        success = true;
    }

    if (success)
    {
        if (!pmSafelyCopyFile(tempFilename, filename, wxEmptyString, false /* no backup */))
        {
            wxLogError(wxString::Format(_("Could not save %s (%s)."), filename.c_str(), m_name.c_str()));
            return false;
        }
    }
    else
        return false;

    return true;
}


// Load document from file, if necessary.
bool pmTextNoteDocument::Load()
{
    wxASSERT_MSG( m_filename != wxEmptyString, _T("Filename cannot be empty in Load"));

    wxString filename(GetFullPath());

    if (!wxFileExists(filename))
    {
        m_text = wxEmptyString;
        return true;
    }

    /// Read the text from a file to a string
    if (!pmReadText(filename, m_text, wxEmptyString /* assume UTF-8, but try ISO-8859-1 etc. */, pmREAD_TEXT_TRY_ENCODINGS_SILENTLY))
    {
        SetModified(false);
        SetLoaded(false);
        return false;
    }

#if 0
    wxFile file(filename, wxFile::read);
    if (!file.IsOpened())
        return false;

    char* buf = new char[file.Length() + 1];
    file.Read(buf, file.Length());
    buf[file.Length()] = 0;

#if wxUSE_UNICODE
    wxCSConv conv(wxT("utf-8"));
    m_text = wxString(buf, conv);
#else
    //wxCSConv conv(wxT("utf-8"));
    // m_text = wxString(conv.cMB2WC(buf), *wxConvCurrent);
    m_text = wxString::FromAscii(buf);
#endif

    delete[] buf;
#endif
    
    SetModified(false);
    SetLoaded(true);

    return true;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pmTextNoteDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(m_faceName, wxT("facename")));
    attributes.Add(wxVariant((long) m_pointSize, wxT("pointsize")));
    attributes.Add(wxVariant((long) m_family, wxT("family")));
    attributes.Add(wxVariant((long) m_insertionPoint, wxT("insertionpoint")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pmTextNoteDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pmDocument::RecogniseAttribute(attribute))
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
    else if (name == wxT("insertionpoint"))
    {
        m_insertionPoint = attribute.GetLong();
        return true;
    }

    return false;
}

long pmTextNoteDocument::SearchContent(const wxString& str, long searchFrom, int flags)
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
        SetLoaded(false);
    }

    return (long) ret;
}

wxString pmTextNoteDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    // m_text = wxEmptyString; ??

    return content;
}

bool pmTextNoteDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);

    if (!IsLoaded())
        Load(); // m_text now valid

    pmOutputTextAsHTML(stream, m_text);

    if (!GetView())
    {
        SetLoaded(false);
        m_text = wxEmptyString;
    }

    return true;
}

/*
 * pmTextNoteView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pmTextNoteView, pmView)

BEGIN_EVENT_TABLE(pmTextNoteView, pmView)
    EVT_COMBOBOX(pmID_NOTES_POINT_SIZE_COMBOBOX, pmTextNoteView::OnPointSize)
    EVT_COMBOBOX(pmID_NOTES_FACENAME_COMBOBOX, pmTextNoteView::OnFacename)
/*
    EVT_MENU(wxID_CUT, pmTextNoteView::OnCut)
    EVT_MENU(wxID_COPY, pmTextNoteView::OnCopy)
    EVT_MENU(wxID_PASTE, pmTextNoteView::OnPaste)

    EVT_UPDATE_UI(wxID_CUT, pmTextNoteView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, pmTextNoteView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, pmTextNoteView::OnUpdatePaste)
*/
END_EVENT_TABLE()

pmTextNoteView::pmTextNoteView():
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

pmTextNoteView::~pmTextNoteView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmTextNoteView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = wxDynamicCast(m_window, pmViewContainerWindow);
    containerWindow->Show(true);
    containerWindow->ShowHeader(GetDocument()->GetName());

#if 0
    bool show = false;
    pmGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);
    m_toolBar->Show(show);
#endif

    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();
//    textCtrl->SetValue(wxEmptyString);

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));

    pmTextNoteDocument* doc = (pmTextNoteDocument*) GetDocument();

    bool justLoaded = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        doc->Load();
    }

#if 0
    if (m_pointSizeComboBox)
    {
//        m_pointSizeComboBox->Show(false);
        m_pointSizeComboBox->SetSelection(doc->GetPointSize() - 1);
        m_pointSizeComboBox->Refresh();
    }
    if (m_facenameComboBox)
    {
//        m_facenameComboBox->Show(false);

        int selIndex = m_facenameComboBox->FindString(doc->GetFacename());
        if (selIndex != wxNOT_FOUND)
        {
            m_facenameComboBox->SetSelection(selIndex);
        }
        m_facenameComboBox->Refresh();
    }

    textCtrl->SetFont(wxFont(doc->GetPointSize(), doc->GetFamily(), wxNORMAL, wxNORMAL,
        false, doc->GetFacename()));
#endif

    TransferDataToView(doc);

    if (justLoaded)
        doc->SetModified(false);

//    textCtrl->SetFocus();

//    textCtrl->Show(true);
    textCtrl->Refresh();

    return true ;
}

// Deactivate the view
bool pmTextNoteView::Deactivate(bool hideWindows)
{
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pmTextNoteDocument* doc = (pmTextNoteDocument*) GetDocument();

    doc->SetInsertionPoint(textCtrl->GetInsertionPoint());

    // Important: doesn't have to be marked as loaded for it to need to be saved.
    if (doc->IsModified() /* && doc->IsLoaded() */)
    {
        doc->Save();
        doc->SetModified(false);
    }

    /// No callback will be called
#if 0 // def __WXDEBUG__
    textCtrl->SetValue(wxEmptyString);
#else
    textCtrl->ChangeValue(wxEmptyString);
#endif

    if (hideWindows)
    {
        GetWindow()->Show(false);
//        textCtrl->Show(false);
//        m_toolBar->Show(false);
    }

    return true;
}

//// Called when the view's appearance has been changed and needs refreshing
void pmTextNoteView::RefreshAppearance()
{
    pmView::RefreshAppearance();
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmTextNoteView::TransferDataToDocument(pmDocument* doc)
{
    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Deactivate"));

    pmTextNoteDocument* textDoc = (pmTextNoteDocument*) doc;
    textDoc->SetText(textCtrl->GetValue());
    textDoc->SetLoaded(true);

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmTextNoteView::TransferDataToView(pmDocument* doc)
{
    wxASSERT( doc->IsLoaded() );

    if (!doc->IsLoaded())
        doc->Load();

    pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) GetTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmTextNoteCtrl*) NULL), _T("Content window not found in Activate"));

    pmTextNoteDocument* textDoc = (pmTextNoteDocument*) doc;

#if 0 // def __WXDEBUG__
    textCtrl->SetValue(textDoc->GetText());
#else
    textCtrl->ChangeValue(textDoc->GetText());
#endif
    textCtrl->SetInsertionPoint(textDoc->GetInsertionPoint());

    return true;
}

// Create the necessary windows for this view
bool pmTextNoteView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmTextNoteView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pmTextNoteView"));

//    container->ShowHeader(GetDocument()->GetName());

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxPoint(-10, -10), wxSize(6, 6),
        wxCLIP_CHILDREN|wxNO_BORDER);
//    wxBORDER_NONE);

    m_window = viewContainer;
    m_window->Show(false);
    viewContainer->SetView(this);

#if 0
    m_toolBar = new wxBestToolBar(viewContainer, pmID_NOTES_TOOLBAR, wxDefaultPosition, wxSize(-1, 25),
         wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL|wxTB_NODIVIDER);
    InitToolBar(m_toolBar);

    bool show = true;
    pmGetProjectManager().GetConfigValue(wxT("ShowDocToolBar"), show);

    m_toolBar->Show(show);
#endif

    m_textCtrl = new pmTextNoteCtrl(viewContainer, pmID_NOTES_WINDOW, wxEmptyString, wxDefaultPosition, wxSize(100, 100),
//       wxTE_MULTILINE|wxNO_BORDER);
       wxTE_MULTILINE|wxTE_RICH2);
    m_textCtrl->SetHelpText(_("Type text into this control."));
    viewContainer->SetContainerClientWindow(m_textCtrl);

    return true;
}

// Destroy the windows for this view
bool pmTextNoteView::DestroyWindows(pmContainerWindow* container)
{
//    container->HideHeader();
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
bool pmTextNoteView::SetFocus()
{
    if (m_textCtrl)
        m_textCtrl->SetFocus();
    return true;
}

// Initialize the content-specific toolbar
void pmTextNoteView::InitToolBar(wxBestToolBar* toolBar)
{
    // Create a combobox for point size
    int maxPointSize = 30;
//    wxString *pointSizes = new wxString[maxPointSize];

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

    m_facenameComboBox->Show(false);
    for (i = 0; i < (int) GetFacenames().GetCount(); i++)
    {
        wxString str(GetFacenames()[i]);
        m_facenameComboBox->Append(str);
    }
    m_facenameComboBox->SetSelection(0);
    m_facenameComboBox->Show(true);

}

// The user has selected a new point size
void pmTextNoteView::OnPointSize(wxCommandEvent& event)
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

            ((pmTextNoteDocument*) GetDocument())->SetPointSize(pointSize);
            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetModified(true);
        }
    }
}

// The user has selected a new facename
void pmTextNoteView::OnFacename(wxCommandEvent& event)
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

            ((pmTextNoteDocument*) GetDocument())->SetFacename(str);

            GetDocument()->SetModified(true);
            GetDocument()->GetProject()->SetModified(true);

            // TODO: What about family? Hmm.
        }
    }
}

/*
void pmTextNoteView::OnCut(wxCommandEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    if (textCtrl && textCtrl->CanCut())
    {
        textCtrl->Cut();
    }
}

void pmTextNoteView::OnCopy(wxCommandEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    if (textCtrl && textCtrl->CanCopy())
    {
        textCtrl->Copy();
    }
}

void pmTextNoteView::OnPaste(wxCommandEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    if (textCtrl && textCtrl->CanPaste())
    {
        textCtrl->Paste();
        GetDocument()->SetModified(true);
    }
}

void pmTextNoteView::OnUpdateCut(wxUpdateUIEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    event.Enable( (textCtrl != (wxTextCtrl*) NULL) && textCtrl->CanCut() );
}

void pmTextNoteView::OnUpdateCopy(wxUpdateUIEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    event.Enable( (textCtrl != (wxTextCtrl*) NULL) && textCtrl->CanCopy() );
}

void pmTextNoteView::OnUpdatePaste(wxUpdateUIEvent& event)
{
    wxTextCtrl* textCtrl = GetFocusTextCtrl();

    event.Enable( (textCtrl != (wxTextCtrl*) NULL) && textCtrl->CanPaste() );
}
*/

// Import, prompting for a file to import.
bool pmTextNoteView::Import(wxWindow* parent)
{
    wxString wildcard;

    wildcard = _T("Text files (*.txt)|*.txt|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import text file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        pmTextNoteCtrl* textCtrl = (pmTextNoteCtrl*) m_textCtrl;
        GetDocument()->SetModified(true);
        return textCtrl->LoadFile(str);
    }

    return false;
}

// Find the text control that has the focus,
// or the main text control if none.
wxTextCtrl* pmTextNoteView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pmViewContainerWindow* viewContainer = wxDynamicCast(m_window, pmViewContainerWindow);

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return m_textCtrl;
}

/*
 * pmTextNoteCtrl
 */

IMPLEMENT_CLASS(pmTextNoteCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmTextNoteCtrl, wxTextCtrl)
    EVT_CHAR(pmTextNoteCtrl::OnChar)
    EVT_MENU(wxID_CUT, pmTextNoteCtrl::OnCut)
    EVT_MENU(wxID_PASTE, pmTextNoteCtrl::OnPaste)
    EVT_TEXT(-1, pmTextNoteCtrl::OnTextUpdated)
END_EVENT_TABLE()

pmTextNoteCtrl::pmTextNoteCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

static pmViewContainerWindow* pmGetContainerWindow(wxWindow* win)
{
    while (win && !win->IsKindOf(CLASSINFO(pmViewContainerWindow)))
        win = win->GetParent();
    return wxDynamicCast(win, pmViewContainerWindow);
}

void pmTextNoteCtrl::OnChar(wxKeyEvent& event)
{
    pmViewContainerWindow* parent = wxDynamicCast(pmGetContainerWindow(this), pmViewContainerWindow) ;
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);

    event.Skip();
}

void pmTextNoteCtrl::OnPaste(wxCommandEvent& event)
{
    pmViewContainerWindow* parent = wxDynamicCast(pmGetContainerWindow(this), pmViewContainerWindow) ;
    if (parent && CanPaste())
    {
        Paste();
        parent->GetView()->GetDocument()->SetModified(true);
    }
}

void pmTextNoteCtrl::OnCut(wxCommandEvent& event)
{
    pmViewContainerWindow* parent = wxDynamicCast(pmGetContainerWindow(this), pmViewContainerWindow) ;
    if (parent && CanCut())
    {
        Cut();
        parent->GetView()->GetDocument()->SetModified(true);
    }
}

void pmTextNoteCtrl::OnTextUpdated(wxCommandEvent& event)
{
    pmViewContainerWindow* parent = wxDynamicCast(pmGetContainerWindow(this), pmViewContainerWindow) ;
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);
    event.Skip();
}

/*
 * pmTextNoteTemplate class
 *
 */

IMPLEMENT_CLASS(pmTextNoteTemplate, pmDocumentTemplate)

pmTextNoteTemplate::pmTextNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pmTextNoteTemplate::CanPasteNewFromClipboard()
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

pmDocument* pmTextNoteTemplate::PasteNewFromClipboard()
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
            ((pmTextNoteDocument*)doc)->SetText(text);

        }
        wxTheClipboard->Close();
    }
    return doc;
}

#if 0

/*
 * pmTextPanel: a container for the text control.
 * For some reason, this works around a problem under Windows whereby
 * moving the splitter sash causes the text control borders
 * and scrollbar not to be refreshed.
 */

BEGIN_EVENT_TABLE(pmTextPanel, wxPanel)
    EVT_SIZE(pmTextPanel::OnSize)
    EVT_ERASE_BACKGROUND(pmTextPanel::OnEraseBackground)
END_EVENT_TABLE()

pmTextPanel::pmTextPanel(wxWindow* parent, wxWindowID id):
    wxPanel(parent, id, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN|wxTAB_TRAVERSAL)
{
    m_view = (pmTextNoteView*) NULL;
}

void pmTextPanel::OnSize(wxSize& event)
{
    wxSize sz = GetClientSize();
    if (m_view && m_view->GetTextCtrl())
    {
        m_view->GetTextCtrl()->SetSize(0, 0, sz.x, sz.y);
    }
}

void pmTextPanel::OnEraseBackground(wxEraseEvent& event)
{
}
#endif
