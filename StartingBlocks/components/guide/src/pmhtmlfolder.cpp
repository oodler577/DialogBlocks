/////////////////////////////////////////////////////////////////////////////
// Name:        pmhtmlfolder.cpp
// Purpose:     HTML folder doc and view
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-23
// RCS-ID:      $Id: pmhtmlfolder.cpp,v 1.10 2007/12/21 08:40:48 anthemion Exp $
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
#include "wx/settings.h"
#include "wx/dcbuffer.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmhtmlfolder.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"

#if wxCHECK_VERSION(2,9,0)
#include "uiutils/uiutils.h"
#else
#include "wx/effects.h"
#endif

// The specialised HTML window
class pmHTMLFolderHTMLWindow: public wxHtmlWindow
{
public:
    pmHTMLFolderHTMLWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void OnEraseBackground(wxEraseEvent& event);
DECLARE_EVENT_TABLE()
};

/*
 * pmHTMLFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmHTMLFolderDocument, pmDocument)

pmHTMLFolderDocument::pmHTMLFolderDocument(const wxString& name):
	pmFolderDocument(name)
{
    m_text = wxEmptyString;
    SetIconName(_T("folder"));
    SetTypeName(_T("html-folder-document"));
    SetTransient(TRUE);
}

pmHTMLFolderDocument::~pmHTMLFolderDocument()
{
}

/// Clone the document.
pmDocument* pmHTMLFolderDocument::Clone()
{
    pmHTMLFolderDocument* doc = new pmHTMLFolderDocument(GetName());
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
void pmHTMLFolderDocument::CopyObject(const pmHTMLFolderDocument& doc)
{
    pmDocument::CopyObject(doc);
    m_text = doc.m_text;
    m_cwd = doc.m_cwd;
}

// Init the document
bool pmHTMLFolderDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    m_created = wxDateTime::Now(); // Set to current date

    GetProject()->SetModified(TRUE);

    SetModified(TRUE);
    SetLoaded(TRUE);

    CopyOriginalFile();

    return TRUE;
}

// Save document to file, if necessary.
bool pmHTMLFolderDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    // Can't save a file that's not currently loaded into memory
    if (!IsLoaded())
        return TRUE;

    m_text = wxEmptyString;
    SetModified(FALSE);
    SetLoaded(FALSE);

    return TRUE;
}

// Load document from file, if necessary.
bool pmHTMLFolderDocument::Load()
{
    SetModified(FALSE);
    SetLoaded(TRUE);
    
    return TRUE;
}

long pmHTMLFolderDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    return -1;
}

wxString pmHTMLFolderDocument::GetContent(bool full)
{
    wxString str;

    // Use text in the template if available
    pmHTMLFolderTemplate* templ = wxDynamicCast(pmGetProjectManager().FindTemplateByInfo(this->GetClassInfo()), pmHTMLFolderTemplate);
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
wxString pmHTMLFolderDocument::GetTitleContent()
{
    wxString str;
    str << wxT("<H3>") << GetEffectiveName() << wxT("</H3>");
    return str;
}

/// Get content displaying links to children.
wxString pmHTMLFolderDocument::GetChildContent(bool full)
{
    wxString resourcePrefix = pmGetProjectManager().GetResourcePrefix();

    bool usePreviews = true;
    pmGetProjectManager().GetConfigValue(wxT("General/UseImagePreviews"), usePreviews);

    wxString str;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    int i = 0;
    int previewCount = 0;
    while (node)
    {
        wxString num;
        num.Printf(wxT("%d"), i);
        pmDocument* doc = (pmDocument*) node->GetData();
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
        bool needEndTR = FALSE;
        // str << wxT("<center><table bgcolor=\"blue\" border=0 width=\"100%\" align=center>\n");
        str << wxT("<center><hr><table border=0 align=center>\n");
        while (node)
        {
            wxString anchor;
            anchor.Printf(wxT("$%d"), i);
            pmDocument* doc = (pmDocument*) node->GetData();
            if (doc->ProvidesPreview())
            {
                if (columns == 1)
                {
                    str << wxT("<tr>\n");
                    needEndTR = TRUE;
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
                    needEndTR = FALSE;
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


bool pmHTMLFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);
    return TRUE;
}

/*
 * pmHTMLFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pmHTMLFolderView, pmView)

BEGIN_EVENT_TABLE(pmHTMLFolderView, pmView)
END_EVENT_TABLE()

pmHTMLFolderView::pmHTMLFolderView():
  pmView(_T("HTML Folder View"))
{
    m_htmlContainerWindow = NULL;
    m_displayFull = TRUE;
}

pmHTMLFolderView::~pmHTMLFolderView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmHTMLFolderView::Activate()
{
    pmHTMLFolderDocument* doc = (pmHTMLFolderDocument*) GetDocument();

    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->Show(TRUE);

    if (doc->IsKindOf(CLASSINFO(pmRootDocument)))
        containerWindow->HideHeader();
    else
        containerWindow->ShowHeader(GetDocument()->GetName());

    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in Activate"));

    bool justLoaded = FALSE;
    if (!doc->IsLoaded())
    {
        justLoaded = TRUE;
        doc->Load();
    }

    UpdateDisplay(FALSE);

    if (justLoaded)
        doc->SetModified(FALSE);

    m_htmlContainerWindow->Show(TRUE);

    return TRUE ;
}

// Deactivate the view
bool pmHTMLFolderView::Deactivate(bool hideWindows)
{
    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in Deactivate"));

    pmHTMLFolderDocument* doc = (pmHTMLFolderDocument*) GetDocument();

    if (doc->IsModified() && doc->IsLoaded())
    {
        doc->Save();
        doc->SetModified(FALSE);
    }

    if (hideWindows)
    {
        GetWindow()->Show(FALSE);
    }

    // Don't try showing previews now we're
    // going inactive
    m_displayFull = TRUE;

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmHTMLFolderView::TransferDataToDocument(pmDocument* doc)
{
    doc->SetLoaded(TRUE);
    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmHTMLFolderView::TransferDataToView(pmDocument* doc)
{
    return TRUE;
}

/// Update the display
void pmHTMLFolderView::UpdateDisplay(bool full)
{
    if (!GetDocument())
        return;

    m_displayFull = full;

    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in TransferDataToView"));

    pmHTMLFolderDocument* doc = (pmHTMLFolderDocument*) GetDocument();
    pmHTMLFolderTemplate* templ = wxDynamicCast(pmGetProjectManager().FindTemplateByInfo(doc->GetClassInfo()), pmHTMLFolderTemplate);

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
bool pmHTMLFolderView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmHTMLFolderView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pmHTMLFolderView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxPoint(-20, -20), wxSize(10, 10), wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    m_htmlContainerWindow = new pmHtmlContainerWindow(this, viewContainer, -1, wxDefaultPosition, wxSize(100, 100),
        //wxBORDER_NONE /* pmGetControlBorderStyle() */);
        pmGetControlBorderStyle());
    viewContainer->SetContainerClientWindow(m_htmlContainerWindow);

    return TRUE;
}

// Destroy the windows for this view
bool pmHTMLFolderView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_htmlContainerWindow = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmHTMLFolderView::SetFocus()
{
    if (m_htmlContainerWindow)
        m_htmlContainerWindow->GetHtmlWindow()->SetFocus();
    return TRUE;
}

// Find the text control that has the focus.
wxTextCtrl* pmHTMLFolderView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pmViewContainerWindow* viewContainer = (pmViewContainerWindow*) m_window;

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return NULL;
}

/// Called by e.g. the title edit control when editing is done.
/// This function changes the title in the document, view, and tree control.
bool pmHTMLFolderView::OnChangeTitle(const wxString& title)
{
    pmView::OnChangeTitle(title);
    UpdateDisplay(TRUE);
    return TRUE;
}

//// Called when the view's appearance has been changed and needs refreshing
void pmHTMLFolderView::RefreshAppearance()
{
    if (m_htmlContainerWindow)
    {
        m_htmlContainerWindow->RefreshWindow();
        wxSizeEvent event;
        m_htmlContainerWindow->OnSize(event);
    }
}

/*
 * pmHTMLFolderTemplate class
 *
 */

IMPLEMENT_CLASS(pmHTMLFolderTemplate, pmDocumentTemplate)

long pmHTMLFolderTemplate::sm_htmlBorderStyle = wxBORDER_NONE;

pmHTMLFolderTemplate::pmHTMLFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, visible)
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
    m_useBackgroundBitmap = FALSE;

    // Alignment
    m_verticalAlignment = pmALIGNMENT_CENTRE;
}

/*
 * pmHTMLFolderHTMLWindow
 */

BEGIN_EVENT_TABLE(pmHTMLFolderHTMLWindow, wxHtmlWindow)
END_EVENT_TABLE()

pmHTMLFolderHTMLWindow::pmHTMLFolderHTMLWindow(wxWindow* parent, wxWindowID id,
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
void pmHTMLFolderHTMLWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    pmHtmlContainerWindow* parent = wxDynamicCast(GetParent(), pmHtmlContainerWindow);
    wxString url = info.GetHref();

    // Allow the app to process it.
    // TODO: use modules
    if (pmGetProjectManager().OnLinkClicked(url))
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
                pmDocument* childDoc = (pmDocument*) children.Item(n)->GetData();
                pmGetProjectManager().ShowDocument(childDoc, TRUE);
            }
        }
        return;
    }

    // Not a special command; try launching a browser.
    {
        wxString filename = url.BeforeFirst(wxT('#'));

        pmViewHTMLFile(filename);
    }
}

/*
 * pmHtmlContainerWindow draws a texture and holds an HTML window.
 */

IMPLEMENT_CLASS(pmHtmlContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pmHtmlContainerWindow, wxWindow)
    EVT_PAINT(pmHtmlContainerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pmHtmlContainerWindow::OnEraseBackground)
    EVT_SIZE(pmHtmlContainerWindow::OnSize)
    EVT_IDLE(pmHtmlContainerWindow::OnIdle)
    EVT_SYS_COLOUR_CHANGED(pmHtmlContainerWindow::OnColourChange)
END_EVENT_TABLE()

pmHtmlContainerWindow::pmHtmlContainerWindow(pmHTMLFolderView* view, wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    m_view = view;

    SetThemeEnabled(false);

    long borderStyle = pmHTMLFolderTemplate::GetHtmlBorderStyle();
    wxColour backgroundColour = GetColour();
    if (!backgroundColour.Ok())
        backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

    m_htmlWindow = new pmHTMLFolderHTMLWindow(this, -1, wxDefaultPosition, wxDefaultSize,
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

    wxString appTitle = pmGetProjectManager().GetAppTitle();
    wxString msg(wxString::Format(_("Welcome to %s!"), (const wxChar*) appTitle));
    SetHelpText(msg);
}

pmHTMLFolderTemplate* pmHtmlContainerWindow::GetTemplate()
{
    if (m_view && m_view->GetDocument())
    {
        return wxDynamicCast(pmGetProjectManager().FindTemplateByInfo(m_view->GetDocument()->GetClassInfo()), pmHTMLFolderTemplate);
    }
    else
        return NULL;
}

// Gets the bitmap texture to paint
wxBitmap* pmHtmlContainerWindow::GetBitmapTexture()
{
    wxBitmap* bitmap = NULL;
    pmHTMLFolderTemplate* folderTemplate = GetTemplate();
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
wxColour pmHtmlContainerWindow::GetColour()
{
    if (GetTemplate())
        return GetTemplate()->GetBackgroundColour();
    else
        return wxColour();
}


// Can we use a bitmap texture?
bool pmHtmlContainerWindow::CanUseBitmapTexture()
{
    return (GetBitmapTexture() != NULL);
}


void pmHtmlContainerWindow::OnPaint(wxPaintEvent& event)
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

void pmHtmlContainerWindow::OnEraseBackground(wxEraseEvent& event)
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

void pmHtmlContainerWindow::OnSize(wxSizeEvent& event)
{
    if (m_htmlWindow)
    {
        wxSize clientSize = GetClientSize();
        pmHTMLFolderTemplate* folderTemplate = GetTemplate();

        wxSize maxSize = wxSize(10000, 10000); // wxGetApp().GetBookMaxSize();
        int minBorder = 0; // wxGetApp().GetBookBorderSize();
        int verticalAlignment = pmALIGNMENT_CENTRE;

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

        if (verticalAlignment & pmALIGNMENT_TOP)
        {
            y = 0;
            htmlSize.y = clientSize.y;
	}

        m_htmlWindow->SetSize(x, y, htmlSize.x, htmlSize.y);
    }
}

void pmHtmlContainerWindow::OnIdle(wxIdleEvent& event)
{
    if (GetView())
    {
        if (!GetView()->GetDisplayFull())
        {
            GetView()->UpdateDisplay(TRUE);
        }
    }
    event.Skip();
}

void pmHtmlContainerWindow::OnColourChange(wxSysColourChangedEvent& event)
{
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    RefreshWindow();

    event.Skip();
}

// Refresh the window in case settings changed
void pmHtmlContainerWindow::RefreshWindow()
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
