/////////////////////////////////////////////////////////////////////////////
// Name:        pxhtmlfolder.cpp
// Purpose:     HTML folder doc and view
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-23
// RCS-ID:      $Id: pxhtmlfolder.cpp,v 1.10 2007/12/21 08:40:48 anthemion Exp $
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
#include <wx/html/htmlwin.h>
#if wxCHECK_VERSION(2,9,0)
#include "uiutils/uiutils.h"
#else
#include "wx/effects.h"
#endif
#include <wx/settings.h>
#include "wx/dcbuffer.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxhtmlfolder.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxroot.h"

// The specialised HTML window
class pxHTMLFolderHTMLWindow: public wxHtmlWindow
{
public:
    pxHTMLFolderHTMLWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void OnEraseBackground(wxEraseEvent& event);
DECLARE_EVENT_TABLE()
};

/*
 * pxHTMLFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxHTMLFolderDocument, pxDocument)

pxHTMLFolderDocument::pxHTMLFolderDocument(const wxString& name):
	pxFolderDocument(name)
{
    m_text = wxEmptyString;
    SetIconName(_T("folder"));
    SetTypeName(_T("html-folder-document"));
}

pxHTMLFolderDocument::~pxHTMLFolderDocument()
{
}

/// Clone the document.
pxDocument* pxHTMLFolderDocument::Clone(pxProject* project)
{
    pxHTMLFolderDocument* doc = new pxHTMLFolderDocument(GetName());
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
void pxHTMLFolderDocument::CopyObject(const pxHTMLFolderDocument& doc)
{
    pxDocument::CopyObject(doc);
    m_text = doc.m_text;
    m_cwd = doc.m_cwd;
}

long pxHTMLFolderDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    return -1;
}

wxString pxHTMLFolderDocument::GetContent(bool full)
{
    wxString str;

    // Use text in the template if available
    pxHTMLFolderTemplate* templ = wxDynamicCast(GetTemplate(), pxHTMLFolderTemplate);
    if (templ && !templ->GetHTMLText().IsEmpty())
    {
        str = templ->GetHTMLText();
        str.Replace(wxT("$DOCNAME$"), GetEffectiveName());
        str.Replace(wxT("$CHILDREN$"), GetChildContent(full));
    }
    else
    {
        str << wxT("<html>");
        str << wxT("<body bgcolor=\"#FFFFFF\" TEXT=\"#000000\" VLINK=\"#000000\" LINK=\"#000000\" ALINK=\"#000000\">\n");
        str << GetTitleContent();
        str << wxT("<P>\n");
        str << GetChildContent(full);
        str << wxT("</body></html>");
    }

#if 0 // def __WXDEBUG__
    wxFileOutputStream stream(wxT("c:\\temp\\log.txt"));
    wxTextOutputStream textStream(stream);
    textStream << str;
#endif

    return str;
}

/// Get title content.
wxString pxHTMLFolderDocument::GetTitleContent()
{
    wxString str;
    str << wxT("<H3>") << GetEffectiveName() << wxT("</H3>");
    return str;
}

/// Get content displaying links to children.
wxString pxHTMLFolderDocument::GetChildContent(bool full)
{
    wxString resourcePrefix = pxGetProjectManager().GetResourcePrefix();

    bool usePreviews = true;
    pxGetProjectManager().GetConfigValue(wxT("General/UseImagePreviews"), usePreviews);

    wxString str;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    int i = 0;
    int previewCount = 0;
    while (node)
    {
        wxString num;
        num.Printf(wxT("%d"), i);
        pxDocument* doc = (pxDocument*) node->GetData();
        str << wxT("<img src=\"") << resourcePrefix ;
        str << doc->GetSmallHTMLIconName() << wxT("\"> &nbsp;&nbsp;") ;
        str << wxT("<a href=\"$") << num << wxT("\">") << doc->GetEffectiveName() << wxT("</a><br>\n");
        node = node->GetNext();

        if (doc->ProvidesPreview() && usePreviews)
            previewCount ++;

        i ++;
    }

    if (!full)
        return str;

    // Generate table of previews, if any
    if (previewCount > 0)
    {
        str << wxT("<p>");
        node = GetChildren().GetFirst();
        i = 0;
        int maxColumns = 2;
        int columns = 1;
        bool needEndTR = false;
        // str << wxT("<center><table bgcolor=\"blue\" border=0 width=\"100%\" align=center>\n");
        str << wxT("<center><hr><table border=0 align=center>\n");
        while (node)
        {
            wxString anchor;
            anchor.Printf(wxT("$%d"), i);
            pxDocument* doc = (pxDocument*) node->GetData();
            if (doc->ProvidesPreview())
            {
                if (columns == 1)
                {
                    str << wxT("<tr>\n");
                    needEndTR = true;
                }

                // TODO: base on preview size
                str << wxT("<td width=200 align=center>\n");
                wxString preview = doc->GetPreviewHTML(anchor);

                // Preview image
                str << preview << wxT("<p>");

                // Name
                str << wxT("<a href=\"") << anchor << wxT("\">") << doc->GetEffectiveName() << wxT("</a>\n");

                str << wxT("</td>\n");

                columns ++;
                if (columns > maxColumns)
                {
                    str << wxT("</tr>\n");
                    needEndTR = false;
                    columns = 1;
                }
            }

            node = node->GetNext();
            
            i ++;
        }
        if (needEndTR)
            str << wxT("</tr>");
        str << wxT("</table></center>\n");
    }

    return str;
}


bool pxHTMLFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    return true;
}

/// Called by e.g. the title edit control when editing is done.
/// This function changes the title in the document, view, and tree control.
bool pxHTMLFolderDocument::OnChangeTitle(const wxString& title)
{
    pxDocument::OnChangeTitle(title);

    pxHTMLFolderView* view = wxDynamicCast(GetView(), pxHTMLFolderView);
    if (view)
        view->UpdateDisplay(true);

    return true;
}

/*
 * pxHTMLFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxHTMLFolderView, pxView)

BEGIN_EVENT_TABLE(pxHTMLFolderView, pxView)
END_EVENT_TABLE()

pxHTMLFolderView::pxHTMLFolderView():
  pxView(_T("HTML Folder View"))
{
    m_htmlContainerWindow = NULL;
    m_displayFull = true;
}

pxHTMLFolderView::~pxHTMLFolderView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxHTMLFolderView::Activate()
{
    pxHTMLFolderDocument* doc = (pxHTMLFolderDocument*) GetDocument();

    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->Show(true);

    if (doc->IsKindOf(CLASSINFO(pxRootDocument)))
        containerWindow->HideHeader();
    else
        containerWindow->ShowHeader(GetDocument()->GetName());

    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in Activate"));

    bool justLoaded = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        doc->Load();
    }

    UpdateDisplay(false);

    if (justLoaded)
        doc->SetModified(false);

    m_htmlContainerWindow->Show(true);

    return true ;
}

// Deactivate the view
bool pxHTMLFolderView::Deactivate(int flags)
{
    if (!pxView::Deactivate(flags))
        return false;

    // Don't try showing previews now we're
    // going inactive
    m_displayFull = true;

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxHTMLFolderView::TransferDataToDocument(pxDocument* doc)
{
    doc->SetLoaded(true);
    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxHTMLFolderView::TransferDataToView(pxDocument* doc)
{
    return true;
}

/// Update the display
void pxHTMLFolderView::UpdateDisplay(bool full)
{
    if (!GetDocument())
        return;

    m_displayFull = full;

    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in TransferDataToView"));

    pxHTMLFolderDocument* doc = (pxHTMLFolderDocument*) GetDocument();
    pxHTMLFolderTemplate* templ = wxDynamicCast(pxGetProjectManager().FindTemplateByInfo(doc->GetClassInfo()), pxHTMLFolderTemplate);

    if (!doc->GetCwd().IsEmpty() && wxDirExists(doc->GetCwd()))
        wxSetWorkingDirectory(doc->GetCwd());
    else if (templ && !templ->GetCwd().IsEmpty() && wxDirExists(templ->GetCwd()))
        wxSetWorkingDirectory(templ->GetCwd());

    wxString str = doc->GetContent(full);

    m_htmlContainerWindow->GetHtmlWindow()->SetPage(str);
    wxSizeEvent event;
    m_htmlContainerWindow->OnSize(event);
}


// Create the necessary windows for this view
bool pxHTMLFolderView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxHTMLFolderView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxHTMLFolderView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1,
        wxPoint(-20, -20), wxSize(10, 10), wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    m_htmlContainerWindow = new pxHtmlContainerWindow(this, viewContainer, -1, wxDefaultPosition, wxSize(100, 100),
        //wxBORDER_NONE /* pxGetControlBorderStyle() */);
        pxGetControlBorderStyle());
    viewContainer->SetContainerClientWindow(m_htmlContainerWindow);

    return true;
}

// Destroy the windows for this view
bool pxHTMLFolderView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_htmlContainerWindow = NULL;
    return true;
}

// Set the focus to the main content window
bool pxHTMLFolderView::SetFocus()
{
    if (m_htmlContainerWindow)
        m_htmlContainerWindow->GetHtmlWindow()->SetFocus();
    return true;
}

// Find the text control that has the focus.
wxWindow* pxHTMLFolderView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = (pxViewContainerWindow*) m_window;

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return win;
    else
        return NULL;
}

//// Called when the view's appearance has been changed and needs refreshing
void pxHTMLFolderView::RefreshAppearance()
{
    if (m_htmlContainerWindow)
    {
        m_htmlContainerWindow->RefreshWindow();
        wxSizeEvent event;
        m_htmlContainerWindow->OnSize(event);
    }
}

/*
 * pxHTMLFolderTemplate class
 *
 */

IMPLEMENT_CLASS(pxHTMLFolderTemplate, pxDocumentTemplate)

long pxHTMLFolderTemplate::sm_htmlBorderStyle = wxBORDER_NONE;

pxHTMLFolderTemplate::pxHTMLFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, visible)
{
    // Take up whole parent window by default
    m_maxHtmlSize = wxSize(10000, 10000);

    // No border by default
    m_minHtmlBorderSize = 0;

    // No border style by default
//    m_htmlBorderStyle = wxBORDER_NONE;

    // Background colour
    // m_backgroundColour = *wxWHITE;

    // Use system window background
    // m_backgroundColour = wxColour();
    m_backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

    // Use background bitmap?
    m_useBackgroundBitmap = false;

    // Alignment
    m_verticalAlignment = pxALIGNMENT_CENTRE;

    SetTransient(true);
}

/*
 * pxHTMLFolderHTMLWindow
 */

BEGIN_EVENT_TABLE(pxHTMLFolderHTMLWindow, wxHtmlWindow)
END_EVENT_TABLE()

pxHTMLFolderHTMLWindow::pxHTMLFolderHTMLWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wxHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(10);
#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

// Find the tool corresponding to the click
void pxHTMLFolderHTMLWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    pxHtmlContainerWindow* parent = wxDynamicCast(GetParent(), pxHtmlContainerWindow);
    wxString url = info.GetHref();

    // Allow the app to process it.
    // TODO: use modules
    if (pxGetProjectManager().OnLinkClicked(url))
        return;

    if (url.IsEmpty())
        return;

    if (url[0u] == wxT('$'))
    {
        int n = wxAtoi(url.Mid(1));
        if (parent->GetView() && parent->GetView()->GetDocument())
        {
            wxList& children = parent->GetView()->GetDocument()->GetChildren();
            if (n >= 0 && n < (int) children.GetCount())
            {
                pxDocument* childDoc = (pxDocument*) children.Item(n)->GetData();
                pxGetProjectManager().ShowDocument(childDoc, true);
            }
        }
        return;
    }

    // Not a special command; try launching a browser.
    {
        wxString filename = url.BeforeFirst(wxT('#'));

        pxViewHTMLFile(filename);
    }
}

/*
 * pxHtmlContainerWindow draws a texture and holds an HTML window.
 */

IMPLEMENT_CLASS(pxHtmlContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pxHtmlContainerWindow, wxWindow)
    EVT_PAINT(pxHtmlContainerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pxHtmlContainerWindow::OnEraseBackground)
    EVT_SIZE(pxHtmlContainerWindow::OnSize)
    EVT_IDLE(pxHtmlContainerWindow::OnIdle)
    EVT_SYS_COLOUR_CHANGED(pxHtmlContainerWindow::OnColourChange)
END_EVENT_TABLE()

pxHtmlContainerWindow::pxHtmlContainerWindow(pxHTMLFolderView* view, wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    m_view = view;

    SetThemeEnabled(false);

    long borderStyle = pxHTMLFolderTemplate::GetHtmlBorderStyle();
    wxColour backgroundColour = GetColour();
    if (!backgroundColour.Ok())
        backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

    m_htmlWindow = new pxHTMLFolderHTMLWindow(this, -1, wxDefaultPosition, wxDefaultSize,
        borderStyle);

    SetBackgroundColour(backgroundColour);
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);

#if 0
    if (CanUseBitmapTexture())
    {
#ifdef __WXGTK__
        // Suppress auto background erase
        SetBackgroundColour(wxColour());
#else
        SetBackgroundColour(backgroundColour);
#endif
    }
    else
        SetBackgroundColour(backgroundColour); 
#endif

    wxString appTitle = pxGetProjectManager().GetAppTitle();
    wxString msg(wxString::Format(_("Welcome to %s!"), (const wxChar*) appTitle));
    SetHelpText(msg);
}

pxHTMLFolderTemplate* pxHtmlContainerWindow::GetTemplate()
{
    if (m_view && m_view->GetDocument())
    {
        return wxDynamicCast(pxGetProjectManager().FindTemplateByInfo(m_view->GetDocument()->GetClassInfo()), pxHTMLFolderTemplate);
    }
    else
        return NULL;
}

// Gets the bitmap texture to paint
wxBitmap* pxHtmlContainerWindow::GetBitmapTexture()
{
    wxBitmap* bitmap = NULL;
    pxHTMLFolderTemplate* folderTemplate = GetTemplate();
    bool useBackgroundBitmap = false;
    if (folderTemplate)
    {
        useBackgroundBitmap = folderTemplate->GetUseBackgroundBitmap();
        bitmap = & folderTemplate->GetBackgroundBitmap();
    }

    if (useBackgroundBitmap && bitmap && bitmap->Ok())
        return bitmap;
    else
        return NULL;
}

// Gets the background colour
wxColour pxHtmlContainerWindow::GetColour()
{
    if (GetTemplate())
        return GetTemplate()->GetBackgroundColour();
    else
        return wxColour();
}


// Can we use a bitmap texture?
bool pxHtmlContainerWindow::CanUseBitmapTexture()
{
    return (GetBitmapTexture() != NULL);
}


void pxHtmlContainerWindow::OnPaint(wxPaintEvent& event)
{
#ifdef __WXMSW__
    wxBufferedPaintDC dc(this);
#else
    wxPaintDC dc(this);
#endif

    wxBitmap* bitmap = GetBitmapTexture();
    if (bitmap)
    {
        wxEffects effects;
        effects.TileBitmap(GetClientRect(), dc, *bitmap);
    }
    else
    {
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(GetBackgroundColour()));

        wxRect rect(-1, -1, GetClientSize().x + 2, GetClientSize().y + 2);
        dc.DrawRectangle(rect);
    }
}

void pxHtmlContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
#if 0
    if (GetBitmapTexture() && GetBitmapTexture()->Ok())
    {
        // Don't paint a background if we're tiling
        return;
    }
    event.Skip();
#endif
}

void pxHtmlContainerWindow::OnSize(wxSizeEvent& event)
{
    if (m_htmlWindow)
    {
        wxSize clientSize = GetClientSize();
        pxHTMLFolderTemplate* folderTemplate = GetTemplate();

        wxSize maxSize = wxSize(10000, 10000); // wxGetApp().GetBookMaxSize();
        int minBorder = 0; // wxGetApp().GetBookBorderSize();
        int verticalAlignment = pxALIGNMENT_CENTRE;

        if (folderTemplate)
        {
            maxSize = folderTemplate->GetMaxHtmlSize();
            minBorder = folderTemplate->GetMinHtmlBorderSize();
            verticalAlignment = folderTemplate->GetVerticalAlignment();
        }

        wxSize htmlSize = maxSize;
        if (maxSize.x > (clientSize.x - 2*minBorder))
            htmlSize.x = clientSize.x - 2*minBorder;
        if (maxSize.y > (clientSize.y - 2*minBorder))
            htmlSize.y = clientSize.y - 2*minBorder;

        int x, y;
        x = (clientSize.x - htmlSize.x)/2;

        y = (clientSize.y - htmlSize.y)/2;

        wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());
        actualSize.y += 18;

        if (actualSize.y < htmlSize.y)
        {
            htmlSize.y = actualSize.y;
            y = (clientSize.y - actualSize.y)/2;
        }

        if (verticalAlignment & pxALIGNMENT_TOP)
        {
            y = 0;
            htmlSize.y = clientSize.y;
	    }

        m_htmlWindow->SetSize(x, y, htmlSize.x, htmlSize.y);
    }
}

void pxHtmlContainerWindow::OnIdle(wxIdleEvent& event)
{
    if (GetView())
    {
        if (!GetView()->GetDisplayFull())
        {
            GetView()->UpdateDisplay(true);
        }
    }
    event.Skip();
}

void pxHtmlContainerWindow::OnColourChange(wxSysColourChangedEvent& event)
{
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    RefreshWindow();

    event.Skip();
}

// Refresh the window in case settings changed
void pxHtmlContainerWindow::RefreshWindow()
{
    wxColour backgroundColour = GetColour();
    if (!backgroundColour.Ok())
        backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    if (CanUseBitmapTexture())
    {
#ifdef __WXGTK__
        // Suppress auto background erase
        SetBackgroundColour(wxColour());
#else
        SetBackgroundColour(backgroundColour);
#endif
    }
    else
        SetBackgroundColour(backgroundColour);
    wxSizeEvent event;
    OnSize(event);

    Refresh();
}
