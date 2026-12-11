/////////////////////////////////////////////////////////////////////////////
// Name:        browser.cpp
// Purpose:     Implements file browser classes
// Author:      Julian Smart
// Modified by:
// Created:     23/3/2000
// RCS-ID:      $Id: browser.cpp,v 1.7 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/dcbuffer.h"
#include "wx/statline.h"
#include "wx/filefn.h"
#include "wx/settings.h"

#include "uiutils/uiutils.h"
#include "filebrowser/browser.h"
#include "core/wxcompat.h"

DEFINE_EVENT_TYPE(wxEVT_COMMAND_FILE_BROWSER_SELECTION_CHANGED)
IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserEvent, wxNotifyEvent)
/*
 * wxFileBrowserPreviewWindow
 * This class implements the window on which previews are drawn.
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserPreviewWindow, wxScrolledWindow)

BEGIN_EVENT_TABLE(wxFileBrowserPreviewWindow, wxScrolledWindow)
    EVT_PAINT(wxFileBrowserPreviewWindow::OnPaint)
    EVT_ERASE_BACKGROUND(wxFileBrowserPreviewWindow::OnEraseBackground)
    EVT_SIZE(wxFileBrowserPreviewWindow::OnSize)
    EVT_MOUSE_EVENTS(wxFileBrowserPreviewWindow::OnMouseEvent)
END_EVENT_TABLE()

wxFileBrowserPreviewWindow::wxFileBrowserPreviewWindow()
{
}

wxFileBrowserPreviewWindow::~wxFileBrowserPreviewWindow()
{
}

void wxFileBrowserPreviewWindow::Init()
{
}

bool wxFileBrowserPreviewWindow::Create(wxWindow* parent, wxWindowID id,
      const wxPoint& pos,
      const wxSize& sz,
      long style,
      const wxString& name)
{
    wxScrolledWindow::Create(parent, id, pos, sz, style|wxFULL_REPAINT_ON_RESIZE, name);
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    return TRUE;
}

void wxFileBrowserPreviewWindow::OnEraseBackground(wxEraseEvent& event)
{
}

// Draw the background
void wxFileBrowserPreviewWindow::DrawBackground(wxDC& dc)
{
    wxColour colour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxBrush brush(colour, wxBRUSHSTYLE_SOLID);

    // Draw a grey background to indicate it's blank preview
    dc.SetBackground(brush);
    dc.Clear();
}

void wxFileBrowserPreviewWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this);
    PrepareDC(dc);

    DrawBackground(dc);

#if wxUSE_BACKINGBITMAP
    DrawPreview(dc);
#else
    DrawPreview(dc, m_previewFilename);
#endif
}

void wxFileBrowserPreviewWindow::OnSize(wxSizeEvent& event)
{
    event.Skip();
#if 0
    // Do we re-render preview? No, just recenter for now.
    wxClientDC dc(this);
    PrepareDC(dc);

    dc.Clear();

#if wxUSE_BACKINGBITMAP
    DrawPreview(dc);
#else
    DrawPreview(dc, m_previewFilename);
#endif
#endif
}

void wxFileBrowserPreviewWindow::OnMouseEvent(wxMouseEvent& event)
{
    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    if (event.LeftDown())
    {
        wxString sel = fileBrowser->GetSelection();
        if (!sel.IsEmpty())
        {
            wxFileBrowserPlugin* plugin = fileBrowser->FindPlugin(sel);
            if (plugin)
            {
                plugin->OnLeftClickPreview(fileBrowser, sel, event.GetPosition());
            }
        }
    }
    else if (event.LeftDClick())
    {
        wxString sel = fileBrowser->GetSelection();
        if (!sel.IsEmpty())
        {
            wxFileBrowserPlugin* plugin = fileBrowser->FindPlugin(sel);
            if (plugin)
            {
                plugin->OnDLeftClickPreview(fileBrowser, sel, event.GetPosition());
            }
        }
    }
    else if (event.RightDown())
    {
        wxString sel = fileBrowser->GetSelection();
        if (!sel.IsEmpty())
        {
            wxFileBrowserPlugin* plugin = fileBrowser->FindPlugin(sel);
            if (plugin)
            {
                plugin->OnRightClickPreview(fileBrowser, sel, event.GetPosition());
            }
        }
    }
}

// Render the preview into the backing store
#if wxUSE_BACKINGBITMAP
bool wxFileBrowserPreviewWindow::RenderPreview(const wxString& filename, wxFileBrowserPlugin* plugin, wxFileBrowserCacheItem** cacheItem)
{
    wxBusyCursor busy;

    m_previewFilename = wxFileNameFromPath(filename);

    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    // Assume only single-file previewing for now
    wxSize previewSize = fileBrowser->GetSingleFilePreviewSize();

    if (!m_backingBitmap.Ok() ||
        ((m_backingBitmap.GetWidth() != previewSize.x) || (m_backingBitmap.GetHeight() != previewSize.y)))
    {
        m_backingBitmap = wxBitmap(previewSize.x, previewSize.y);
    }

    bool success = TRUE;

    wxMemoryDC dc;
    dc.SelectObject(m_backingBitmap);
    dc.SetBackground(*wxWHITE_BRUSH);
    dc.Clear();

    if (!plugin->RenderPreview(fileBrowser, filename, dc, wxRect(0, 0, previewSize.x, previewSize.y),
        cacheItem))
    {
        // What to do if it fails?
        success = FALSE;
    }

    dc.SelectObject(wxNullBitmap);

    return success;
}

// Render a blank preview
bool wxFileBrowserPreviewWindow::RenderBlankPreview()
{
    m_previewFilename = wxEmptyString;

    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    // Assume only single-file previewing for now
    wxSize previewSize = fileBrowser->GetSingleFilePreviewSize();

    if (!m_backingBitmap.Ok() ||
        ((m_backingBitmap.GetWidth() != previewSize.x) || (m_backingBitmap.GetHeight() != previewSize.y)))
    {
        m_backingBitmap = wxBitmap(previewSize.x, previewSize.y);
    }

    wxMemoryDC dc;
    dc.SelectObject(m_backingBitmap);

    wxColour colour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxBrush brush(colour, wxBRUSHSTYLE_SOLID);

    // Draw a grey background to indicate it's blank preview
    dc.SetBackground(brush);
    dc.Clear();

    dc.SelectObject(wxNullBitmap);

    return TRUE;
}

// Draw the preview stored in the backing bitmap
// TODO: cope with scrollable, multiple previews in the window
void wxFileBrowserPreviewWindow::DrawPreview(wxDC& dc)
{
    if (!m_backingBitmap.Ok())
        return;

    // TODO: description region? Or maybe make filename region big enough.
    wxRect previewRect, filenameRect, minRect;
    DetermineRegions(previewRect, filenameRect, minRect, wxPoint(0, 0));

    int x = wxMax(previewRect.width - m_backingBitmap.GetWidth(), 0) / 2 + previewRect.x;
    int y = wxMax(previewRect.height - m_backingBitmap.GetHeight(), 0) / 2 + previewRect.y;

    dc.DrawBitmap(m_backingBitmap, x, y);

    DrawFilename(dc, m_previewFilename, filenameRect);
}
#else
// Draw the preview on to the preview window
bool wxFileBrowserPreviewWindow::DrawPreview(wxDC& dc, const wxString& filename)
{
    wxBusyCursor busy;

    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    // We're not initialised properly yet
    if (!fileBrowser->GetCache())
        return FALSE;

    wxFileBrowserPlugin* plugin = fileBrowser->FindPlugin(filename);
    if (!plugin)
        return FALSE;

    wxFileBrowserCacheItem* cacheItem = fileBrowser->GetCache()->FindItem(filename);
    wxFileBrowserCacheItem* oldItem = cacheItem;
    
//    m_previewFilename = wxFileNameFromPath(filename);

    wxRect previewRect, filenameRect, minRect;
    DetermineRegions(previewRect, filenameRect, minRect, wxPoint(0, 0));

    bool success = TRUE;

    if (!plugin->RenderPreview(fileBrowser, filename, dc, previewRect,
        & cacheItem))
    {
        // What to do if it fails?
        success = FALSE;
    }

    if (success)
    {
        // If the plugin returns a different object, it indicates that the
        // old cache item should be replaced with the new one.
        if (!oldItem && cacheItem)
        {
            fileBrowser->GetCache()->AddItem(cacheItem);
        }
        else if (oldItem && cacheItem && (oldItem != cacheItem))
        {
            fileBrowser->GetCache()->RemoveItem(oldItem);
            fileBrowser->GetCache()->AddItem(cacheItem);
        }
    }

    DrawFilename(dc, wxFileNameFromPath(filename), filenameRect);

    return success;
}
#endif

// Draw the filename
void wxFileBrowserPreviewWindow::DrawFilename(wxDC& dc, const wxString& previewFilename, const wxRect& filenameRect)
{
    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    wxFileBrowserPlugin* plugin = fileBrowser->FindPlugin(previewFilename);
    if (plugin)
    {
        if (plugin->DrawFilename(fileBrowser, previewFilename, dc, filenameRect))
            return;
    }

    // Fall-back if the plugin hasn't handled it

    if (previewFilename.IsEmpty())
        return;

    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));

    wxCoord w, h;

    dc.GetTextExtent(previewFilename, & w, & h);
    dc.SetClippingRegion(filenameRect.x, filenameRect.y, filenameRect.width, filenameRect.height);

    int x = wxMax(filenameRect.width - w, 0) / 2 + filenameRect.x;
    int y = wxMax(filenameRect.height - h, 0) / 2 + filenameRect.y;
    dc.DrawText(previewFilename, x, y);

    dc.DestroyClippingRegion();
}

// Determine regions to draw preview and filename
bool wxFileBrowserPreviewWindow::DetermineRegions(wxRect& previewRect, wxRect& filenameRect,
                                                  wxRect& minRect, const wxPoint& previewAddress)
{
    wxFileBrowserWindow* fileBrowser = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxFileBrowserWindow)))
        p = p->GetParent();
    fileBrowser = (wxFileBrowserWindow*) p;

    wxASSERT( (fileBrowser != NULL) );

    // TODO: how do we do this for multiple files? will need to specify the row/col.
    // (previewAddress)

    wxSize sz = GetClientSize();
    wxSize pvSize = fileBrowser->GetSingleFilePreviewSize() ; // TODO: allow for multiple file preview

    // We centre the preview-plus-filename. The filename is directly below
    // the preview image.

    // Fixed height for the filename
    int filenameHeight = HiDPI::Scale(30, this);

    // Margin between the window border and preview area
    int margin = HiDPI::Scale(5, this);

    int totalHeight = pvSize.y + margin + filenameHeight;

    previewRect.x = wxMax(((sz.x - pvSize.x)/2), 0);
    previewRect.y = wxMax(((sz.y - totalHeight)/2), 0);
    previewRect.width = pvSize.x;
    previewRect.height = pvSize.y;

    filenameRect.x = margin;
    filenameRect.y = previewRect.y + previewRect.height + margin;
    filenameRect.width = sz.x - (2*margin);
    filenameRect.height = filenameHeight;

#if 0
    previewRect.x = margin; previewRect.y = margin;
    previewRect.width = sz.x - margin*2;

    previewRect.height = sz.y - filenameHeight - margin*3;

    filenameRect.x = previewRect.x;
    filenameRect.y = previewRect.height + margin*2;
    filenameRect.width = previewRect.width;
    filenameRect.height = filenameHeight;
#endif

    minRect.x = 0;
    minRect.y = 0;
    minRect.width = pvSize.x + 2*margin;
    minRect.height = totalHeight + 2*margin;

    return TRUE;
}

/*
 * wxFileBrowserWindow
 * This class implements the whole browser window, incorporating
 * an optional directory browser window and a preview browser window.
 * Should there also be an optional control window, for arbitrary
 * application-specific controls? Or just make do with custom
 * right-click menus.
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserWindow, wxSplitterWindow)

BEGIN_EVENT_TABLE(wxFileBrowserWindow, wxSplitterWindow)
    EVT_TREE_SEL_CHANGED(-1, wxFileBrowserWindow::OnTreeSelChanged)
END_EVENT_TABLE()

wxFileBrowserWindow::wxFileBrowserWindow()
{
    Init();
}

wxFileBrowserWindow::~wxFileBrowserWindow()
{
    Clear();
}

bool wxFileBrowserWindow::Create(wxWindow* parent, wxWindowID id,
      const wxPoint& pos,
      const wxSize& sz,
      long style,
      long styleEx,
      const wxString& filter,
      int filterIndex,
      wxFileBrowserCacheBase* cache,
      wxFileBrowserWindowFactory* factory,
      const wxString& name)
{
    long style2 = style;
    if (styleEx & wxBR_HIDE_SASH)
        style2 |= wxSP_NOSASH;

    if (!wxSplitterWindow::Create(parent, id, pos, sz, style, name))
        return FALSE;

    m_cache = NULL;
    m_filter = filter;
    m_filterIndex = filterIndex;
    m_windowFactory = factory;
    if (!m_windowFactory)
        m_windowFactory = new wxFileBrowserWindowFactory;
    m_extraStyle = styleEx;
    m_dirCtrl = m_windowFactory->CreateDirWindow(this, styleEx, filter, filterIndex);

    wxWindow* containerWindow = m_windowFactory->CreatePreviewContainerWindow(this, styleEx);
    m_fileBrowserPreviewWindow = m_windowFactory->CreatePreviewWindow((containerWindow == 0) ? this : containerWindow, styleEx);
    if (containerWindow)
        m_previewContainerWindow = containerWindow;
    else
        m_previewContainerWindow = m_fileBrowserPreviewWindow;

    m_dirCtrl->SetHelpText(_("Shows files and folders."));
    m_fileBrowserPreviewWindow->SetHelpText(_("Shows a preview of the selected file."));

    SplitVertically(m_dirCtrl, m_previewContainerWindow, HiDPI::Scale(200, this));

    if (cache)
    {
        m_cache = cache;
        m_deleteCache = FALSE;
    }
    else
    {
        m_cache = new wxFileBrowserCache;
        m_deleteCache = TRUE;
    }

    return TRUE;
}

void wxFileBrowserWindow::Init()
{
    m_previewMode = wxBR_NORMAL_PREVIEW;
    m_extraStyle = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW;
    m_dirCtrl = NULL;
    m_fileBrowserPreviewWindow = NULL;
    m_cache = NULL;
    m_deleteCache = FALSE;
    m_windowFactory = NULL;
    m_previewContainerWindow = NULL;
    m_singlePreviewSize = HiDPI::Scale(wxSize(200, 200), NULL);
    m_multiplePreviewSize = HiDPI::Scale(wxSize(100, 100), NULL);
    m_filter = wxEmptyString;
    m_filterIndex = 0;

    // TODO: probably we want to make this configurable by the app.
    AddBrowserPlugin(new wxFileBrowserPluginDefault);
}

void wxFileBrowserWindow::Clear()
{
    wxObjectList::compatibility_iterator node = m_previewPlugins.GetFirst();
    while (node)
    {
        wxFileBrowserPlugin* plugin = (wxFileBrowserPlugin*) node->GetData();
        delete plugin;

        node = node->GetNext();
    }
    m_previewPlugins.Clear();

    if (m_deleteCache)
    {
        delete m_cache;
        m_cache = NULL;
    }
    delete m_windowFactory;
    m_windowFactory = NULL;
}

void wxFileBrowserWindow::AddBrowserPlugin(wxFileBrowserPlugin* plugin)
{
    m_previewPlugins.Append(plugin);
}

// Returns the current full pathname, or the empty string if no file is currently selected.
wxString wxFileBrowserWindow::GetSelection() const
{
    return m_dirCtrl->GetFilePath();
}

// Returns the current full folder name
wxString wxFileBrowserWindow::GetDirSelection() const
{
    return m_dirCtrl->GetPath();
}

// Sets the current selection
void wxFileBrowserWindow::SetSelection(const wxString& filename)
{
    m_dirCtrl->SetPath(filename);
}

// Sets the current directory
void wxFileBrowserWindow::SetDirSelection(const wxString& dir)
{
    m_dirCtrl->SetPath(dir);
}

wxFileBrowserPlugin* wxFileBrowserWindow::FindPlugin(const wxString& filename) const
{
    // Go backwards, since the catch-all was added first.
    wxObjectList::compatibility_iterator node = m_previewPlugins.GetLast();
    while (node)
    {
        wxFileBrowserPlugin* plugin = (wxFileBrowserPlugin*) node->GetData();
        if (plugin->RecogniseFileType((wxFileBrowserWindow*) this, filename))
            return plugin;

        node = node->GetPrevious();
    }
    return (wxFileBrowserPlugin*) NULL;
}

void wxFileBrowserWindow::OnTreeSelChanged(wxTreeEvent& event)
{
    if (!m_dirCtrl || !m_dirCtrl->GetTreeCtrl())
        return;
    
    wxTreeItemId id = event.GetItem();
    if (id)
    {
        wxDirItemDataEx* data = (wxDirItemDataEx*) m_dirCtrl->GetTreeCtrl()->GetItemData(id);
        if (!m_currentFilename.IsEmpty())
        {
            wxFileBrowserPlugin* plugin = FindPlugin(m_currentFilename);
            if (plugin)
            {
                plugin->OnDeselectFile(this, m_currentFilename);
            }
        }

        wxFileBrowserCacheItem* cacheItem = NULL;
        if (data && !data->m_isDir)
        {
            wxString path(data->m_path);
            
            m_currentFilename = path;

            bool rendered = FALSE;
            wxFileBrowserPlugin* plugin = FindPlugin(path);
            if (plugin)
            {
                plugin->OnSelectFile(this, path);
                cacheItem = GetCache()->FindItem(path);
                
                GetFileBrowserPreviewWindow()->SetPreviewFilename(path);
#if wxUSE_BACKINGBITMAP
                wxFileBrowserCacheItem* oldItem = cacheItem;
                rendered = GetFileBrowserPreviewWindow()->RenderPreview(path, plugin, & cacheItem);

                if (rendered)
                {
                    // If the plugin returns a different object, it indicates that the
                    // old cache item should be replaced with the new one.
                    if (!oldItem && cacheItem)
                    {
                        GetCache()->AddItem(cacheItem);
                    }
                    else if (oldItem && cacheItem && (oldItem != cacheItem))
                    {
                        GetCache()->RemoveItem(oldItem);
                        GetCache()->AddItem(cacheItem);
                    }
                }
#endif
            }
            else
                GetFileBrowserPreviewWindow()->SetPreviewFilename(wxEmptyString);


#if wxUSE_BACKINGBITMAP
            if (!rendered)
            {
                GetFileBrowserPreviewWindow()->RenderBlankPreview();
            }
#endif
            wxRect previewRect, filenameRect, minRect;
            GetFileBrowserPreviewWindow()->DetermineRegions(previewRect, filenameRect, minRect, wxPoint(0, 0));
            
            int unitSize = 10;
            GetFileBrowserPreviewWindow()->SetScrollbars(unitSize, unitSize, minRect.width/unitSize, minRect.height/unitSize);

            GetFileBrowserPreviewWindow()->Refresh();
            
            wxFileBrowserEvent browserEvent(wxEVT_COMMAND_FILE_BROWSER_SELECTION_CHANGED,
                GetId(), FALSE, cacheItem);
            browserEvent.SetString(m_currentFilename);
            GetEventHandler()->ProcessEvent(browserEvent);
        }
        else
        {
#if wxUSE_BACKINGBITMAP
            GetFileBrowserPreviewWindow()->RenderBlankPreview();
#endif
            GetFileBrowserPreviewWindow()->SetPreviewFilename(wxEmptyString);

            wxRect previewRect, filenameRect, minRect;
            GetFileBrowserPreviewWindow()->DetermineRegions(previewRect, filenameRect, minRect, wxPoint(0, 0));
            
            int unitSize = 10;
            GetFileBrowserPreviewWindow()->SetScrollbars(unitSize, unitSize, minRect.width/unitSize, minRect.height/unitSize);

            GetFileBrowserPreviewWindow()->Refresh();
            
            wxFileBrowserEvent browserEvent(wxEVT_COMMAND_FILE_BROWSER_SELECTION_CHANGED, GetId(), (data && data->m_isDir), cacheItem);
            if (data && data->m_isDir)
                browserEvent.SetString(data->m_path);
            else
                browserEvent.SetString(wxEmptyString);
            GetEventHandler()->ProcessEvent(browserEvent);
        }
    }
}

void wxFileBrowserWindow::SetFilter(const wxString& filter)
{
    m_filter = filter;
    if (GetDirCtrl())
        GetDirCtrl()->SetFilter(filter);
}

void wxFileBrowserWindow::SetFilterIndex(int filterIndex)
{
    m_filterIndex = filterIndex;
    if (GetDirCtrl())
        GetDirCtrl()->SetFilterIndex(filterIndex);
}

// Position and size subwindows: overridden.
// We want to give a bit more space to the left of the sash,
// to let it stand out.
void wxFileBrowserWindow::SizeWindows()
{
    wxSplitterWindow::SizeWindows();
#if 0
    int sashLeftSpacing = 6;

    int w, h;
    GetClientSize(&w, &h);

    if ( GetWindow1() && !GetWindow2() )
    {
        GetWindow1()->SetSize(GetBorderSize(), GetBorderSize(), w - 2*GetBorderSize(), h - 2*GetBorderSize());

    }
    else if ( GetWindow1() && GetWindow2() )
    {
        if (GetSplitMode() == wxSPLIT_VERTICAL)
        {
            int x1 = GetBorderSize();
            int y1 = GetBorderSize();
            int w1 = GetSashPosition() - GetBorderSize();
            int h1 = h - 2*GetBorderSize();

            int x2 = GetSashPosition() + GetSashSize();
            int y2 = GetBorderSize();
            int w2 = w - 2*GetBorderSize() - GetSashSize() - w1;
            int h2 = h - 2*GetBorderSize();

            GetWindow1()->SetSize(x1, y1, w1 - sashLeftSpacing, h1);
            GetWindow2()->SetSize(x2, y2, w2, h2);

        }
        else
        {
            GetWindow1()->SetSize(GetBorderSize(), GetBorderSize(),
                w - 2*GetBorderSize(), GetSashPosition() - GetBorderSize());
            GetWindow2()->SetSize(GetBorderSize(), GetSashPosition() + GetSashSize(),
                w - 2*GetBorderSize(), h - 2*GetBorderSize() - GetSashSize() - (GetSashPosition() - GetBorderSize()));

        }
    }
    // Need to erase and draw the sash again
    Refresh(TRUE);
/*
    wxClientDC dc(this);
    if ( GetBorderSize() > 0 )
        DrawBorders(dc);
    DrawSash(dc);
*/
    
    SetNeedUpdating(FALSE);
#endif
}

// Properties -- for custom controls to set/get.

wxVariant wxFileBrowserWindow::GetProperty(const wxString& name) const
{
    return m_properties.GetProperty(name);
}

void wxFileBrowserWindow::SetProperty(const wxString& name, const wxVariant& variant)
{
    m_properties.SetProperty(name, variant);
}

bool wxFileBrowserWindow::HasProperty(const wxString& name) const
{
    return m_properties.HasProperty(name);
}

void wxFileBrowserWindow::ClearProperties()
{
    m_properties.ClearProperties();
}

void wxFileBrowserWindow::AddProperty(const wxString& name)
{
    m_properties.AddProperty(name);
}

wxVariant* wxFileBrowserWindow::FindProperty(const wxString& name) const
{
    return m_properties.FindProperty(name);
}

/*
 * wxFileBrowserPlugin
 * Derive from this class and add objects to wxFileBrowserWindow
 */

IMPLEMENT_CLASS(wxFileBrowserPlugin, wxObject)

wxFileBrowserPlugin::wxFileBrowserPlugin()
{
}

wxFileBrowserPlugin::~wxFileBrowserPlugin()
{
}

// Renders the filename into the given device context.
// Must draw within the specified rect. You don't have to
// override this one.
bool wxFileBrowserPlugin::DrawFilename(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect)
{
    if (filename.IsEmpty())
        return TRUE;

    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));

    wxCoord w, h;

    dc.GetTextExtent(filename, & w, & h);
    dc.SetClippingRegion(rect.x, rect.y, rect.width, rect.height);

    int x = wxMax(rect.width - w, 0) / 2 + rect.x;
    int y = wxMax(rect.height - h, 0) / 2 + rect.y;
    dc.DrawText(filename, x, y);

    dc.DestroyClippingRegion();

    return TRUE;
}


/*
 * wxFileBrowserPluginDefault
 * A default, catch-all plugin. This will be the first on the plugin list, so
 * we must be careful to search the plugin list in reverse order.
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserPluginDefault, wxFileBrowserPlugin)

wxFileBrowserPluginDefault::wxFileBrowserPluginDefault()
{
}

wxFileBrowserPluginDefault::~wxFileBrowserPluginDefault()
{
}

// Returns TRUE if this file is recognised by the plugin.
bool wxFileBrowserPluginDefault::RecogniseFileType(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename)) const
{
    return TRUE;
}

// Renders a preview of the item into the given device context.
// Must draw within the specified rect.
bool wxFileBrowserPluginDefault::RenderPreview(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename), wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** WXUNUSED(cacheItem))
{
    // Just draw a cross on a grey background for now. We could use an icon later.
    dc.SetLogicalFunction(wxCOPY);

    wxColour faceColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxPen pen(faceColour, 1, wxPENSTYLE_SOLID);
    wxPen linePen(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT), 1, wxPENSTYLE_SOLID);
    wxBrush brush(faceColour, wxBRUSHSTYLE_SOLID);

    dc.SetPen(pen);
    dc.SetBrush(brush);
#if wxUSE_BACKINGBITMAP
    dc.DrawRectangle(rect.GetX(), rect.GetY(), rect.GetWidth()+1, rect.GetHeight()+1);
#endif
    dc.SetPen(linePen);
    dc.DrawLine(rect.GetX(), rect.GetY(), rect.GetRight(), rect.GetBottom());
    dc.DrawLine(rect.GetX(), rect.GetBottom(), rect.GetRight(), rect.GetY());

    return TRUE;
}

/*
 * wxBrowserPropertyTable
 * This class implements a table of properties that can be used
 * for custom values used by custom controls on the browser
 * window.
 */

//IMPLEMENT_DYNAMIC_CLASS(wxBrowserPropertyTable, wxList)

wxBrowserPropertyTable::wxBrowserPropertyTable()
{
}

wxBrowserPropertyTable::~wxBrowserPropertyTable()
{
    ClearProperties();
}

wxVariant wxBrowserPropertyTable::GetProperty(const wxString& name) const
{
    wxVariant* variant = FindProperty(name);
    if (variant)
        return *variant;
    else
        return wxNullVariant;
}

void wxBrowserPropertyTable::SetProperty(const wxString& name, const wxVariant& variant)
{
    wxVariant* variant1 = FindProperty(name);
    if (variant1)
    {
        (*variant1) = variant;
        variant1->SetName(name); // In case variant has no name and clears it
    }
    else
    {
        wxVariant* newVariant = new wxVariant(variant) ;
        newVariant->SetName(name);
        m_properties.Append(newVariant);
    }
}

bool wxBrowserPropertyTable::HasProperty(const wxString& name) const
{
    return (FindProperty(name) != (wxVariant*) NULL);
}

void wxBrowserPropertyTable::ClearProperties()
{
    wxObjectList::compatibility_iterator node = m_properties.GetFirst();
    while (node)
    {
        wxVariant* variant = (wxVariant*) node->GetData();
        delete variant;
        node = node->GetNext();
    }
    m_properties.Clear();
}

void wxBrowserPropertyTable::AddProperty(const wxString& name)
{
    if (!FindProperty(name))
    {
        wxVariant* newVariant = new wxVariant;
        newVariant->SetName(name);
        m_properties.Append(newVariant);
    }
}

wxVariant* wxBrowserPropertyTable::FindProperty(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_properties.GetFirst();
    while (node)
    {
        wxVariant* variant = (wxVariant*) node->GetData();
        if (variant->GetName() == name)
            return variant;
        node = node->GetNext();
    }
    return (wxVariant*) NULL;
}

/*
 * wxFileBrowserCacheBase: base class for cache implementations.
 */

IMPLEMENT_CLASS(wxFileBrowserCacheBase, wxObject)

/*
 * wxFileBrowserCache: default cache implementation.
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserCache, wxFileBrowserCacheBase)

void wxFileBrowserCache::ClearCache()
{
    m_cache.DeleteContents(TRUE);
    m_cache.Clear();
    m_cache.DeleteContents(FALSE);

    m_count = 0;
}

wxFileBrowserCacheItem* wxFileBrowserCache::FindItem(const wxString& filename)
{
    wxString filename2(filename);

#ifdef __WXMSW__
    // Assumption: filenames are still unique if lower-case.
    filename2.MakeLower();
#endif

    wxObjectList::compatibility_iterator node = m_cache.Find(filename2);
    if (node)
        return (wxFileBrowserCacheItem*) node->GetData();
    else
        return  NULL;
}

bool wxFileBrowserCache::AddItem(wxFileBrowserCacheItem* item)
{
    // Assumption: filenames are still unique if lower-case.
    wxString filename(item->GetFilename());

#ifdef __WXMSW__
    // Assumption: filenames are still unique if lower-case.
    filename.MakeLower();
#endif

    if (m_cache.GetCount() > (size_t) GetMaxCount())
    {
        // Pop the first one of the list
        wxObjectList::compatibility_iterator node = m_cache.GetFirst();
        if (node)
        {
            wxFileBrowserCacheItem* item2 = (wxFileBrowserCacheItem*) node->GetData();
            m_cache.DeleteNode(node);
            delete item2;
        }
    }
    else
        m_count ++;

    m_cache.Append(filename, item);

    return TRUE;
}

bool wxFileBrowserCache::RemoveItem(wxFileBrowserCacheItem* item)
{
    wxString filename(item->GetFilename());

#ifdef __WXMSW__
    filename.MakeLower();
#endif
    wxObjectList::compatibility_iterator node = m_cache.Find(filename);
    if (node)
    {
        wxFileBrowserCacheItem* item2 = (wxFileBrowserCacheItem*) node->GetData();
        if (item2)
        {
            wxASSERT( (item == item2) );
            m_cache.DeleteNode(node);
            delete item;
            m_count --;

            return TRUE;
        }
        else
            return FALSE;
    }
    else
        return FALSE;
}

/*
 * wxFileBrowserCacheItem. Derive from this class to store your own data
 * about a filename. Eventually we'll probably use streams to
 * allow a cache to be persistent.
 */

IMPLEMENT_CLASS(wxFileBrowserCacheItem, wxObject)

//// Utility functions

bool wxFileBrowserCacheItem::IsCacheUpToDate() const
{
    time_t theTime = wxFileModificationTime(m_filename);
    if ((m_fileModified == 0) || (theTime == m_fileModified))
        return TRUE;
    else
        return FALSE;
}

void wxFileBrowserCacheItem::SetModifiedTime()
{
    m_fileModified = wxFileModificationTime(m_filename);
}

/*
 * wxFileBrowserWindowFactory
 * Allows an application to override the default
 * window classes
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserWindowFactory, wxObject)

wxFileBrowserDirCtrl* wxFileBrowserWindowFactory::CreateDirWindow(wxWindow* parent, long styleEx,
    const wxString& filter, int filterIndex)
{
#ifdef __WXMAC__
    long borderStyle = wxSUNKEN_BORDER;
#else
    long borderStyle = wxNO_BORDER;
#endif
    long dirStyle = wxDIRCTRL_SELECT_FIRST|borderStyle|wxDIRCTRL_3D_INTERNAL;
    dirStyle |= ((styleEx & wxBR_SHOW_FILES) == 0) ? wxDIRCTRL_DIR_ONLY : 0 ;
    dirStyle |= ((styleEx & wxBR_SHOW_FILTERS) != 0) ? wxDIRCTRL_SHOW_FILTERS : 0 ;

    wxFileBrowserDirCtrl* ctrl = new wxFileBrowserDirCtrl(parent, idFILE_BROWSER_DIRCTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize,
        dirStyle, filter, filterIndex);
    ctrl->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    return ctrl;
}

wxFileBrowserPreviewWindow* wxFileBrowserWindowFactory::CreatePreviewWindow(wxWindow* parent, long styleEx)
{
    long style = wxNO_BORDER;

    return new wxFileBrowserPreviewWindow(parent, idFILE_BROWSER_PREVIEW_WINDOW,
        wxDefaultPosition, wxDefaultSize, style);
}

wxWindow* wxFileBrowserWindowFactory::CreatePreviewContainerWindow(wxWindow* parent, long styleEx)
{
    // Return NULL: just use the preview window.
    return NULL;
}


/*
 * wxFileBrowserDialog. A ready-made dialog box for you to use.
 */

IMPLEMENT_CLASS(wxFileBrowserDialog, wxDialog)

BEGIN_EVENT_TABLE(wxFileBrowserDialog, wxDialog)
//    EVT_CHOICE(idFILE_BROWSER_FILTER, wxFileBrowserDialog::OnSelFilter)
    EVT_BUTTON(wxID_OK, wxFileBrowserDialog::OnOK)
    EVT_SIZE(wxFileBrowserDialog::OnSize)
    EVT_ACTIVATE(wxFileBrowserDialog::OnActivate)
    EVT_IDLE(wxFileBrowserDialog::OnIdle)
END_EVENT_TABLE()

void wxFileBrowserDialog::Init()
{
    m_fileBrowserWindow = NULL;
    //m_filterList = NULL;
    m_browserWindowSize = HiDPI::Scale(wxSize(450, 250), NULL);
    m_initiallyShown = FALSE;
}

bool wxFileBrowserDialog::Create(wxWindow* parent, const wxString& title,
        const wxString& message,
        const wxPoint& pos,
        const wxSize& size,
        long style,
        long styleEx,
        const wxString& filter,
        int filterIndex,
        wxFileBrowserCacheBase* cache,
        wxFileBrowserWindowFactory* factory)
{
    if (!wxDialog::Create(parent, idFILE_BROWSER_DIALOG, title, pos, size, wxRESIZE_BORDER|style))
        return FALSE;

    wxStaticText* staticTextCtrl = NULL;
    if (!message.IsEmpty())
        staticTextCtrl = new wxStaticText(this, -1, message, wxDefaultPosition, wxDefaultSize, 0);

    wxFileBrowserWindow* browserWindow = CreateBrowserWindow(this, idFILE_BROWSER_WINDOW,
        wxDefaultPosition, m_browserWindowSize, wxNO_BORDER | wxSP_3DSASH | wxSP_LIVE_UPDATE | wxCLIP_CHILDREN, styleEx,
        filter, filterIndex, cache, factory, wxT("fileBrowserWindow"));
    if (browserWindow)
    {
        m_fileBrowserWindow = browserWindow;
    }
    else
    {
        return FALSE;
    }
    
    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );
    wxBoxSizer *buttonSizer = new wxBoxSizer( wxHORIZONTAL );

    wxButton* okButton, *cancelButton;

#ifdef __WXMAC__
    buttonSizer->Add(
        (cancelButton = new wxButton( this, wxID_CANCEL, _("Cancel") )),
        0,           // make horizontally unstretchable
        wxALL,       // make border all around (implicit top alignment)
        HiDPI::Scale(8, this) );        // set border width
    buttonSizer->Add(
        (okButton = new wxButton( this, wxID_OK, _("OK") )),
        0,           // make horizontally unstretchable
        wxALL,       // make border all around (implicit top alignment)
        HiDPI::Scale(8, this) );        // set border width
#else
    buttonSizer->Add(
        (okButton = new wxButton( this, wxID_OK, _("OK") )),
        0,           // make horizontally unstretchable
        wxALL,       // make border all around (implicit top alignment)
        HiDPI::Scale(8, this) );        // set border width
    buttonSizer->Add(
        (cancelButton = new wxButton( this, wxID_CANCEL, _("Cancel") )),
        0,           // make horizontally unstretchable
        wxALL,       // make border all around (implicit top alignment)
        HiDPI::Scale(8, this) );        // set border width
#endif

    okButton->SetHelpText(_("Confirms the current selection."));
    cancelButton->SetHelpText(_("Cancels the dialog."));

    OnAddCustomButtons(buttonSizer);
   
    // If we have a message, add it to the sizer
    if (staticTextCtrl)
    {
        topSizer->Add(
            staticTextCtrl,
            0,
            wxEXPAND | wxALL,
            HiDPI::Scale(8, this) );         // set border width
        topSizer->Add(
            new wxStaticLine(this, -1),
            0, wxGROW | wxLEFT | wxRIGHT, HiDPI::Scale(10, this));
    }

    topSizer->Add(
        browserWindow,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        HiDPI::Scale(8, this) );         // set border width

    topSizer->Add(
            new wxStaticLine(this, -1),
            0, wxGROW | wxLEFT | wxRIGHT, HiDPI::Scale(10, this));
    
    topSizer->Add(
        buttonSizer,
        0,                // make vertically unstretchable
        wxALIGN_CENTER ); // no border and centre horizontally

    okButton->SetDefault();
    
    SetAutoLayout( TRUE );     // tell dialog to use sizer
    SetSizer( topSizer );      // actually set the sizer

    topSizer->Fit( this );            // set size to minimum size as calculated by the sizer
    Centre(wxCENTRE_ON_SCREEN|wxBOTH);

    //topSizer->SetSizeHints( this );   // set size hints to honour mininum size
    Layout();

    return TRUE;
}

// Override this if you wish to create a different browser window class
wxFileBrowserWindow* wxFileBrowserDialog::CreateBrowserWindow(wxWindow* parent, wxWindowID id,
      const wxPoint& pos,
      const wxSize& sz,
      long style,
      long styleEx,
      const wxString& filter,
      int filterIndex,
      wxFileBrowserCacheBase* cache,
      wxFileBrowserWindowFactory* factory,
      const wxString& name)
{
    return new wxFileBrowserWindow(parent, id, pos, sz, style, styleEx, filter, filterIndex, cache, factory, name);
}

int wxFileBrowserDialog::ShowModal()
{
    m_initiallyShown = TRUE;
    int ans = wxDialog::ShowModal();
    m_initiallyShown = FALSE;

    return ans;
}

// Get the current file selection, if any
wxString wxFileBrowserDialog::GetSelection() const
{
    wxASSERT( m_fileBrowserWindow );
    return m_fileBrowserWindow->GetSelection();
}

void wxFileBrowserDialog::SetSelection(const wxString& filename)
{
    wxASSERT( m_fileBrowserWindow );
    m_fileBrowserWindow->SetSelection(filename);
}

// Set the current directory
void wxFileBrowserDialog::SetDirSelection(const wxString& dir)
{
    wxASSERT( m_fileBrowserWindow );
    m_fileBrowserWindow->SetDirSelection(dir);
}

// Sets the size of the browser (splitter) window,
// and resizes the dialog accordingly.
void wxFileBrowserDialog::SetBrowserSize(const wxSize& size)
{
    m_browserWindowSize = size;

    if (GetFileBrowserWindow())
    {
        GetSizer()->SetItemMinSize(GetFileBrowserWindow(), size.x, size.y);
        GetSizer()->Fit(this);
        Centre(wxCENTRE_ON_SCREEN|wxBOTH);
    }

}

// Properties -- for custom controls to set/get.

wxVariant wxFileBrowserDialog::GetProperty(const wxString& name) const
{
    wxASSERT ( m_fileBrowserWindow );

    return m_fileBrowserWindow->GetProperty(name);
}

void wxFileBrowserDialog::SetProperty(const wxString& name, const wxVariant& variant)
{
    wxASSERT ( m_fileBrowserWindow );

    m_fileBrowserWindow->SetProperty(name, variant);
}

bool wxFileBrowserDialog::HasProperty(const wxString& name) const
{
    wxASSERT ( m_fileBrowserWindow );

    return m_fileBrowserWindow->HasProperty(name);
}

void wxFileBrowserDialog::ClearProperties()
{
    wxASSERT ( m_fileBrowserWindow );

    m_fileBrowserWindow->ClearProperties();
}

void wxFileBrowserDialog::AddProperty(const wxString& name)
{
    wxASSERT ( m_fileBrowserWindow );

    m_fileBrowserWindow->AddProperty(name);
}

wxVariant* wxFileBrowserDialog::FindProperty(const wxString& name) const
{
    wxASSERT ( m_fileBrowserWindow );

    return m_fileBrowserWindow->FindProperty(name);
}

void wxFileBrowserDialog::OnAddCustomButtons(wxBoxSizer* sizer)
{
    // Do nothing
}

/*
void wxFileBrowserDialog::FillFilterList(const wxString& filter, int defaultFilter)
{
    if (!m_filterList)
        return;

    m_filterList->Clear();
    wxArrayString descriptions, filters;
    size_t n = (size_t) GetFileBrowserWindow()->GetDirCtrl()->ParseFilter(filter, filters, descriptions);

    if (n > 0 && defaultFilter < (int) n)
    {
        size_t i = 0;
        for (i = 0; i < n; i++)
            m_filterList->Append(descriptions[i]);
        m_filterList->SetSelection(defaultFilter);
    }
}

//// Events
void wxFileBrowserDialog::OnSelFilter(wxCommandEvent& event)
{
    int sel = m_filterList->GetSelection();

    if (GetFileBrowserWindow())
    {
        wxGenericDirCtrl* dirCtrl = GetFileBrowserWindow()->GetDirCtrl();
        wxString currentPath = dirCtrl->GetPath();
        
        GetFileBrowserWindow()->SetFilterIndex(sel);

        // If the filter has changed, the view is out of date, so
        // collapse the tree.
        dirCtrl->GetTreeCtrl()->Collapse(dirCtrl->GetRootId());
        dirCtrl->GetTreeCtrl()->Expand(dirCtrl->GetRootId());

        // Try to restore the selection, or at least the directory
        dirCtrl->ExpandPath(currentPath);
    }
}
*/

void wxFileBrowserDialog::OnOK(wxCommandEvent& event)
{
    wxString sel = GetSelection();
    if (sel.IsEmpty())
    {
        wxMessageBox(wxT("Please select a file."), wxT("File Browser"), wxOK|wxICON_EXCLAMATION);
        return;
    }

    EndModal(wxID_OK);
}

void wxFileBrowserDialog::OnSize(wxSizeEvent& event)
{
    wxDialog::OnSize(event);

    // wxRefreshControls(this);
}

void wxFileBrowserDialog::OnActivate(wxActivateEvent& event)
{
    if (event.GetActive() && m_fileBrowserWindow && !GetSelection().IsEmpty())
    {
        wxFileBrowserPlugin* plugin = m_fileBrowserWindow->FindPlugin(GetSelection());
        if (plugin)
        {
            plugin->OnActivate(m_fileBrowserWindow, GetSelection());
        }
    }
    event.Skip();
}

void wxFileBrowserDialog::OnIdle(wxIdleEvent& event)
{
    if (m_initiallyShown && m_fileBrowserWindow && !GetSelection().IsEmpty())
    {
        wxFileBrowserPlugin* plugin = m_fileBrowserWindow->FindPlugin(GetSelection());
        if (plugin)
        {
            plugin->OnActivate(m_fileBrowserWindow, GetSelection());
        }
        m_initiallyShown = FALSE;
    }
    event.Skip();
}

void wxRefreshControls(wxWindow* win)
{
    wxWindowListNode *node = win->GetChildren().GetFirst();
    while (node)
    {
        wxWindow* win = (wxWindow*) node->GetData();
        win->Refresh();
        node = node->GetNext();
    }
}

void wxFileBrowserDirCtrl::RefreshDir(wxTreeItemId id)
{
    CollapseDir(id);
    ExpandDir(id);
}

