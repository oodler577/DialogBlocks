/////////////////////////////////////////////////////////////////////////////
// Name:        pxthumbnailfolder.cpp
// Purpose:     Folder with HTML part and thumbnail browser part.
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-07
// RCS-ID:      $Id$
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
#include <wx/effects.h>
#endif
#include <wx/settings.h>
#include "wx/dcbuffer.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxthumbnailfolder.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"
#include "pixie/pxroot.h"
#include "pixie/pxstorage.h"
#include "uiutils/uiutils.h"

// The specialised HTML window
class pxThumbnailFolderHTMLWindow: public wxHtmlWindow
{
public:
    pxThumbnailFolderHTMLWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void OnEraseBackground(wxEraseEvent& event);
DECLARE_EVENT_TABLE()
};

/*
 * pxThumbnailFolderDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxThumbnailFolderDocument, pxDocument)

pxThumbnailFolderDocument::pxThumbnailFolderDocument(const wxString& name):
	pxFolderDocument(name)
{
    m_thumbnailSize = pxGetProjectManager().GetThumbnailSize();
    m_verticalAlignment = pxFOLDER_ALIGNMENT_DEFAULT;

    SetIconName(_T("folder"));
    SetTypeName(_T("thumbnail-folder-document"));
}

pxThumbnailFolderDocument::~pxThumbnailFolderDocument()
{
}

/// Clone the document.
pxDocument* pxThumbnailFolderDocument::Clone(pxProject* project)
{
    pxThumbnailFolderDocument* doc = new pxThumbnailFolderDocument(GetName());
    doc->CopyObject(*this);
    doc->SetProject(project);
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
void pxThumbnailFolderDocument::CopyObject(const pxThumbnailFolderDocument& doc)
{
    pxDocument::CopyObject(doc);

    m_thumbnailSize = doc.m_thumbnailSize;
    //m_imageCache = doc.m_imageCache;
    m_verticalAlignment = doc.m_verticalAlignment;
    m_imageCache.Clear();
}

long pxThumbnailFolderDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    return -1;
}

wxString pxThumbnailFolderDocument::GetContent(bool full)
{
    wxString str;

    // Use text in the template if available
    pxThumbnailFolderTemplate* templ = wxDynamicCast(GetTemplate(), pxThumbnailFolderTemplate);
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

    return str;
}

/// Get title content.
wxString pxThumbnailFolderDocument::GetTitleContent()
{
    wxString str;
    str << wxT("<H3>") << GetEffectiveName() << wxT("</H3>");
    return str;
}

/// Get content displaying links to children.
wxString pxThumbnailFolderDocument::GetChildContent(bool full)
{
    wxString resourcePrefix = pxGetProjectManager().GetResourcePrefix();

    wxString str;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    int i = 0;
    while (node)
    {
        wxString num;
        num.Printf(wxT("%d"), i);
        pxDocument* doc = (pxDocument*) node->GetData();
        str << wxT("<img src=\"") << resourcePrefix ;
        str << doc->GetSmallHTMLIconName() << wxT("\"> &nbsp;&nbsp;") ;
        str << wxT("<a href=\"$") << num << wxT("\">") << doc->GetEffectiveName() << wxT("</a><br>\n");
        node = node->GetNext();

        i ++;
    }

    return str;
}

bool pxThumbnailFolderDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    return true;
}

// Should this document be saved and loaded?
bool pxThumbnailFolderDocument::ShouldSave() const
{
#if 0
    if (GetProject() && !GetProject()->GetProjectStorage()->IsFileBasedStorage())
        return true;
    else
#endif
        return false;
}

// Whether we're using thumbnails depends on whether the storage
// is file-based and whether the template specifies to use thumbnails.
bool pxThumbnailFolderDocument::UsingThumbnails() const
{
    pxThumbnailFolderTemplate* templ = wxDynamicCast(GetTemplate(), pxThumbnailFolderTemplate);
    return (templ != NULL && templ->GetUseThumbnails() /* && ShouldSave() */);
}

// Save to stream
bool pxThumbnailFolderDocument::SaveStream(wxOutputStream& stream)
{
    if (!ShouldSave())
        return false;

    return m_imageCache.SaveCache(stream);
}

// Load from stream
bool pxThumbnailFolderDocument::LoadStream(wxInputStream& stream)
{
    if (!ShouldSave())
        return false;

    return m_imageCache.LoadCache(stream);
}

bool pxThumbnailFolderDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxFolderDocument::EnumerateAttributes(attributes);
    attributes.Add(wxVariant((long) m_verticalAlignment, wxT("folder-vertical-alignment")));
    return true;
}

bool pxThumbnailFolderDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (attribute.GetName() == wxT("folder-vertical-alignment"))
    {
        m_verticalAlignment = (int) attribute.GetLong();
        return true;
    }
    else
        return pxFolderDocument::RecogniseAttribute(attribute);
}

// Overridden by the folder document to retrieve a thumbnail,
// and called by the child whenever the thumbnail changed.
void pxThumbnailFolderDocument::UpdateChildThumbnail(pxDocument* child)
{
    if (!GetProject() || !GetProject()->GetProjectStorage())
        return;

    if (!UsingThumbnails())
        return;

    if (!child->CanCreateThumbnail())
        return;

    wxString uniqueId = GetProject()->GetProjectStorage()->GetUniqueIdentifier(& pxGetProjectManager(),
                GetProject(), child);

    if (!uniqueId.IsEmpty())
    {
        wxImageCacheItem* item = m_imageCache.FindCacheItem(uniqueId);
        if (!item)
        {
            item = new wxImageCacheItem;
            m_imageCache.AddCacheItem(item);
        }
 
        pxThumbnailBundle bundle;
        if ((child->GetThumbnail(bundle) || child->UpdateThumbnail(bundle)) && bundle.GetCount() > 0)
        {
            wxSize sz = m_thumbnailSize;
            item->m_filename = uniqueId;
            item->m_imageBlock = bundle.FindThumbnail(sz)->GetImageBlock();
            item->m_lastUpdated = wxDateTime::Now();
        }

        // Refresh thumbnails if view active
        pxThumbnailFolderView* view = wxDynamicCast(GetView(), pxThumbnailFolderView);
        if (view)
        {
            // Just refreshes if it already exists 
            view->AddThumbnail(uniqueId, child->GetName());
        }
    }
}

// Overridden by the folder document to show thumbnails again, e.g.
// if a child was inserted or deleted.
void pxThumbnailFolderDocument::RefreshThumbnails(bool updateView)
{
    // TODO - eventually want a pxCachedThumbnailCtrl that does
    // a similar job to wxCachedThumbnailCtrl but uses
    // from documents instead of image files. But for now,
    // assume that image thumbnails tend to be created
    // for images anyway so there won't be a lot of thumbnail
    // creation all at once.

    if (!GetProject() || !GetProject()->GetProjectStorage())
        return;

    if (!UsingThumbnails())
        return;

    bool changed = false;

    wxArrayString ids;

    // First check for children without thumbnails
    wxList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();

        if (child->CanCreateThumbnail())
        {
            wxString uniqueId = GetProject()->GetProjectStorage()->GetUniqueIdentifier(& pxGetProjectManager(),
                GetProject(), child);

            if (!uniqueId.IsEmpty())
            {
                ids.Add(uniqueId);

                if (!m_imageCache.FindCacheItem(uniqueId))
                {
                    pxThumbnailBundle bundle;
                    if ((child->GetThumbnail(bundle) || child->UpdateThumbnail(bundle)) && bundle.GetCount() > 0)
                    {
                        wxSize sz = m_thumbnailSize;

                        wxImageCacheItem* item = new wxImageCacheItem;
                        item->m_filename = uniqueId;
                        item->m_imageBlock = bundle.FindThumbnail(sz)->GetImageBlock();
                        item->m_lastUpdated = wxDateTime::Now();

                        m_imageCache.AddCacheItem(item);

                        changed = true;
                    }
                }
            }
        }

        node = node->GetNext();
    }

    // Now check for thumbnails that should be removed
    node = m_imageCache.GetCacheItems().GetFirst();
    while (node)
    {
        wxList::compatibility_iterator next = node->GetNext();
        wxImageCacheItem* item = (wxImageCacheItem*) node->GetData();
        wxString uniqueId = item->m_filename;

        // Are we in the list of current child identifiers?
        // If not, we need to remove it.
        if (ids.Index(uniqueId) == wxNOT_FOUND)
        {
            pxThumbnailFolderView* view = wxDynamicCast(GetView(), pxThumbnailFolderView);
            if (view)
            {
                view->RemoveThumbnail(uniqueId);
            }

            delete item;
            m_imageCache.GetCacheItems().DeleteNode(node);

            changed = true;
        }

        node = next;
    }

    if (changed)
    {
        SetModified(true);
        pxThumbnailFolderView* view = wxDynamicCast(GetView(), pxThumbnailFolderView);

        // Refresh thumbnails if view active
        if (view && updateView)
            view->UpdateThumbnails();
    }
}

/// Called by e.g. the title edit control when editing is done.
/// This function changes the title in the document, view, and tree control.
bool pxThumbnailFolderDocument::OnChangeTitle(const wxString& title)
{
    pxDocument::OnChangeTitle(title);

    pxThumbnailFolderView* view = wxDynamicCast(GetView(), pxThumbnailFolderView);
    if (view)
        view->UpdateDisplay(true);

    return true;
}

/*
 * pxThumbnailFolderView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(pxThumbnailFolderView, pxView)

BEGIN_EVENT_TABLE(pxThumbnailFolderView, pxView)
END_EVENT_TABLE()

pxThumbnailFolderView::pxThumbnailFolderView():
  pxView(_T("HTML Folder View"))
{
    m_htmlContainerWindow = NULL;
    m_displayFull = true;
}

pxThumbnailFolderView::~pxThumbnailFolderView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxThumbnailFolderView::Activate()
{
    pxThumbnailFolderDocument* doc = (pxThumbnailFolderDocument*) GetDocument();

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

    if (doc->UsingThumbnails())
        doc->RefreshThumbnails(false /* don't update the view just now */);

    // Now update the view.
    UpdateDisplay(false);

    if (justLoaded)
        doc->SetModified(false);

    m_htmlContainerWindow->Show(true);

    return true ;
}

// Deactivate the view
bool pxThumbnailFolderView::Deactivate(bool hideWindows)
{
    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in Deactivate"));

    pxThumbnailFolderDocument* doc = (pxThumbnailFolderDocument*) GetDocument();

    if (doc->IsModified() && doc->IsLoaded())
    {
        if (!doc->Save())
            return false;
        doc->SetModified(false);
    }

    if (hideWindows)
    {
        GetWindow()->Show(false);
    }
    
    ClearThumbnails();

    // Don't try showing previews now we're
    // going inactive
    m_displayFull = true;

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxThumbnailFolderView::TransferDataToDocument(pxDocument* doc)
{
    doc->SetLoaded(true);
    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxThumbnailFolderView::TransferDataToView(pxDocument* doc)
{
    return true;
}

/// Update the display
void pxThumbnailFolderView::UpdateDisplay(bool full)
{
    if (!GetDocument())
        return;

    m_displayFull = full;

    wxASSERT_MSG( (m_htmlContainerWindow != NULL), _T("Content window not found in TransferDataToView"));

    pxThumbnailFolderDocument* doc = (pxThumbnailFolderDocument*) GetDocument();
    //pxThumbnailFolderTemplate* templ = wxDynamicCast(doc->GetTemplate(), pxThumbnailFolderTemplate);

#if 0
    if (!doc->GetCwd().IsEmpty() && wxDirExists(doc->GetCwd()))
        wxSetWorkingDirectory(doc->GetCwd());
    else if (templ && !templ->GetCwd().IsEmpty() && wxDirExists(templ->GetCwd()))
        wxSetWorkingDirectory(templ->GetCwd());
#endif

    wxString str = doc->GetContent(full);

    m_htmlContainerWindow->GetHtmlWindow()->SetPage(str);
    
    if (doc->UsingThumbnails() && full)
        doc->RefreshThumbnails(true);

    m_htmlContainerWindow->SizeWindows();
    m_htmlContainerWindow->Update();
}


// Create the necessary windows for this view
bool pxThumbnailFolderView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pxThumbnailFolderView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for pxThumbnailFolderView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1,
        wxPoint(-20, -20), wxSize(10, 10), wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    m_htmlContainerWindow = new pxThumbnailContainerWindow(this, viewContainer, -1, wxDefaultPosition, wxSize(100, 100),
        //wxBORDER_NONE /* pxGetControlBorderStyle() */);
        pxGetControlBorderStyle());
    viewContainer->SetContainerClientWindow(m_htmlContainerWindow);

    return true;
}

// Destroy the windows for this view
bool pxThumbnailFolderView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_htmlContainerWindow = NULL;
    return true;
}

// Set the focus to the main content window
bool pxThumbnailFolderView::SetFocus()
{
    wxLogNull logNull; // suppress error if focus doesn't happen
    if (m_htmlContainerWindow && m_htmlContainerWindow->GetHtmlWindow()->IsShownOnScreen())
        m_htmlContainerWindow->GetHtmlWindow()->SetFocus();

    return true;
}

// Find the text control that has the focus.
wxWindow* pxThumbnailFolderView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = (pxViewContainerWindow*) m_window;

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return (wxTextCtrl*) win;
    else
        return NULL;
}

//// Called when the view's appearance has been changed and needs refreshing
void pxThumbnailFolderView::RefreshAppearance()
{
    if (m_htmlContainerWindow)
    {
        m_htmlContainerWindow->RefreshWindow();
    }
}

// Find thumbnail for id
int pxThumbnailFolderView::FindThumbnailItem(const wxString& id) const
{
    if (GetHtmlContainerWindow() && GetHtmlContainerWindow()->GetThumbnailCtrl())
    {
        int i = 0;
        for (i = 0; i < GetHtmlContainerWindow()->GetThumbnailCtrl()->GetCount(); i++)
        {
            pxCachedImageThumbnailItem* item = wxDynamicCast(GetHtmlContainerWindow()->GetThumbnailCtrl()->GetItem(i), pxCachedImageThumbnailItem);
            if (item && item->GetId() == id)
                return i;
        }
    }
    return -1;
}

// Add a thumbnail for the given id and name
void pxThumbnailFolderView::AddThumbnail(const wxString& id, const wxString& name)
{
    if (GetDocument() && GetHtmlContainerWindow() && GetHtmlContainerWindow()->GetThumbnailCtrl())
    {
        pxThumbnailFolderDocument* doc = (pxThumbnailFolderDocument*) GetDocument();
        int n = FindThumbnailItem(id);
        if (n != -1)
        {
            GetHtmlContainerWindow()->GetThumbnailCtrl()->Reload(n);
        }
        else
        {
            pxCachedImageThumbnailItem* item = new pxCachedImageThumbnailItem(& doc->GetImageCache(),
                id, name);
            GetHtmlContainerWindow()->GetThumbnailCtrl()->Append(item);
        }
    }
}

// Remove a thumbnail with the given id
void pxThumbnailFolderView::RemoveThumbnail(const wxString& id)
{
    if (GetHtmlContainerWindow() && GetHtmlContainerWindow()->GetThumbnailCtrl())
    {
        int n = FindThumbnailItem(id);
        if (n != -1)
        {
            GetHtmlContainerWindow()->GetThumbnailCtrl()->Delete(n);
        }
    }
}

// Refresh all thumbnails
void pxThumbnailFolderView::UpdateThumbnails()
{
    if (GetDocument() && GetHtmlContainerWindow() && GetHtmlContainerWindow()->GetThumbnailCtrl())
    {
        pxThumbnailFolderDocument* doc = (pxThumbnailFolderDocument*) GetDocument();
        if (doc && !doc->UsingThumbnails())
            return;

        ClearThumbnails();

        GetHtmlContainerWindow()->GetThumbnailCtrl()->SetThumbnailImageSize(doc->GetThumbnailSize());

        wxList::compatibility_iterator node = doc->GetChildren().GetFirst();
        while (node)
        {
            pxDocument* child = (pxDocument*) node->GetData();
            
            if (child->CanCreateThumbnail())
            {
                wxString uniqueId = doc->GetProject()->GetProjectStorage()->GetUniqueIdentifier(& pxGetProjectManager(),
                    doc->GetProject(), child);
                
                if (!uniqueId.IsEmpty())
                {
                    pxCachedImageThumbnailItem* item = new pxCachedImageThumbnailItem(& doc->GetImageCache(),
                        uniqueId, child->GetName());
                    GetHtmlContainerWindow()->GetThumbnailCtrl()->Append(item);
                }
            }
            
            node = node->GetNext();
        }
    }
}

// Clear all thumbnails
void pxThumbnailFolderView::ClearThumbnails()
{
    if (GetHtmlContainerWindow() && GetHtmlContainerWindow()->GetThumbnailCtrl())
        GetHtmlContainerWindow()->GetThumbnailCtrl()->Clear();
}


/*
 * pxThumbnailFolderTemplate class
 *
 */

IMPLEMENT_CLASS(pxThumbnailFolderTemplate, pxDocumentTemplate)

long pxThumbnailFolderTemplate::sm_htmlBorderStyle = wxBORDER_NONE;

pxThumbnailFolderTemplate::pxThumbnailFolderTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension, bool visible):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, visible)
{
    // Take up whole parent window by default
    m_maxHtmlSize = wxSize(100000, 100000);

    // No min HTML size by default
    m_minHtmlSize = wxSize(-1, -1);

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

    // Use thumbnails
    m_useThumbnails = true;

    // Alignment
    m_verticalAlignment = pxFOLDER_ALIGNMENT_TOP;

#if pxUSE_TABBED_FOLDERS
    SetTransient(false);
    SetUniqueTab(false);
#else
    SetTransient(true);
#endif
}

/*
 * pxThumbnailFolderHTMLWindow
 */

BEGIN_EVENT_TABLE(pxThumbnailFolderHTMLWindow, wxHtmlWindow)
END_EVENT_TABLE()

pxThumbnailFolderHTMLWindow::pxThumbnailFolderHTMLWindow(wxWindow* parent, wxWindowID id,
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
void pxThumbnailFolderHTMLWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    pxThumbnailContainerWindow* parent = wxDynamicCast(GetParent(), pxThumbnailContainerWindow);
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
 * pxThumbnailContainerWindow draws a texture and holds an HTML window.
 */

IMPLEMENT_CLASS(pxThumbnailContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pxThumbnailContainerWindow, wxWindow)
    EVT_PAINT(pxThumbnailContainerWindow::OnPaint)
    EVT_ERASE_BACKGROUND(pxThumbnailContainerWindow::OnEraseBackground)
    EVT_SIZE(pxThumbnailContainerWindow::OnSize)
    EVT_IDLE(pxThumbnailContainerWindow::OnIdle)
    EVT_SYS_COLOUR_CHANGED(pxThumbnailContainerWindow::OnColourChange)
    EVT_THUMBNAIL_LEFT_DCLICK(wxID_ANY, pxThumbnailContainerWindow::OnThumbnailSelect)
    EVT_THUMBNAIL_RETURN(wxID_ANY, pxThumbnailContainerWindow::OnThumbnailSelect)
END_EVENT_TABLE()

pxThumbnailContainerWindow::pxThumbnailContainerWindow(pxThumbnailFolderView* view, wxWindow* parent, wxWindowID id,
       const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    m_view = view;

    SetThemeEnabled(false);

    long borderStyle = pxThumbnailFolderTemplate::GetHtmlBorderStyle();
    wxColour backgroundColour = GetColour();
    if (!backgroundColour.Ok())
        backgroundColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

    m_htmlWindow = new pxThumbnailFolderHTMLWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
        borderStyle);

    m_thumbnailCtrl = new wxThumbnailCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
        wxTH_TEXT_LABEL);
    m_thumbnailCtrl->SetBackgroundColour(backgroundColour);
    m_thumbnailCtrl->SetVisualStyle(wxTHUMBNAIL_STYLE_MODERN);
    m_thumbnailCtrl->SetSelectedThumbnailBackgroundColour(backgroundColour, backgroundColour);
    m_thumbnailCtrl->SetUnselectedThumbnailBackgroundColour(backgroundColour);

    wxColour textColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    m_thumbnailCtrl->SetSelectedThumbnailTextColour(textColour);
    m_thumbnailCtrl->SetUnselectedThumbnailTextColour(textColour);
    m_thumbnailCtrl->SetThumbnailOutlineColour(textColour);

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

void pxThumbnailContainerWindow::Init()
{
    m_view = NULL;
    m_thumbnailCtrl = NULL;
    m_htmlWindow = NULL;
}

pxThumbnailFolderTemplate* pxThumbnailContainerWindow::GetTemplate()
{
    if (m_view && m_view->GetDocument())
    {
        return wxDynamicCast(m_view->GetDocument()->GetTemplate(), pxThumbnailFolderTemplate);
    }
    else
        return NULL;
}

// Gets the bitmap texture to paint
wxBitmap* pxThumbnailContainerWindow::GetBitmapTexture()
{
    wxBitmap* bitmap = NULL;
    pxThumbnailFolderTemplate* folderTemplate = GetTemplate();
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
wxColour pxThumbnailContainerWindow::GetColour()
{
    if (GetTemplate())
        return GetTemplate()->GetBackgroundColour();
    else
        return wxColour();
}


// Can we use a bitmap texture?
bool pxThumbnailContainerWindow::CanUseBitmapTexture()
{
    return (GetBitmapTexture() != NULL);
}


void pxThumbnailContainerWindow::OnPaint(wxPaintEvent& event)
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

void pxThumbnailContainerWindow::OnEraseBackground(wxEraseEvent& event)
{
}

void pxThumbnailContainerWindow::OnSize(wxSizeEvent& event)
{
    SizeWindows();
}

void pxThumbnailContainerWindow::OnThumbnailSelect(wxThumbnailEvent& event)
{
    if (event.GetId() != m_thumbnailCtrl->GetId())
    {
        event.Skip();
        return;
    }

    int n = event.GetIndex();
    if (n == -1)
        n = m_thumbnailCtrl->GetSelection();

    if (n != -1)
    {
        pxCachedImageThumbnailItem* item = wxDynamicCast(m_thumbnailCtrl->GetItem(n), pxCachedImageThumbnailItem);
        if (item)
        {
            pxDocument* child = GetView()->GetDocument()->FindChildByUniqueId(item->GetId());
            if (child)
            {
                pxGetProjectManager().DisplayDocument(child, true);
            }
        }
    }
}

/*

  Do we want to be able to specify the HTML window size and position?
  Or just make it big enough for the content.

  If there are thumbnails, we could hide the thumbnail control and
  position the HTML window accordingly.

  Or could just assume a strip at the top with pretty much
  fixed height. After all, this isn't the first window that
  is seen as the app starts, so doesn't have to be that pretty.

  */

void pxThumbnailContainerWindow::SizeWindows()
{
    pxThumbnailFolderDocument* doc = NULL;
    if (GetView())
        doc = wxDynamicCast(GetView()->GetDocument(), pxThumbnailFolderDocument);

    if (m_htmlWindow && m_thumbnailCtrl && doc)
    {
        wxSize clientSize = GetClientSize();
        pxThumbnailFolderTemplate* folderTemplate = GetTemplate();

        wxSize maxHtmlSize = wxSize(100000, 100000);
        wxSize minHtmlSize = wxSize(-1, -1);
        int minBorder = 0;
        int verticalAlignment = doc->GetVerticalAlignment();

        if (folderTemplate)
        {
            maxHtmlSize = HiDPI::Scale(folderTemplate->GetMaxHtmlSize(), this);
            minHtmlSize = HiDPI::Scale(folderTemplate->GetMinHtmlSize(), this);
            minBorder = folderTemplate->GetMinHtmlBorderSize();
            if (verticalAlignment == pxFOLDER_ALIGNMENT_DEFAULT)
                verticalAlignment = folderTemplate->GetVerticalAlignment();
        }

        if (verticalAlignment == pxFOLDER_ALIGNMENT_DEFAULT)
            verticalAlignment = pxFOLDER_ALIGNMENT_TOP;

        /* How do we want to cope with different display styles?

        1. Narrow HTML strip with thumbnails underneath.
        2. Large HTML page (for example root page of W.C.) with or without thumbnails underneath.
        
        Trouble is that the old style actually looked OK when there were just
        links. So could continue with that, but have optional thumbnail
        control - set this in template. Also, if no thumbnails,
        then hide control anyway.

        Put thumbnail under HTML, same width - take borders into account.

        If HTML height is specified, use. If not, use HTML representation height,
        but leave room for thumbnail control if shown (have minimum thumbnail control
        height).

        What about alignment? Ignore if we are showing the thumbnail.

        */

        wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());
        actualSize.y += HiDPI::Scale(18, this);

        bool displayThumbnailCtrl = (m_thumbnailCtrl->GetCount() > 0) /* || doc->UsingThumbnails() */;
        m_thumbnailCtrl->Show(displayThumbnailCtrl);

        wxSize htmlSize = maxHtmlSize;

        // Width for HTML or thumbnail control
        if ((htmlSize.x == -1) || (htmlSize.x > (clientSize.x - 2*minBorder)))
            htmlSize.x = clientSize.x - 2*minBorder;

        wxSize thumbnailCtrlSize;

        wxPoint htmlPos;
        wxPoint thumbnailCtrlPos;

        htmlPos.x = (clientSize.x - htmlSize.x)/2; // centre if necessary
        thumbnailCtrlPos.x = htmlPos.x;

        thumbnailCtrlSize.x = htmlSize.x;

        // Now calculate heights of controls

        if (displayThumbnailCtrl)
        {
            int minimumThumbnailHeight = 60;
            int totalAvailableHeight = clientSize.y - 2*minBorder;
            
            if (minHtmlSize.y != -1)
                htmlSize.y = minHtmlSize.y;
            else
                htmlSize.y = actualSize.y;

            if ((htmlSize.y + minimumThumbnailHeight) > totalAvailableHeight)
                htmlSize.y = totalAvailableHeight - minimumThumbnailHeight;

            thumbnailCtrlSize.y = totalAvailableHeight - htmlSize.y;
            if (thumbnailCtrlSize.y <= 0 || htmlSize.y <= 0)
            {
                thumbnailCtrlSize.y = totalAvailableHeight/2;
                htmlSize.y = totalAvailableHeight/2;
            }
            thumbnailCtrlPos.y = minBorder + htmlSize.y;
        }
        else
        {
            // First calculate size to fit in window
            if ((htmlSize.y == -1) || (htmlSize.y > (clientSize.y - 2*minBorder)))
                htmlSize.y = clientSize.y - 2*minBorder;

            // Then check if a min size specified...
            if (minHtmlSize.y != -1 && (minHtmlSize.y < htmlSize.y))
                htmlSize.y = minHtmlSize.y;
            // ...else use actual HTML content size if it will fit in the window
            else if (actualSize.y < htmlSize.y)
                htmlSize.y = actualSize.y;

            htmlPos.y = (clientSize.y - htmlSize.y)/2;
            
            if (verticalAlignment & pxFOLDER_ALIGNMENT_TOP)
            {
                htmlPos.y = 0;
                htmlSize.y = clientSize.y;
            }
        }

        m_htmlWindow->SetSize(wxRect(htmlPos, htmlSize));

        if (displayThumbnailCtrl)
            m_thumbnailCtrl->SetSize(wxRect(thumbnailCtrlPos, thumbnailCtrlSize));
    }
}

void pxThumbnailContainerWindow::OnIdle(wxIdleEvent& event)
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

void pxThumbnailContainerWindow::OnColourChange(wxSysColourChangedEvent& event)
{
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    RefreshWindow();

    event.Skip();
}

// Refresh the window in case settings changed
void pxThumbnailContainerWindow::RefreshWindow()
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

    SizeWindows();

    Refresh();
}

/*!
 * pxCachedImageThumbnailItem
 */

IMPLEMENT_CLASS(pxCachedImageThumbnailItem, wxImageThumbnailItem)

/// Load the thumbnail
bool pxCachedImageThumbnailItem::Load(wxThumbnailCtrl* ctrl, bool forceLoad)
{
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = NULL;
    if (GetImageCache() && GetImageCache()->IsEnabled())
        cacheItem = GetImageCache()->FindCacheItem(GetId());
    
    if (cacheItem)
    {
        wxImage image;

        cacheItem->m_imageBlock.Load(image);
        if (image.Ok())
        {
            wxBitmap bitmap = image;
            GetCachedBitmap() = bitmap;
        }
    }

    return true;
}
