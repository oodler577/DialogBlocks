/////////////////////////////////////////////////////////////////////////////
// Name:        picturebrowser.h
// Purpose:     Picture browser classes
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-16
// RCS-ID:      $Id: picturebrowser.h,v 1.4 2007/02/02 15:56:35 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _CN_PICTUREBROWSER_H_
#define _CN_PICTUREBROWSER_H_

#include "wx/image.h"

#ifdef LoadImage
#undef LoadImage
#endif

class wxHtmlWindow;
class wxPictureBrowserWindow;

/// Options for the browser
#define wxPICTURE_BROWSER_DESCRIPTION       0x0001
#define wxPICTURE_BROWSER_BROWSE_FOLDER     0x0002
#define wxPICTURE_BROWSER_GOTO_FILE         0x0004

//----------------------------------------------------------------------------
// wxPictureBrowserCacheItem
//----------------------------------------------------------------------------

class wxPictureBrowserCacheItem
{
public:
    wxPictureBrowserCacheItem()
    {
        m_image = new wxImage;
        m_badImage = FALSE;
    }
    ~wxPictureBrowserCacheItem()
    {
        delete m_image;
    }
public:
    wxImage*    m_image;
    wxString    m_name;
    wxString    m_author;
    wxString    m_description;
    wxString    m_filename;
    bool        m_badImage;
};


//----------------------------------------------------------------------------
// wxPictureBrowser
//----------------------------------------------------------------------------

class wxPictureBrowser: public wxFrame
{
    friend class wxPictureBrowserWindow;
public:
    // constructors and destructors
    wxPictureBrowser(wxWindow *parent, wxWindowID id, const wxString &title,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_FRAME_STYLE, long browserStyles = wxPICTURE_BROWSER_BROWSE_FOLDER|wxPICTURE_BROWSER_GOTO_FILE );

    ~wxPictureBrowser();

//// Operations

    /// Call to initialise, load first, and show
    virtual bool Initialise();

    /// Called by Initialise to enumerate images or similar setup
    virtual bool InitialiseImages();

    /// Find files in a directory
    virtual bool FindFiles(const wxString& dir, const wxArrayString& wildcards);

    /// Show first file
    virtual bool ShowFirstFile();

    /// Show given file
    virtual bool ShowFile(int i, int previousIndex);

    /// Show a blank description
    virtual void ShowBlank();

//// Overridables

    /// Override this to initialise the list of filenames
    virtual bool EnumerateFilenames(wxArrayString& filenames) = 0;

    /// Override this to do any pre-loading (e.g. making sure the filename is valid)
    virtual bool PreLoad(const wxString& filename) { return true; }

    /// Optionally override this to load the image into the cache.
    /// By default it'll load the image from disk.
    virtual bool LoadImage(int i, wxPictureBrowserCacheItem& cache);

    /// Optionally override this to get the number of images to show.
    /// By default it'll use m_imageFiles.
    virtual int GetImageCount() const { return m_imageFiles.GetCount(); }

    /// Should we use tooltips?
    virtual bool UsingTooltips() { return true; }

    /// Override this to save the window size.
    virtual void SaveWindowSize(const wxRect& WXUNUSED(rect)) { }

//// Helpers
    virtual void CreateControls();
    virtual void ScaleImage(wxImage& image);
    virtual void ClearImages(bool showBlank = TRUE);
    virtual void ShowItem(wxPictureBrowserCacheItem& item);
    virtual void DoShowFullScreen(bool show, long flags = 0);

//// Events
    void OnCloseWindow(wxCloseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnCancelFullscreen(wxCommandEvent& event);
    void OnPrevious(wxCommandEvent& event);
    void OnNext(wxCommandEvent& event);
	void OnGotoFile(wxCommandEvent& event);
	void OnDoGotoFile(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnMore(wxCommandEvent& event);

    void OnBrowseDir(wxCommandEvent& event);
    void OnShowFirst(wxCommandEvent& event);
    void OnShowLast(wxCommandEvent& event);
    void OnShowFullScreen(wxCommandEvent& event);

    void OnUpdatePrevious(wxUpdateUIEvent& event);
    void OnUpdateNext(wxUpdateUIEvent& event);

    void OnIdle(wxIdleEvent& event);

//// Accessors

    wxHtmlWindow* GetDescriptionWindow() { return m_descriptionWindow; };
    wxPictureBrowserWindow* GetPictureWindow() { return m_pictureWindow; };
    int GetCurrentImageIndex() const { return m_currentImageIndex; }
    virtual wxString GetCurrentImageFilename() const ;
    wxString GetPath() const { return m_path; }
    void SetPath(const wxString& path) { m_path = path; }

    long GetBrowserStyle() const { return m_browserStyle; }
    void SetBrowserStyle(long browserStyle) { m_browserStyle = browserStyle; }

    // The list of filenames for the images
    void SetImages(const wxArrayString& imageFiles) { m_imageFiles = imageFiles; }
    wxArrayString& GetImageFiles() { return m_imageFiles; }

    static void SetReturnCode(int code) { sm_returnCode = code; }
    static int GetReturnCode() { return sm_returnCode; }

    int ShowModal();
    void HideModal(int retCode);

protected:
    wxHtmlWindow*               m_descriptionWindow;
    wxPictureBrowserWindow*     m_pictureWindow;
    wxArrayString               m_imageFiles;
    int                         m_currentImageIndex;
    wxPictureBrowserCacheItem*  m_imageCache[3];
    int                         m_imageCacheIndex;
    wxString                    m_path;
    wxMenu*                     m_menu;
    wxMenu*                     m_fullScreenMenu;
    long                        m_browserStyle;
    static int                  sm_returnCode;
    static bool                 sm_showingModal;

    wxMenu*						m_fileChoiceMenu;

    DECLARE_EVENT_TABLE()
};


//----------------------------------------------------------------------------
// wxPictureBrowserWindow
//----------------------------------------------------------------------------

class wxPictureBrowserWindow: public wxWindow
{
public:
    // constructors and destructors
    wxPictureBrowserWindow( wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = 0 );

    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnRightUp(wxMouseEvent& event);
    void SetBitmap(wxImage& image);
    void Clear();

private:
    wxBitmap    m_bitmap;

    DECLARE_EVENT_TABLE()
};

// Picture browser
#define cnID_PICTURE_BROWSER_DIALOG                 4000
#define cnID_PICTURE_BROWSER_PREVIOUS               4001
#define cnID_PICTURE_BROWSER_NEXT                   4002
#define cnID_PICTURE_BROWSER_DIR                    4005
#define cnID_PICTURE_BROWSER_HTML                   4006
#define cnID_PICTURE_BROWSER_IMAGE                  4007
#define cnID_PICTURE_BROWSER_MORE                   4008
#define cnID_PICTURE_BROWSER_GOTO_FIRST             4009
#define cnID_PICTURE_BROWSER_GOTO_LAST              4010
#define cnID_PICTURE_BROWSER_FULLSCREEN             4040
#define cnID_PICTURE_BROWSER_FULLSCREEN_FRAME       4012
#define cnID_PICTURE_BROWSER_FULLSCREEN_IMAGE       4013
#define cnID_PICTURE_BROWSER_CANCEL                 4014
#define cnID_PICTURE_BROWSER_GOTO_FILE              4015
#define cnID_PICTURE_BROWSER_FILE_MENU_FIRST        4020

#endif
    // _CN_PICTUREBROWSER_H_
