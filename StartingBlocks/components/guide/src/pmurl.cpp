/////////////////////////////////////////////////////////////////////////////
// Name:        pmurl.cpp
// Purpose:     URL note
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmurl.cpp,v 1.5 2007/11/07 08:01:14 anthemion Exp $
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

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

#include "guide/pmurl.h"

#include "bitmaps/browser_newwindow.xpm"

#ifdef __WXMSW__
#include <windows.h>
#include <wininet.h>
#endif

/*
 * pmURLDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmURLDocument, pmDocument)

pmURLDocument::pmURLDocument(const wxString& name, const wxString& descr):
	pmDocument(name)
{
    m_text = descr;
    m_url = wxEmptyString;
    SetIconName(wxT("url"));
}

pmURLDocument::~pmURLDocument()
{
}

// Clone the document
pmDocument* pmURLDocument::Clone()
{
    pmURLDocument* doc = new pmURLDocument(GetName());
    doc->CopyObject(* this);

    doc->m_text = m_text;
    doc->m_url = m_url;
    doc->m_faceName = m_faceName;
    doc->m_pointSize = m_pointSize;
    doc->m_family = m_family;
    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
    }
    return doc;
}

// Init the document
bool pmURLDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), wxT("Project cannot be NULL in CreateNewDocument"));

    wxString filename = GetProject()->GenerateDocumentFilename(wxT("url"), wxT("prl"));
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
bool pmURLDocument::RemoveFile()
{
    if (GetOwnsFile() && !GetFilename().IsEmpty())
        GetProject()->AppendToDeleteList(GetFullPath());
    return TRUE;
}

// Save document to file, if necessary.
bool pmURLDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // wxASSERT_MSG( m_filename != wxEmptyString, "Filename cannot be empty in Save");

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return TRUE;

    if (GetFilename().IsEmpty())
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
    SetModified(false);
    SetLoaded(false);

    return true;
}

// Save document to file, if necessary.
bool pmURLDocument::DoSave(const wxString& filename)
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
            wxDataOutputStream dataStream(* stream);
            
            success = TRUE;
            
#if wxUSE_UNICODE
            pmWriteAttributeValue(wxVariant(wxT("utf8"), wxT("encoding")), dataStream);
#endif
            pmWriteAttributeValue(wxVariant(m_text, wxT("text")), dataStream);
            pmWriteAttributeValue(wxVariant(GetTypeName(), wxT("type")), dataStream);
            pmWriteAttributeValue(wxVariant(m_faceName, wxT("facename")), dataStream);
            pmWriteAttributeValue(wxVariant((long) m_pointSize, wxT("pointsize")), dataStream);
            pmWriteAttributeValue(wxVariant((long) m_family, wxT("family")), dataStream);
            pmWriteAttributeValue(wxVariant(m_url, wxT("url")), dataStream);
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

    return true;
}

// Load document from file, if necessary.
bool pmURLDocument::Load()
{
    // wxASSERT_MSG( m_filename != wxEmptyString, "Filename cannot be empty in Load");

    if (m_filename.IsEmpty())
    {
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
            else if (name == wxT("facename"))
                m_faceName = attr.GetString();
            else if (name == wxT("url"))
                m_url = attr.GetString();
            else if (name == wxT("family"))
                m_family = attr.GetLong();
            else if (name == wxT("pointsize"))
                m_pointSize = attr.GetLong();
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

long pmURLDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pmSEARCH_CASE_INSENS)
        target.MakeLower();

    // First search the URL
    wxString urlText(m_url);
    if (flags & pmSEARCH_CASE_INSENS)
        urlText.MakeLower();

    int ret = urlText.Find(target);
    if (ret != -1)
        return (long) ret;

    // Then search description
    if (!m_filename.IsEmpty() && !IsLoaded())
    {
        Load(); // New method: use filename instead of inline text
    }

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pmSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    ret = toSearch.Find(target); // -1 or index in string

    if (!m_filename.IsEmpty())
    {
        m_text = wxEmptyString; // Only get rid of text if using new method (with filename)
        SetLoaded(FALSE);
    }

    return (long) ret;
}

// Generate the heading using the note name
bool pmURLDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
    return pmDocument::GenerateHTMLHeading(stream);
}

bool pmURLDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    if (!m_filename.IsEmpty() && !IsLoaded())
        Load();

    GenerateHTMLHeading(stream);

    stream << wxT("<a href=\"") << m_url << wxT("\" target=\"_new\">");
    stream << m_url << wxT("</a>\n");
    if (!m_text.IsEmpty())
    {
        stream << wxT("<br>\n");
        pmOutputTextAsHTML(stream, m_text);
    }
    stream << wxT("<P>\n");

    if (!m_filename.IsEmpty() && !GetView())
    {
        SetLoaded(FALSE);
        m_text = wxEmptyString;
    }

    return TRUE;
}


/*
 * pmURLView represents a URL note view
 */

IMPLEMENT_DYNAMIC_CLASS(pmURLView, pmView)

BEGIN_EVENT_TABLE(pmURLView, pmView)
    EVT_BUTTON(pmID_URL_GO_BUTTON, pmURLView::OnGo)
    EVT_TEXT_ENTER(pmID_URL_CTRL, pmURLView::OnGo)
    EVT_UPDATE_UI(pmID_URL_GO_BUTTON, pmURLView::OnUpdateGo)
END_EVENT_TABLE()

pmURLView::pmURLView():
  pmView(wxT("Notes"))
{
    m_urlPanel = NULL;
}

pmURLView::~pmURLView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmURLView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pmURLDocument* doc = (pmURLDocument*) GetDocument();

    doc->Load();

    TransferDataToView(doc);

    doc->SetModified(FALSE);

    m_window->Show(TRUE);
    m_urlPanel->GetDescriptionTextCtrl()->SetFocus();

    m_urlPanel->DoPanelLayout();

    return TRUE ;
}

// Deactivate the view
bool pmURLView::Deactivate(bool hideWindows)
{
    pmURLDocument* doc = (pmURLDocument*) GetDocument();

    if (doc->IsModified())
    {
        doc->Save();
        doc->SetModified(FALSE);
    }

    if (hideWindows)
        m_window->Show(FALSE);

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmURLView::TransferDataToDocument(pmDocument* doc)
{
    return m_urlPanel->TransferDataToDocument(doc);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmURLView::TransferDataToView(pmDocument* doc)
{
    return m_urlPanel->TransferDataToView(doc);
}

// Create the necessary windows for this view
bool pmURLView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pmURLView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_urlPanel = new pmURLPanel(m_window, -1);
    m_urlPanel->CreateWindows();

    viewContainer->SetContainerClientWindow(m_urlPanel);
    viewContainer->SetView(this);

    m_urlPanel->SetView(this);

    return TRUE;
}

// Destroy the windows for this view
bool pmURLView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_urlPanel = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmURLView::SetFocus()
{
    m_urlPanel->GetURLTextCtrl()->SetFocus();
    return TRUE;
}

//// Called when the view's appearance has been changed and needs refreshing
void pmURLView::RefreshAppearance()
{
    pmView::RefreshAppearance();
    wxTextCtrl* textCtrl = m_urlPanel->GetDescriptionTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

// Initialize the content-specific toolbar
void pmURLView::InitToolBar(wxBestToolBar* toolBar)
{
}

// The user has pressed the go (world image) button
void pmURLView::OnGo(wxCommandEvent& event)
{
    if (m_urlPanel->GetURLTextCtrl() && (m_urlPanel->GetURLTextCtrl()->GetValue() != wxEmptyString))
    {
        wxString url(m_urlPanel->GetURLTextCtrl()->GetValue());
        if (url.Find(wxT("://")) == -1 &&
            url.Find(wxT("file:")) == -1 &&
            url.Find(wxT("ftp:")) == -1)
            url = wxT("http://") + url;
        
        pmGetProjectManager().ViewHTMLFile(url);
    }
}

void pmURLView::OnUpdateGo(wxUpdateUIEvent& event)
{
    if (m_urlPanel->GetURLTextCtrl() && (m_urlPanel->GetURLTextCtrl()->GetValue() != wxEmptyString))
        event.Enable( TRUE );
    else
        event.Enable( FALSE );
}

/*
 * pmURLDescriptionTextCtrl
 */

IMPLEMENT_CLASS(pmURLDescriptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmURLDescriptionTextCtrl, wxTextCtrl)
    EVT_CHAR(pmURLDescriptionTextCtrl::OnChar)
    EVT_TEXT(pmID_NOTES_WINDOW, pmURLDescriptionTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pmURLDescriptionTextCtrl::pmURLDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

void pmURLDescriptionTextCtrl::OnChar(wxKeyEvent& event)
{
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
    {
        parent->GetView()->GetDocument()->SetModified(true);
        if (m_filename.IsEmpty()) // Old method: modifies project
            parent->GetView()->GetDocument()->GetProject()->SetModified(TRUE);
    }

    event.Skip();
}

void pmURLDescriptionTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
    if (parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(TRUE);
    event.Skip();
}

/*
 * pmURLTextCtrl
 */

IMPLEMENT_CLASS(pmURLTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmURLTextCtrl, wxTextCtrl)
    EVT_CHAR(pmURLTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pmURLTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pmURLTextCtrl::pmURLTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void pmURLTextCtrl::OnChar(wxKeyEvent& event)
{
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
    {
        parent->GetView()->GetDocument()->SetModified(TRUE);
        parent->GetView()->GetDocument()->GetProject()->SetModified(TRUE);
    }

    event.Skip();
}

void pmURLTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(TRUE);
    }
    event.Skip();
}

/*
 * pmURLPanel: a container for the URL and description
 */

IMPLEMENT_CLASS(pmURLPanel, wxPanel)

BEGIN_EVENT_TABLE(pmURLPanel, wxPanel)
    EVT_SIZE(pmURLPanel::OnSize)
END_EVENT_TABLE()

pmURLPanel::pmURLPanel(wxWindow* parent, wxWindowID id):
    wxPanel(parent, id, wxPoint(0, 0), wxDefaultSize, wxCLIP_CHILDREN|wxTAB_TRAVERSAL)
{
    m_view = (pmURLView*) NULL;
    m_urlTextCtrl = (pmURLTextCtrl*) NULL;
    m_descriptionTextCtrl = (pmURLDescriptionTextCtrl*) NULL;
    m_urlLabel = (wxStaticText*) NULL;
    m_descriptionLabel = (wxStaticText*) NULL;

}

// Create the necessary windows for this view
bool pmURLPanel::CreateWindows()
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));

    m_urlLabel = new wxStaticText(this, wxID_STATIC, _("Web address:"));
    m_urlTextCtrl = new pmURLTextCtrl(this, pmID_URL_CTRL, wxEmptyString, wxPoint(-10, -10), wxDefaultSize,
       wxTE_PROCESS_ENTER);
    m_urlTextCtrl->SetHelpText(_("Enter your URL here."));

    wxBitmap goBitmap(browser_newwindow_xpm);
    m_goButton = new wxBitmapButton(this, pmID_URL_GO_BUTTON, goBitmap);
    m_goButton->SetHelpText(_("Click to show this address in your default web browser."));

    m_descriptionLabel = new wxStaticText(this, wxID_STATIC, _("Description:"));
    m_descriptionTextCtrl = new pmURLDescriptionTextCtrl(this, pmID_NOTES_WINDOW, wxEmptyString, wxPoint(-10, -10), wxSize(0, 0),
       wxTE_MULTILINE);
    m_descriptionTextCtrl->SetHelpText(_("Type a description of the URL here."));

#if 0 // ndef __WXMAC__
    m_urlTextCtrl->SetBackgroundColour(wxColour(255, 255, 0));
#endif

    wxFont urlFont(m_urlTextCtrl->GetFont());
    if (urlFont.Ok())
    {
        urlFont.SetWeight(wxFONTWEIGHT_BOLD);
        m_urlTextCtrl->SetFont(urlFont);
    }

    if (1) // wxGetApp().UsingTooltips())
    {
        m_urlTextCtrl->SetToolTip(m_urlTextCtrl->GetHelpText());
        m_goButton->SetToolTip(m_goButton->GetHelpText());
        m_descriptionTextCtrl->SetToolTip(m_descriptionTextCtrl->GetHelpText());
    }

    pmURLPanel* item1 = this;

    wxBoxSizer* item2 = new wxBoxSizer(wxVERTICAL);
    item1->SetSizer(item2);
    item1->SetAutoLayout(TRUE);
    item2->Add(m_urlLabel, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);
    wxBoxSizer* item4 = new wxBoxSizer(wxHORIZONTAL);
    item2->Add(item4, 0, wxGROW, 5);
    item4->Add(m_urlTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item4->Add(m_goButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item2->Add(m_descriptionLabel, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);
    item2->Add(m_descriptionTextCtrl, 1, wxGROW|wxALL, 5);

    return TRUE;
}

void pmURLPanel::OnSize(wxSizeEvent& event)
{
    event.Skip();
#if 0
    wxSize sz = GetClientSize();

    if (m_view && GetURLTextCtrl() && GetDescriptionTextCtrl())
    {
        // Calculate a suitable height for the header control, based on the
        // system font.
        wxClientDC dc(this);

        wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
        dc.SetFont(font);

        wxString text(wxT("X"));

        long w, h;
        dc.GetTextExtent(text, & w, & h);

        int margin = 2;

        int x = margin;
        int y = 2*margin;
        int labelHeight = h ;

        int urlHeight = int(h * 1.8) ;
        int urlWidth = sz.x - 2*margin;

        int goButtonWidth, goButtonHeight;
        GetGoButton()->GetSize(& goButtonWidth, & goButtonHeight);

        GetURLLabel()->SetSize(x, y, urlWidth, labelHeight);

        y += labelHeight + margin;

        urlWidth -= (goButtonWidth + margin);
        int goButtonX = x + urlWidth + margin;
        int goButtonY = y + (urlHeight/2) - (goButtonHeight/2);

        GetURLTextCtrl()->SetSize(x, y, urlWidth, urlHeight);

        GetGoButton()->SetSize(goButtonX, goButtonY, goButtonWidth, goButtonHeight);

        y += urlHeight + 2*margin;

        GetDescriptionLabel()->SetSize(x, y, urlWidth, labelHeight);

        y += labelHeight + margin;

        int descriptionHeight = sz.y - y - 2* margin;
        int descriptionWidth = sz.x - 2*margin;

        GetDescriptionTextCtrl()->SetSize(x, y, descriptionWidth, descriptionHeight);
    }
#endif
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmURLPanel::TransferDataToDocument(pmDocument* doc)
{
    pmURLDescriptionTextCtrl* textCtrl = GetDescriptionTextCtrl();
    pmURLTextCtrl* urlCtrl = GetURLTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmURLDescriptionTextCtrl*) NULL), wxT("Description control not found"));
    wxASSERT_MSG( (urlCtrl != (pmURLTextCtrl*) NULL), wxT("URL control not found"));

    pmURLDocument* urlDoc = (pmURLDocument*) doc;
    urlDoc->SetText(textCtrl->GetValue());
    urlDoc->SetURL(urlCtrl->GetValue());
    urlDoc->SetLoaded(TRUE);

    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmURLPanel::TransferDataToView(pmDocument* doc)
{
    pmURLDescriptionTextCtrl* textCtrl = GetDescriptionTextCtrl();
    pmURLTextCtrl* urlCtrl = GetURLTextCtrl();

    wxASSERT_MSG( (textCtrl != (pmURLDescriptionTextCtrl*) NULL), wxT("Description control not found"));
    wxASSERT_MSG( (urlCtrl != (pmURLTextCtrl*) NULL), wxT("URL control not found"));

    pmURLDocument* urlDoc = (pmURLDocument*) doc;

    if (urlDoc->IsLoaded())
        textCtrl->SetValue(urlDoc->GetText());
    else
    {
        wxASSERT_MSG(FALSE, wxT("Trying to transfer data when not loaded"));
    }
    textCtrl->SetInsertionPoint(0);
    urlCtrl->SetValue(urlDoc->GetURL());
    urlCtrl->SetInsertionPoint(0);

    return TRUE;
}

/// Can be overridden to force layout
void pmURLPanel::DoPanelLayout()
{
}

/*
 * pmURLNoteTemplate class
 *
 */

IMPLEMENT_CLASS(pmURLNoteTemplate, pmDocumentTemplate)

pmURLNoteTemplate::pmURLNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, TRUE)
{
}

bool pmURLNoteTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            // For efficiency (getting text can take a LONG time),
            // we assume we can paste it, but can return false
            // from PasteNewFromClipboard and the search should continue.
            canPaste = TRUE;
#if 0
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            if (IsTextURL(text))
                canPaste = TRUE;
#endif
        }
        wxTheClipboard->Close();
    }

    return canPaste;
}

pmDocument* pmURLNoteTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            wxTheClipboard->Close();

            if (IsTextURL(text))
            {
                wxString str(text);
                str.Trim(FALSE);
                str.Trim(TRUE);
                str = str.BeforeFirst('\n');
                str = str.BeforeFirst('\r');

                wxString title(str);
                wxString description(wxEmptyString);

#ifdef __WXMSW__
                pmGetWebPageInfo(str, title, description);
#endif

                doc = CreateDocument();
                doc->SetName(title);
                ((pmURLDocument*)doc)->SetText(description);
                ((pmURLDocument*)doc)->SetURL(str);
            }
        }
        else
            wxTheClipboard->Close();

    }
    return doc;
}

// Count the number of occurrences of ch in the string.
static int pmCountOccurrences(const wxString& str, char ch)
{
    int idx = 0;
    int i = -1;
    wxString s(str);
    do
    {
        s = s.Mid(idx + 1);
        idx = s.Find(ch);
        i ++;
    } while (idx != -1);
    return i;
}

// Determine if the given text is a URL or not (for pasting new note)
bool pmURLNoteTemplate::IsTextURL(const wxString& url) const
{
    // URL is unlikely to have more than 2 lines
    if (pmCountOccurrences(url, '\n') > 2)
        return FALSE;
    // URL is unlikely to be more than 150 characters in length
    if (url.Length() > 150)
        return FALSE;

    wxString url2(url);
    url2.Trim(FALSE); // Trim space from the front
    if (pmStartsWith(url2, wxT("http://")) ||
        pmStartsWith(url2, wxT("https://")) ||
        pmStartsWith(url2, wxT("ftp://")) ||
        pmStartsWith(url2, wxT("www.")) ||
        pmStartsWith(url2, wxT("file://"))
        )
        return TRUE;

    if (url2.Contains(wxT("\\")))
        return TRUE;

    return FALSE;
}

