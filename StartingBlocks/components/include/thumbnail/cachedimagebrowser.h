/////////////////////////////////////////////////////////////////////////////
// Name:        cachedimagebrowser.h
// Purpose:     A dialog for browsing images, with cacheing
// Author:      Julian Smart
// Modified by:
// Created:     2006-05-11
// RCS-ID:      $$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_CACHEDIMAGEBROWSER_H_
#define _WX_CACHEDIMAGEBROWSER_H_

/*!
 * Includes
 */

#include "wx/defs.h"
#include "wx/timer.h"

#include "thumbnail/thumbnailctrl.h"
#include "imageutils/imagecache.h"

class wxGenericDirCtrl;
class wxTreeEvent;
class wxSplitterWindow;
class wxImageBrowserSettings;

/*!
 * Types of thumbnail population phase
 */

enum wxCachedImageBrowserDialogPhase
{
    wxCachedImageBrowserDialogNoPhase,
    wxCachedImageBrowserDialogPhase1,
    wxCachedImageBrowserDialogPhase2
};

/*!
 * Forward declarations
 */

/*!
 * Control identifiers
 */

#define ID_IMAGE_BROWSER_DIALOG 21500
#define SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_TITLE _("Image Browser Dialog")
#define SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_IDNAME ID_IMAGE_BROWSER_DIALOG
#define SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_POSITION wxPoint(0, 0)
#define ID_IMAGE_BROWSER_SPLITTER 21501
#define ID_IMAGE_BROWSER_DIRCTRL 21502
#define ID_IMAGE_BROWSER_BROWSER 21503
#define ID_IMAGE_BROWSER_HOME    21504
#define ID_IMAGE_BROWSER_BROWSE  21505

/*!
 * wxCachedImageBrowserDialog class declaration
 */

class wxCachedImageBrowserDialog: public wxDialog
{    
    DECLARE_CLASS( wxCachedImageBrowserDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxCachedImageBrowserDialog( );
    wxCachedImageBrowserDialog( wxImageCache* imageCache, wxWindow* parent, wxWindowID id = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_POSITION, const wxSize& size = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_SIZE, long style = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_STYLE );
    ~wxCachedImageBrowserDialog();

    void Init();

    /// Creation
    bool Create( wxImageCache* imageCache, wxWindow* parent, wxWindowID id = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_POSITION, const wxSize& size = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_SIZE, long style = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_STYLE );

    bool Create( wxImageBrowserSettings& settings, wxWindow* parent, wxWindowID id = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_TITLE, long style = SYMBOL_WXCACHEDIMAGEBROWSERDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Shows the images in the given dir
    void ShowFolder(const wxString& path);

    /// Accessors
    
    void SetSelection(const wxString& filename);
    wxString GetSelection() const ;
    wxArrayString GetSelections() const ;

    /// Get the selected folder
    wxString GetDir() const ;

    /// Custom event handlers
    void OnLeftClick(wxThumbnailEvent& event);
    void OnLeftDClick(wxThumbnailEvent& event);

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_IMAGE_BROWSER_DIRCTRL
    void OnImageBrowserDirctrlSelChanged( wxTreeEvent& event );

    void OnOK(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnCloseWindow(wxCloseEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnGoHome(wxCommandEvent& event);
    void OnBrowse(wxCommandEvent& event);

    /// Should we show tooltips?
    static bool ShowToolTips();

    /// Whether we're busy
    void SetBusy(bool busy) { m_busy = busy; }
    bool GetBusy() const { return m_busy; }

#if 0
    /// Request that we stop a long operation
    void RequestStop(bool req = true) { m_requestStop = req; }
    bool GetRequestStop() const { return m_requestStop; }
#endif

    /// Start timer and populate folder
    void StartPopulating();

    /// Stop timer
    void EndPopulating();

    /// Add one image
    wxImageThumbnailItem* AddImage(const wxString& filename, bool loadCache = true);

    /// Load an image
    void LoadImage(int n, wxImageThumbnailItem* item, bool refresh = true);

    /// Display all cached images and remove from timer-displayed list
    void DisplayCachedImages(wxArrayString& files);

    /// Set home folder name/location
    void SetHomeFolder(const wxString& homeFolderName, const wxString& homeFolderLocation)
    {
        m_homeFolderName = homeFolderName; m_homeFolderLocation = homeFolderLocation;
    }
    const wxString& GetHomeFolderName() const { return m_homeFolderName; }
    const wxString& GetHomeFolderLocation() const { return m_homeFolderLocation; }

    /// Set sash size
    void SetSashSize(int sashSize);
    int GetSashSize() const;

    /// wxDefaultSize by default, so use thumbnail control defaults if not set.
    static const wxSize& GetThumbnailSize() { return sm_thumbnailSize; }
    static void SetThumbnailSize(const wxSize& sz) { sm_thumbnailSize = sz; }

    void SetUseFastThumbnails(bool b) { m_useFastThumbnails = b; }
    bool GetUseFastThumbnails() const { return m_useFastThumbnails; }

    void StoreSettings(wxImageBrowserSettings& settings);

#ifdef __WXMSW__
    // Workaround for tree foreground problem on Windows
    static wxString GetTreeForegroundColour() { return sm_treeForegroundColour; }
    static void SetTreeForegroundColour(const wxString& col) { sm_treeForegroundColour = col; }
#endif
protected:
    bool                m_disableHandlers;
    wxGenericDirCtrl*   m_dirCtrl;
    wxThumbnailCtrl*    m_imageBrowser;
    wxStaticText*       m_infoCtrl;
    wxSplitterWindow*   m_splitterWindow;
    int                 m_sashSize;

    // Work around calling selection callback twice
    int                 m_selectionCount;
    
    // Initial path or filename, if set
    wxString            m_initialSelection;

    wxImageCache*       m_imageCache;

    /// Are we busy adding thumbnails?
    bool                m_busy;

    /// Request stop
    bool                m_requestStop;

    /// Timer for populating control
    wxTimer             m_timer;

    /// Files in the current folder, that we should populate the control with
    wxArrayString       m_files;

    /// Pointer saying where we are in the list of files to populate.
    /// If -1, we're not populating.
    int                 m_filesPtr;

    /// Current folder
    wxString            m_currentFolder;

    /// The current phase (what action to take when timer handler is called)
    wxCachedImageBrowserDialogPhase m_currentPhase;

    /// A custom 'home' folder for the context in which this dialog is used
    wxString            m_homeFolderName;
    wxString            m_homeFolderLocation;

    bool                m_useFastThumbnails;

    static wxSize       sm_thumbnailSize;

#ifdef __WXMSW__
    // Workaround for tree foreground problem on Windows
    static wxString     sm_treeForegroundColour;
#endif
};

/*!
 * Base class for saving/getting persistent image browser settings from app
 */

class wxImageBrowserSettings: public wxObject
{
public:
    wxImageBrowserSettings() { Init(); }
    wxImageBrowserSettings(const wxRect& rect, int sashSize) { Init(); m_imageBrowserRect = rect; m_imageBrowserSashSize = sashSize; }

    void Init();

    /// Set/get image browser size and position
    virtual void SetImageBrowserRect(const wxRect& rect);
    virtual wxRect GetImageBrowserRect() const;

    /// Set/get directory for image browsing
    virtual void SetImageDir(const wxString& dir);
    virtual wxString GetImageDir() const;

    /// Set/get home directory
    virtual void SetHomeFolder(const wxString& folder);
    virtual wxString GetHomeFolder() const { return m_homeFolder; }

    /// Set/get sash size for image browsing
    virtual void SetImageBrowserSashSize(int sashSize);
    virtual int GetImageBrowserSashSize() const;

    /// Set/get image cache
    virtual void SetImageCache(wxImageCache* imageCache);
    virtual wxImageCache* GetImageCache() const { return m_imageCache; }

    /// Use image browser (as opposed to file browser)
    virtual bool GetUseImageBrowser() const { return m_useImageBrowser; }
    virtual void SetUseImageBrowser(bool use) { m_useImageBrowser = use; }

protected:
    wxRect          m_imageBrowserRect;
    wxString        m_imageBrowserDir;
    int             m_imageBrowserSashSize;
    wxImageCache*   m_imageCache;
    wxString        m_homeFolder;
    bool            m_useImageBrowser;
};

#endif
    // _WX_CACHEDIMAGEBROWSER_H_
