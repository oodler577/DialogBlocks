/////////////////////////////////////////////////////////////////////////////
// Name:        pxurl.cpp
// Purpose:     URL note
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxurl.cpp,v 1.5 2007/11/07 08:01:14 anthemion Exp $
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
#include <wx/textfile.h>
#include <wx/variant.h>

#include "datautils/datautils.h"
#include "uiutils/uiutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

#include "pixie/pxurl.h"

#include "pixie/bitmaps/browser_newwindow.xpm"

#ifdef __WXMSW__
#include <windows.h>
#include <wininet.h>
#endif

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

/*
 * pxURLDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxURLDocument, pxDocument)

pxURLDocument::pxURLDocument(const wxString& name, const wxString& descr):
	pxDocument(name)
{
    m_text = descr;
    m_url = wxEmptyString;
    SetIconName(wxT("url"));
    SetDefaultExtension(wxT("prl"));
}

pxURLDocument::~pxURLDocument()
{
}

// Clone the document
pxDocument* pxURLDocument::Clone(pxProject* project)
{
    pxURLDocument* doc = new pxURLDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->m_text = m_text;
    doc->m_url = m_url;
    doc->m_faceName = m_faceName;
    doc->m_pointSize = m_pointSize;
    doc->m_family = m_family;
    // If we're dragging we don't wish to change the filename.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        doc->m_filename = m_filename;
    }
    return doc;
}

// Save to stream
bool pxURLDocument::SaveStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);

    if (!dataStream.IsOk())
        return false;
    
    pxWriteAttributeValue(wxVariant(wxT("utf8"), wxT("encoding")), dataStream);
    pxWriteAttributeValue(wxVariant(m_text, wxT("text")), dataStream);
    pxWriteAttributeValue(wxVariant(GetTypeName(), wxT("type")), dataStream);
    pxWriteAttributeValue(wxVariant(m_faceName, wxT("facename")), dataStream);
    pxWriteAttributeValue(wxVariant((long) m_pointSize, wxT("pointsize")), dataStream);
    pxWriteAttributeValue(wxVariant((long) m_family, wxT("family")), dataStream);
    pxWriteAttributeValue(wxVariant(m_url, wxT("url")), dataStream);
    pxWriteAttributeValue(wxVariant(DataUtilities::ArrayToString(m_tags), wxT("document-tags")), dataStream);
    pxWriteAttributeEnd(dataStream);

    return true;
}

// Unload the data from the document, to free up memory.
bool pxURLDocument::Unload()
{
    m_text = wxEmptyString;
    m_url = wxEmptyString;
    SetLoaded(false);

    return true;
}

// Load from stream
bool pxURLDocument::LoadStream(wxInputStream& stream)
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
            else if (name == wxT("document-tags"))
                 m_tags = DataUtilities::StringToArray(attr.GetString());
        }

        return true;
    }
    else
        return false;

    return true;
}

long pxURLDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pxSEARCH_CASE_INSENS)
        target.MakeLower();

    // First search the URL
    wxString urlText(m_url);
    if (flags & pxSEARCH_CASE_INSENS)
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

    if (flags & pxSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    ret = toSearch.Find(target); // -1 or index in string

    if (!m_filename.IsEmpty())
    {
        m_text = wxEmptyString; // Only get rid of text if using new method (with filename)
        SetLoaded(false);
    }

    return (long) ret;
}

// Generate the heading using the note name
bool pxURLDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
    return pxDocument::GenerateHTMLHeading(stream);
}

bool pxURLDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if (!m_filename.IsEmpty() && !IsLoaded())
        Load();

    GenerateHTMLHeading(stream);

    stream << wxT("<a href=\"") << m_url << wxT("\" target=\"_new\">");
    stream << m_url << wxT("</a>\n");
    if (!m_text.IsEmpty())
    {
        stream << wxT("<br>\n");
        pxOutputTextAsHTML(stream, m_text);
    }
    stream << wxT("<P>\n");

    if (!m_filename.IsEmpty() && !GetView())
    {
        SetLoaded(false);
        m_text = wxEmptyString;
    }

    return true;
}


/*
 * pxURLView represents a URL note view
 */

IMPLEMENT_DYNAMIC_CLASS(pxURLView, pxView)

BEGIN_EVENT_TABLE(pxURLView, pxView)
    EVT_BUTTON(pxID_URL_GO_BUTTON, pxURLView::OnGo)
    EVT_TEXT_ENTER(pxID_URL_CTRL, pxURLView::OnGo)
    EVT_UPDATE_UI(pxID_URL_GO_BUTTON, pxURLView::OnUpdateGo)
END_EVENT_TABLE()

pxURLView::pxURLView():
  pxView(wxT("Notes"))
{
    m_urlPanel = NULL;
}

pxURLView::~pxURLView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxURLView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

    pxURLDocument* doc = (pxURLDocument*) GetDocument();

    doc->Load();

    TransferDataToView(doc);

    DisplayTags(false /* don't refresh yet */);

    doc->SetModified(false);

    m_window->Show(true);
    m_urlPanel->GetDescriptionTextCtrl()->SetFocus();

    m_urlPanel->DoPanelLayout();

    return true ;
}

// Deactivate the view
bool pxURLView::Deactivate(int flags)
{
    return pxView::Deactivate(flags);
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxURLView::TransferDataToDocument(pxDocument* doc)
{
    return m_urlPanel->TransferDataToDocument(doc);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxURLView::TransferDataToView(pxDocument* doc)
{
    return m_urlPanel->TransferDataToView(doc);
}

// Create the necessary windows for this view
bool pxURLView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pxURLView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_urlPanel = new pxURLPanel(m_window, -1);
    m_urlPanel->CreateWindows();

    if (pxGetProjectManager().SupportsTags(NULL))
    {
        // There's no toolbar, so make sure there's a simulated tag button
        viewContainer->CreateHeader(pxHEADER_OPTION_SHOW_TAG_BUTTON);
    }

    viewContainer->SetContainerClientWindow(m_urlPanel);
    viewContainer->SetView(this);

    m_urlPanel->SetView(this);

    return true;
}

// Destroy the windows for this view
bool pxURLView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_urlPanel = NULL;
    return true;
}

// Set the focus to the main content window
bool pxURLView::SetFocus()
{
    m_urlPanel->GetURLTextCtrl()->SetFocus();
    return true;
}

//// Called when the view's appearance has been changed and needs refreshing
void pxURLView::RefreshAppearance()
{
    pxView::RefreshAppearance();
    wxTextCtrl* textCtrl = m_urlPanel->GetDescriptionTextCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

// Initialize the content-specific toolbar
void pxURLView::InitToolBar(wxToolBar* toolBar)
{
}

// The user has pressed the go (world image) button
void pxURLView::OnGo(wxCommandEvent& event)
{
    if (m_urlPanel->GetURLTextCtrl() && (m_urlPanel->GetURLTextCtrl()->GetValue() != wxEmptyString))
    {
        wxString url(m_urlPanel->GetURLTextCtrl()->GetValue());
        if (url.Find(wxT("://")) == -1 &&
            url.Find(wxT("file:")) == -1 &&
            url.Find(wxT("ftp:")) == -1)
            url = wxT("http://") + url;
        
        pxGetProjectManager().ViewHTMLFile(url);
    }
}

void pxURLView::OnUpdateGo(wxUpdateUIEvent& event)
{
    if (m_urlPanel->GetURLTextCtrl() && (m_urlPanel->GetURLTextCtrl()->GetValue() != wxEmptyString))
        event.Enable( true );
    else
        event.Enable( false );
}

/*
 * pxURLDescriptionTextCtrl
 */

IMPLEMENT_CLASS(pxURLDescriptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxURLDescriptionTextCtrl, wxTextCtrl)
    EVT_CHAR(pxURLDescriptionTextCtrl::OnChar)
    EVT_TEXT(pxID_NOTES_WINDOW, pxURLDescriptionTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxURLDescriptionTextCtrl::pxURLDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

void pxURLDescriptionTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);

    event.Skip();
}

void pxURLDescriptionTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    if (parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);
    event.Skip();
}

/*
 * pxURLTextCtrl
 */

IMPLEMENT_CLASS(pxURLTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxURLTextCtrl, wxTextCtrl)
    EVT_CHAR(pxURLTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pxURLTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxURLTextCtrl::pxURLTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void pxURLTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    if (parent && parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(true);

    event.Skip();
}

void pxURLTextCtrl::OnTextUpdated(wxCommandEvent& event)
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
 * pxURLPanel: a container for the URL and description
 */

IMPLEMENT_CLASS(pxURLPanel, wxPanel)

BEGIN_EVENT_TABLE(pxURLPanel, wxPanel)
    EVT_SIZE(pxURLPanel::OnSize)
END_EVENT_TABLE()

pxURLPanel::pxURLPanel(wxWindow* parent, wxWindowID id):
    wxPanel(parent, id, wxPoint(0, 0), wxDefaultSize, wxCLIP_CHILDREN|wxTAB_TRAVERSAL)
{
    m_view = (pxURLView*) NULL;
    m_urlTextCtrl = (pxURLTextCtrl*) NULL;
    m_descriptionTextCtrl = (pxURLDescriptionTextCtrl*) NULL;
    m_urlLabel = (wxStaticText*) NULL;
    m_descriptionLabel = (wxStaticText*) NULL;

}

// Create the necessary windows for this view
bool pxURLPanel::CreateWindows()
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));

    m_urlLabel = new wxStaticText(this, wxID_STATIC, _("Web address:"));
    m_urlTextCtrl = new pxURLTextCtrl(this, pxID_URL_CTRL, wxEmptyString, wxPoint(-10, -10), wxDefaultSize,
       wxTE_PROCESS_ENTER);
    m_urlTextCtrl->SetHelpText(_("Enter your URL here."));

    wxBitmap goBitmap(browser_newwindow_xpm);
    m_goButton = new wxBitmapButton(this, pxID_URL_GO_BUTTON, goBitmap);
    m_goButton->SetHelpText(_("Click to show this address in your default web browser."));

    m_descriptionLabel = new wxStaticText(this, wxID_STATIC, _("Description:"));
    m_descriptionTextCtrl = new pxURLDescriptionTextCtrl(this, pxID_NOTES_WINDOW, wxEmptyString, wxPoint(-10, -10), wxSize(0, 0),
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

    pxURLPanel* item1 = this;

    wxBoxSizer* item2 = new wxBoxSizer(wxVERTICAL);
    item1->SetSizer(item2);
    item1->SetAutoLayout(true);
    item2->Add(m_urlLabel, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);
    wxBoxSizer* item4 = new wxBoxSizer(wxHORIZONTAL);
    item2->Add(item4, 0, wxGROW, 5);
    item4->Add(m_urlTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item4->Add(m_goButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item2->Add(m_descriptionLabel, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);
    item2->Add(m_descriptionTextCtrl, 1, wxGROW|wxALL, 5);

    return true;
}

void pxURLPanel::OnSize(wxSizeEvent& event)
{
    event.Skip();
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxURLPanel::TransferDataToDocument(pxDocument* doc)
{
    pxURLDescriptionTextCtrl* textCtrl = GetDescriptionTextCtrl();
    pxURLTextCtrl* urlCtrl = GetURLTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxURLDescriptionTextCtrl*) NULL), wxT("Description control not found"));
    wxASSERT_MSG( (urlCtrl != (pxURLTextCtrl*) NULL), wxT("URL control not found"));

    pxURLDocument* urlDoc = (pxURLDocument*) doc;
    urlDoc->SetText(textCtrl->GetValue());
    urlDoc->SetURL(urlCtrl->GetValue());
    urlDoc->SetLoaded(true);

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxURLPanel::TransferDataToView(pxDocument* doc)
{
    pxURLDescriptionTextCtrl* textCtrl = GetDescriptionTextCtrl();
    pxURLTextCtrl* urlCtrl = GetURLTextCtrl();

    wxASSERT_MSG( (textCtrl != (pxURLDescriptionTextCtrl*) NULL), wxT("Description control not found"));
    wxASSERT_MSG( (urlCtrl != (pxURLTextCtrl*) NULL), wxT("URL control not found"));

    pxURLDocument* urlDoc = (pxURLDocument*) doc;

    if (urlDoc->IsLoaded())
        textCtrl->SetValue(urlDoc->GetText());
    else
    {
        wxASSERT_MSG(false, wxT("Trying to transfer data when not loaded"));
    }
    textCtrl->SetInsertionPoint(0);
    urlCtrl->SetValue(urlDoc->GetURL());
    urlCtrl->SetInsertionPoint(0);

    return true;
}

/// Can be overridden to force layout
void pxURLPanel::DoPanelLayout()
{
}

/*
 * pxURLNoteTemplate class
 *
 */

IMPLEMENT_CLASS(pxURLNoteTemplate, pxDocumentTemplate)

pxURLNoteTemplate::pxURLNoteTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
    // The default (can be user-edited)
    SetUniqueTab(false);
}

bool pxURLNoteTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    bool canPaste = false;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            // For efficiency (getting text can take a LONG time),
            // we assume we can paste it, but can return false
            // from PasteNewFromClipboard and the search should continue.
            canPaste = true;
#if 0
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            if (IsTextURL(text))
                canPaste = true;
#endif
        }
        wxTheClipboard->Close();
    }

    return canPaste;
}

pxDocument* pxURLNoteTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    pxDocument* doc = (pxDocument*) NULL;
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
                str.Trim(false);
                str.Trim(true);
                str = str.BeforeFirst('\n');
                str = str.BeforeFirst('\r');

                wxString title(str);
                wxString description(wxEmptyString);

#ifdef __WXMSW__
                pxGetWebPageInfo(str, title, description);
#endif

                doc = CreateDocument();
                doc->SetName(title);
                ((pxURLDocument*)doc)->SetText(description);
                ((pxURLDocument*)doc)->SetURL(str);
            }
        }
        else
            wxTheClipboard->Close();

    }
    return doc;
}

// Count the number of occurrences of ch in the string.
static int pxCountOccurrences(const wxString& str, char ch)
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
bool pxURLNoteTemplate::IsTextURL(const wxString& url) const
{
    // URL is unlikely to have more than 2 lines
    if (pxCountOccurrences(url, '\n') > 2)
        return false;
    // URL is unlikely to be more than 150 characters in length
    if (url.Length() > 150)
        return false;

    wxString url2(url);
    url2.Trim(false); // Trim space from the front
    if (pxStartsWith(url2, wxT("http://")) ||
        pxStartsWith(url2, wxT("https://")) ||
        pxStartsWith(url2, wxT("ftp://")) ||
        pxStartsWith(url2, wxT("www.")) ||
        pxStartsWith(url2, wxT("file://"))
        )
        return true;

    if (url2.Contains(wxT("\\")))
        return true;

    return false;
}

