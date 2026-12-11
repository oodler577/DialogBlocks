/////////////////////////////////////////////////////////////////////////////
// Name:        browser.h
// Purpose:     File browser classes
// Author:      Julian Smart
// Modified by:
// Created:     21/3/2000
// RCS-ID:      $Id: browser.h,v 1.4 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_BROWSER_H_
#define _WX_BROWSER_H_

/*

Notes.

wxFileBrowserWindow allows you to plug in 1 or more wxFileBrowserPlugin
objects, which respond to e.g.

bool RecogniseFileType(const wxString& filename) ;

calls to determine whether the plugin should be used for this
file (perhaps based on file content as well as just the extension).
A plugin can render a preview into both a mini and fullsized
rectangle. A default plugin could handle unrecognised file types,
and simply show a standard graphic plus the filename.

It should be possible to retrieve the icon for the filetype, so
that icon can be displayed in the preview pane and/or in the
directory pane (have this as an advanced feature for later).

How flexible should the browser be? For Bigjig, the browser has
arbitrary embedded windows in the dialog, so probably we should
be able to specify the area that the preview window takes up,
and allow the app to create controls and windows on the remaining
area. The plugin may or may not wish to change those app-specific
windows according to the information in the currently-viewed file.

The app should even get the chance to create the preview window
itself (and indeed all windows); in which case the app must use
the default constructor and Create in order for virtual functions
(e.g. CreateDirWindow()) to work properly.

OK, how does cacheing really work? Let's say RenderPreview renders into
a DC, using its cache data if it exists (passed to RenderPreview)
or first reading the file and creating the cache data
(wxFileBrowserCacheItem can be passed as a pointer to a
pointer, to be created by the plugin if none exists).

The DC passed could be a memory DC used for speeding up performance,
or for large numbers of files, could simply be the canvas or
paint DC. Will this be fast enough? Probably, because (a) it
won't be called if off-screen, and (b) if the images are small,
they won't take long to convert to wxBitmap, and Blit.

How is layout done? The directory browser can take up the whole of the
left-hand splitter window, but how to lay out the preview window?
A splitter window sets the size of the subwindows automatically, but
we may have further panes in the right-hand side. So we need
to define a wxFileBrowserPreviewContainerWindow which can optionally
contain further windows. In fact we can have this be any kind of
window, which may be defined by the application. How can we
allow, for example, an app that uses the dialog form to
replace this window? I suppose we have to subclass both the dialog
class and the browser window class. Or, we could have a 'window creator'
class that could be plugged into the dialog and the browser window.
E.g. wxFileBrowserWindowFactory

*/

#include "wx/splitter.h"
#include "wx/treectrl.h"
#include "wx/scrolwin.h"
#include "wx/dialog.h"
#include "wx/variant.h"
#include "wx/dirctrl.h"

// Don't use a backing bitmap if set to 0
#define wxUSE_BACKINGBITMAP 1

#if wxVERSION_NUMBER > 2302
#define wxDirItemDataEx wxDirItemData
#endif

class WXDLLEXPORT wxFileBrowserCacheBase;
class WXDLLEXPORT wxFileBrowserCacheItem;
class WXDLLEXPORT wxFileBrowserWindowFactory;
class WXDLLEXPORT wxFileBrowserPlugin;
class WXDLLEXPORT wxFileBrowserDirCtrl;

// Must not interfere with tree or splitter window control styles;
// so should have an extra style flag

// Don't show the splitter window sash
#define wxBR_HIDE_SASH           0x0001

// Show files in directory window
#define wxBR_SHOW_FILES          0x0100

// Show the directory browser
#define wxBR_SHOW_DIR_BROWSER    0x0200

// Allow mini preview (multiple thumbnails per view).
// Can be combined with wxBR_NORMAL_PREVIEW.
#define wxBR_MINI_PREVIEW        0x0400

// Allow normal preview (single thumbnail per view).
// Can be combined with wxBR_MINI_PREVIEW.
#define wxBR_NORMAL_PREVIEW      0x0800

// Allow memory cachine
#define wxBR_MEMORY_CACHING      0x1000

// Allow disk cachine
#define wxBR_DISK_CACHING        0x2000

// Show filter list
#define wxBR_SHOW_FILTERS        0x4000

// Cache only those files in the currently viewed dir
// #define wxBR_CACHE_STRATEGY_DIR  0x4000


/*
 * wxBrowserPropertyTable
 * This class implements a table of properties that can be used
 * for custom values used by custom controls on the browser
 * window.
 */

class WXDLLEXPORT wxBrowserPropertyTable: public wxList
{
public:
    // DECLARE_DYNAMIC_CLASS(wxBrowserPropertyTable)

    wxBrowserPropertyTable();
    ~wxBrowserPropertyTable();

    wxVariant GetProperty(const wxString& name) const ;
    void SetProperty(const wxString& name, const wxVariant& variant);
    bool HasProperty(const wxString& name) const ;
    void ClearProperties();
    void AddProperty(const wxString& name);
    wxVariant* FindProperty(const wxString& name) const;

protected:
    wxList  m_properties;
};

/*
 * wxFileBrowserPreviewWindow
 * This class implements the window on which previews are drawn.
 */

class WXDLLEXPORT wxFileBrowserPreviewWindow: public wxScrolledWindow
{
public:
    DECLARE_DYNAMIC_CLASS(wxFileBrowserPreviewWindow)

    wxFileBrowserPreviewWindow();

    wxFileBrowserPreviewWindow(wxWindow* parent, wxWindowID id = -1,
      const wxPoint& pos = wxDefaultPosition,
      const wxSize& sz = wxDefaultSize,
      long style = 0,
      const wxString& name = wxT("fileBrowserPreviewWindow"))
    {
        Init();
        Create(parent, id, pos, sz, style, name);
    }
    ~wxFileBrowserPreviewWindow();

    void Init();

    bool Create(wxWindow* parent, wxWindowID id = -1,
      const wxPoint& pos = wxDefaultPosition,
      const wxSize& sz = wxDefaultSize,
      long style = 0,
      const wxString& name = wxT("fileBrowserPreviewWindow"));

    void OnEraseBackground(wxEraseEvent& event);
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnMouseEvent(wxMouseEvent& event);

    // Draw the background
    void DrawBackground(wxDC& dc);

#if wxUSE_BACKINGBITMAP
    // Render the preview into the backing store
    bool RenderPreview(const wxString& filename, wxFileBrowserPlugin* plugin, wxFileBrowserCacheItem** cacheItem);

    // Render a blank preview
    bool RenderBlankPreview();

    // Draw the preview stored in the backing bitmap
    void DrawPreview(wxDC& dc);
#else
    // Draw the preview on to the preview window
    bool DrawPreview(wxDC& dc, const wxString& filename);
#endif

    // Draw the filename
    void DrawFilename(wxDC& dc, const wxString& previewFilename, const wxRect& filenameRect);

    // Determine regions for preview and filename
    bool DetermineRegions(wxRect& previewRect, wxRect& filenameRect, wxRect& minRect, const wxPoint& previewAddress);

#if wxUSE_BACKINGBITMAP
    wxBitmap& GetBackingBitmap() { return m_backingBitmap; }
#endif

    void SetPreviewFilename(const wxString& filename) { m_previewFilename = filename; }
    const wxString& GetPreviewFilename() const { return m_previewFilename; }

private:

#if wxUSE_BACKINGBITMAP
    // Stores the preview. TODO: this will become a large
    // bitmap storing all previews in a directory,
    // width = previewSize * n, height = previewSize
    // We may need to revise the way this is done, and rely
    // on the previews being fast enough to not store the backing
    // bitmap (as an option).
    wxBitmap    m_backingBitmap;
#endif

    // The filename currently being previewed
    wxString    m_previewFilename;

    DECLARE_EVENT_TABLE()
};

/*
 * wxFileBrowserWindow
 * This class implements the whole browser window, incorporating
 * an optional directory browser window and a preview browser window.
 * Should there also be an optional control window, for arbitrary
 * application-specific controls? Or just make do with custom
 * right-click menus.
 */

class WXDLLEXPORT wxFileBrowserWindow: public wxSplitterWindow
{
public:
    DECLARE_DYNAMIC_CLASS(wxFileBrowserWindow)

    wxFileBrowserWindow();

    wxFileBrowserWindow(wxWindow* parent, wxWindowID id = -1,
      const wxPoint& pos = wxDefaultPosition,
      const wxSize& sz = wxDefaultSize,
      long style = 0,
      long styleEx = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
      const wxString& filter = wxEmptyString,
      int filterIndex = 0,
      wxFileBrowserCacheBase* cache = (wxFileBrowserCacheBase*) NULL, // If NULL, creates its own cache.
      wxFileBrowserWindowFactory* factory = (wxFileBrowserWindowFactory*) NULL, // If NULL, creates its own factory
      const wxString& name = wxT("fileBrowserWindow"))
    {
        Init();
        Create(parent, id, pos, sz, style, styleEx, filter, filterIndex, cache, factory, name);
    }

    ~wxFileBrowserWindow();

//// Operations
    bool Create(wxWindow* parent, wxWindowID id = -1,
      const wxPoint& pos = wxDefaultPosition,
      const wxSize& sz = wxDefaultSize,
      long style = 0,
      long styleEx = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
      const wxString& filter = wxEmptyString,
      int filterIndex = 0,
      wxFileBrowserCacheBase* cache = (wxFileBrowserCacheBase*) NULL, // If NULL, creates its own cache.
      wxFileBrowserWindowFactory* factory = (wxFileBrowserWindowFactory*) NULL, // If NULL, creates its own factory
      const wxString& name = wxT("fileBrowserWindow"));

//// Operations
    void Init();
    void Clear();

    void AddBrowserPlugin(wxFileBrowserPlugin* plugin);
    wxFileBrowserPlugin* FindPlugin(const wxString& filename) const;

//// Accessors
    int GetPreviewMode() const { return m_previewMode; }
    void SetPreviewMode(int mode) { m_previewMode = mode; }

    long GetExtraStyle() const { return m_extraStyle; }
    void SetExtraStyle(int style) { m_extraStyle = style; }

    wxFileBrowserWindowFactory* GetWindowFactory() const { return m_windowFactory; }

    wxFileBrowserDirCtrl* GetDirCtrl() const { return m_dirCtrl; }
    void SetDirCtrl(wxFileBrowserDirCtrl* window) { m_dirCtrl = window; }

    wxFileBrowserPreviewWindow* GetFileBrowserPreviewWindow() const { return m_fileBrowserPreviewWindow; }
    void SetFileBrowserPreviewWindow(wxFileBrowserPreviewWindow* window) { m_fileBrowserPreviewWindow = window; }

    // The container window holds the preview window and any other user-defined
    // windows. By default, it's the same as the preview window.
    wxWindow* GetPreviewContainerWindow() const { return m_previewContainerWindow; }
    void SetPreviewContainerWindow(wxWindow* window) { m_previewContainerWindow = window; }

    // Returns the current full pathname, or the empty string if no file is currently selected.
    // (file path only)
    wxString GetSelection() const;

    // Returns the current full folder name
    wxString GetDirSelection() const;

    // Sets the current selection
    void SetSelection(const wxString& filename);

    // Sets the current directory
    void SetDirSelection(const wxString& dir);

    // Cache: if you set a new cache, it will delete the old one (if any)
    // and start to use this one. The new cache will not be deleted when
    // the window is destroyed.
    void SetCache(wxFileBrowserCacheBase* cache);
    wxFileBrowserCacheBase* GetCache() const { return m_cache; };

    // There are two preview sizes: one for single-file preview,
    // another (probably smaller) for multiple-file preview.

    wxSize GetSingleFilePreviewSize() const { return m_singlePreviewSize; }
    void SetSingleFilePreviewSize(const wxSize& size) { m_singlePreviewSize = size; }

    wxSize GetMultipleFilePreviewSize() const { return m_multiplePreviewSize; }
    void SetMultipleFilePreviewSize(const wxSize& size) { m_multiplePreviewSize = size; }

    wxString GetFilter() const { return m_filter; }
    void SetFilter(const wxString& filter);

    int GetFilterIndex() const { return m_filterIndex; }
    void SetFilterIndex(int filterIndex);

    // Properties -- for custom controls to set/get

    wxVariant GetProperty(const wxString& name) const ;
    void SetProperty(const wxString& name, const wxVariant& variant);
    bool HasProperty(const wxString& name) const ;
    void ClearProperties();
    void AddProperty(const wxString& name);
    wxVariant* FindProperty(const wxString& name) const;

//// Overrides

    void SizeWindows();

 //// Events

    void OnTreeSelChanged(wxTreeEvent& event);

//// Data members
protected:
    int                             m_previewMode; // wxBR_NORMAL_PREVIEW or wxBR_MINI_PREVIEW
    long                            m_extraStyle;  // Bitlist for allowed preview modes etc.
    wxList                          m_previewPlugins; // List of wxFileBrowserPlugin objects
    wxFileBrowserDirCtrl*           m_dirCtrl;
    wxFileBrowserPreviewWindow*     m_fileBrowserPreviewWindow;
    wxFileBrowserCacheBase*         m_cache;
    wxFileBrowserWindowFactory*     m_windowFactory;
    wxWindow*                       m_previewContainerWindow;
    bool                            m_deleteCache; // Whether to delete the cache in Clear()
    wxSize                          m_singlePreviewSize;
    wxSize                          m_multiplePreviewSize;
    wxString                        m_currentFilename;
    wxString                        m_filter;
    int                             m_filterIndex;
    wxBrowserPropertyTable          m_properties; // Custom properties

    DECLARE_EVENT_TABLE()
};

/*
 * wxFileBrowserPlugin
 * Derive from this class and add objects to wxFileBrowserWindow
 */

class WXDLLEXPORT wxFileBrowserPlugin: public wxObject
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserPlugin)

    wxFileBrowserPlugin();
    ~wxFileBrowserPlugin();

    // Returns TRUE if this file is recognised by the plugin.
    virtual bool RecogniseFileType(wxFileBrowserWindow* fileBrowser, const wxString& filename) const = 0;

    // Renders a preview of the item into the given device context.
    // Must draw within the specified rect.
    virtual bool RenderPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem) = 0;

    // Draws the filename into the given device context.
    // Must draw within the specified rect. You don't have to
    // override this one.
    virtual bool DrawFilename(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect);

    // Called when the user clicks the directory or filename, but before
    // RenderPreview is called.
    virtual bool OnSelectFile(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename)) { return FALSE; };

    // Called when the selection changes to another file
    virtual bool OnDeselectFile(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename)) { return FALSE; };

    // Called when the user left-clicks on the preview itself
    virtual bool OnLeftClickPreview(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename), const wxPoint& WXUNUSED(pos)) { return FALSE; };

    // Called when the user double-clicks on the preview itself
    virtual bool OnDLeftClickPreview(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename), const wxPoint& WXUNUSED(pos)) { return FALSE; };

    // Called when the user right-clicks on the preview itself.
    // Gives the chance to popup a menu; if returns FALSE, the
    // file browser may pop up a default menu.
    virtual bool OnRightClickPreview(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename), const wxPoint& WXUNUSED(pos)) { return FALSE; };

    // You might need to override this in case you wish to set the current palette, for example
    virtual bool OnActivate(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& WXUNUSED(filename)) { return FALSE; }

protected:

};

/*
 * wxFileBrowserPluginDefault
 * A default, catch-all plugin. This will be the first on the plugin list, so
 * we must be careful to search the plugin list in reverse order.
 */

class WXDLLEXPORT wxFileBrowserPluginDefault: public wxFileBrowserPlugin
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserPluginDefault)

    wxFileBrowserPluginDefault();
    ~wxFileBrowserPluginDefault();

    // Returns TRUE if this file is recognised by the plugin.
    virtual bool RecogniseFileType(wxFileBrowserWindow* fileBrowser, const wxString& filename) const;

    // Renders a preview of the item into the given device context.
    // Must draw within the specified rect.
    virtual bool RenderPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem);

};

/*
 * wxFileBrowserCacheBase: base class for cache implementations.
 */

class WXDLLEXPORT wxFileBrowserCacheBase: public wxObject
{
    DECLARE_CLASS(wxFileBrowserCacheBase)

public:
    wxFileBrowserCacheBase() { m_maxCount = 50; m_count = 0; };
    ~wxFileBrowserCacheBase() {};

//// Operations
    virtual void ClearCache() = 0;

    virtual wxFileBrowserCacheItem* FindItem(const wxString& filename) = 0;
    virtual bool AddItem(wxFileBrowserCacheItem* item) = 0;
    virtual bool RemoveItem(wxFileBrowserCacheItem* item) = 0;

    // Set the maximum number of items that can be cached, to stop it
    // taking over your machine.
    void SetMaxCount(int maxCount) { m_maxCount = maxCount; }
    int GetMaxCount() const { return m_maxCount; }

protected:
    int m_maxCount;
    int m_count;
};

/*
 * wxFileBrowserCache: default cache implementation.
 */

class WXDLLEXPORT wxFileBrowserCache: public wxFileBrowserCacheBase
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserCache)

public:
    wxFileBrowserCache():m_cache(wxKEY_STRING) {};
    ~wxFileBrowserCache() { ClearCache(); };

//// Operations
    virtual void ClearCache();

    virtual wxFileBrowserCacheItem* FindItem(const wxString& filename);
    virtual bool AddItem(wxFileBrowserCacheItem* item);
    virtual bool RemoveItem(wxFileBrowserCacheItem* item);

protected:
    wxList m_cache;
};

/*
 * wxFileBrowserCacheItem. Derive from this class to store your own data
 * about a filename. Eventually we'll probably use streams to
 * allow a cache to be persistent.
 */

class WXDLLEXPORT wxFileBrowserCacheItem: public wxObject
{
    DECLARE_CLASS(wxFileBrowserCacheItem)

public:
    wxFileBrowserCacheItem() { m_fileModified = 0; };
    ~wxFileBrowserCacheItem() {};

    void SetFilename(const wxString& filename) { m_filename = filename; };
    wxString GetFilename() const { return m_filename; }

//// Utility functions

    virtual bool IsCacheUpToDate() const;
    virtual void SetModifiedTime() ;

protected:
    wxString    m_filename;
    time_t      m_fileModified;
};

/*
 * wxFileBrowserWindowFactory
 * Allows an application to override the default
 * window classes
 */

class WXDLLEXPORT wxFileBrowserWindowFactory: public wxObject
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserWindowFactory)

    wxFileBrowserWindowFactory() {};

    virtual wxFileBrowserDirCtrl* CreateDirWindow(wxWindow* parent, long styleEx, const wxString& filter, int filterIndex);
    virtual wxFileBrowserPreviewWindow* CreatePreviewWindow(wxWindow* parent, long styleEx);
    virtual wxWindow* CreatePreviewContainerWindow(wxWindow* parent, long styleEx);
};

/*!
 * An event sent when a selection has been made
 */

class WXDLLEXPORT wxFileBrowserEvent: public wxNotifyEvent
{
public:
    wxFileBrowserEvent(wxEventType commandType = wxEVT_NULL,
        int id = 0, bool isDir = FALSE, wxFileBrowserCacheItem* cacheItem = NULL):
      wxNotifyEvent(commandType, id), m_isDir(isDir), m_cacheItem(cacheItem)
    {

    }

    /// Returns TRUE if a directory was selected, FALSE otherwise.
    bool IsDir() const { return m_isDir; }

    /// Returns the file browser cache item associated with the
    /// selected file.
    wxFileBrowserCacheItem* GetCacheItem() { return m_cacheItem; }

    /// Returns the filename or path selected. It is empty string if no
    /// path was selected.
    wxString GetPath() { return GetString(); }

private:
    bool m_isDir;
    wxFileBrowserCacheItem* m_cacheItem;

    DECLARE_DYNAMIC_CLASS(wxFileBrowserEvent)
};

typedef void (wxEvtHandler::*wxFileBrowserEventFunction)(wxFileBrowserEvent&);

// ----------------------------------------------------------------------------
// Font selector control events and macros for handling them
// ----------------------------------------------------------------------------

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_FILE_BROWSER_SELECTION_CHANGED, 1100)
END_DECLARE_EVENT_TYPES()

#define EVT_FILE_BROWSER_SELECTION_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_FILE_BROWSER_SELECTION_CHANGED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxFileBrowserEventFunction) & fn, (wxObject *) NULL ),

/*
 * wxFileBrowserDialog. A ready-made dialog box for you to use.
 */

class WXDLLEXPORT wxFileBrowserDialog: public wxDialog
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserDialog)

public:
    wxFileBrowserDialog() {};

    wxFileBrowserDialog(wxWindow* parent, const wxString& title,
        const wxString& message = wxEmptyString,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE,
        long styleEx = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
        const wxString& filter = wxEmptyString,
        int filterIndex = 0,
        wxFileBrowserCacheBase* cache = (wxFileBrowserCacheBase*) NULL,
        wxFileBrowserWindowFactory* factory = (wxFileBrowserWindowFactory*) NULL // If NULL, creates its own factory
        ) // If NULL, creates its own cache.
    {
        Init();

        Create(parent, title, message, pos, size, style, styleEx, filter, filterIndex, cache, factory);
    }

    ~wxFileBrowserDialog() {};

//// Operations

    void Init();

    bool Create(wxWindow* parent, const wxString& title,
        const wxString& message = wxEmptyString,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE,
        long styleEx = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
        const wxString& filter = wxEmptyString,
        int filterIndex = 0,
        wxFileBrowserCacheBase* cache = (wxFileBrowserCacheBase*) NULL,
        wxFileBrowserWindowFactory* factory = (wxFileBrowserWindowFactory*) NULL); // If NULL, creates its own factory

    // Override this if you wish to create a different browser window class

    virtual wxFileBrowserWindow* CreateBrowserWindow(wxWindow* parent, wxWindowID id = -1,
      const wxPoint& pos = wxDefaultPosition,
      const wxSize& sz = wxDefaultSize,
      long style = 0,
      long styleEx = wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
      const wxString& filter = wxEmptyString,
      int filterIndex = 0,
      wxFileBrowserCacheBase* cache = (wxFileBrowserCacheBase*) NULL, // If NULL, creates its own cache.
      wxFileBrowserWindowFactory* factory = (wxFileBrowserWindowFactory*) NULL, // If NULL, creates its own factory
      const wxString& name = wxT("fileBrowserWindow"));

    // Override if you wish to provide further buttons
    virtual void OnAddCustomButtons(wxBoxSizer* sizer);

//// Operations

    int ShowModal();

    // Sets the size of the browser (splitter) window,
    // and resizes the dialog accordingly.
    void SetBrowserSize(const wxSize& size);

//// Events
    void OnSelFilter(wxCommandEvent& event);
    void OnOK(wxCommandEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnActivate(wxActivateEvent& event);
    void OnIdle(wxIdleEvent& event);

//// Accessors

    void SetFileBrowserWindow(wxFileBrowserWindow* window) { m_fileBrowserWindow = window; };
    wxFileBrowserWindow* GetFileBrowserWindow() const { return m_fileBrowserWindow; }

    // Get the current file selection, if any
    wxString GetSelection() const;
    void SetSelection(const wxString& filename) ;

    // Set the current directory
    void SetDirSelection(const wxString& dir) ;

    // Properties -- for custom controls to set/get.

    wxVariant GetProperty(const wxString& name) const ;
    void SetProperty(const wxString& name, const wxVariant& variant);
    bool HasProperty(const wxString& name) const ;
    void ClearProperties();
    void AddProperty(const wxString& name);
    wxVariant* FindProperty(const wxString& name) const;

protected:
    wxFileBrowserWindow*    m_fileBrowserWindow;
    wxSize                  m_browserWindowSize;
    bool                    m_initiallyShown;

    DECLARE_EVENT_TABLE()
};

/*!
 * Control derived from wxGenericDirCtrl
 * so we can access some protected members.
 */

class WXDLLEXPORT wxFileBrowserDirCtrl: public wxGenericDirCtrl
{
public:
    wxFileBrowserDirCtrl() {};
    wxFileBrowserDirCtrl(wxWindow *parent, const wxWindowID id = -1,
              const wxString &dir = wxDirDialogDefaultFolderStr,
              const wxPoint& pos = wxDefaultPosition,
              const wxSize& size = wxDefaultSize,
              long style = wxDIRCTRL_3D_INTERNAL|wxSUNKEN_BORDER,
              const wxString& filter = wxEmptyString,
              int defaultFilter = 0,
              const wxString& name = wxTreeCtrlNameStr ):
        wxGenericDirCtrl(parent, id, dir, pos, size, style, filter, defaultFilter,
            name)
    {
    }

    void RefreshDir(wxTreeItemId id);
};

void wxRefreshControls(wxWindow* win);

// Identifiers
#define idFILE_BROWSER_WINDOW               6000
#define idFILE_BROWSER_PREVIEW_WINDOW       6001
#define idFILE_BROWSER_DIRCTRL              6002
#define idFILE_BROWSER_DIALOG               6003
#define idFILE_BROWSER_FILTER               6004
#define idFILE_BROWSER_PREVIEW_CONTAINER    6005

#endif
    // _WX_BROWSER_H_
