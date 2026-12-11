/////////////////////////////////////////////////////////////////////////////
// Name:        cachedthumbnailctrl.h
// Purpose:     Displays a scrolling window of cached thumbnails
// Author:      Julian Smart
// Modified by: 
// Created:     03/08/04 17:22:46
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_CACHEDTHUMBNAILCTRL_H_
#define _WX_CACHEDTHUMBNAILCTRL_H_

#include "wx/timer.h"

#include "thumbnail/thumbnailctrl.h"
#include "imageutils/imagecache.h"

#ifdef LoadImage
#undef LoadImage
#endif

/*!
 * Includes
 */

/*!
 * Styles and flags
 */


/*!
 * Forward declarations
 */


/*!
 * wxCachedThumbnailCtrl class declaration
 */

class wxCachedThumbnailCtrl: public wxThumbnailCtrl
{    
    DECLARE_CLASS( wxCachedThumbnailCtrl )
    DECLARE_EVENT_TABLE()

public:
// Constructors

    wxCachedThumbnailCtrl( );
    wxCachedThumbnailCtrl( wxImageCache* imageCache, wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL );

// Operations

    /// Creation
    bool Create( wxImageCache* imageCache, wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL );

    /// Member initialisation
    void Init();

    /// Shows the images in the given dir
    void ShowFolder(const wxString& path);


// Accessors

    wxImageCache* GetImageCache() const { return m_imageCache; }
    void SetImageCache(wxImageCache* cache) { m_imageCache = cache; }

    void SetSelection(const wxString& filename);
    wxString GetSelection();

    /// Whether we're busy
    void SetBusy(bool busy) { m_busy = busy; }
    bool GetBusy() const { return m_busy; }

    /// Request that we stop a long operation
    // void RequestStop(bool req = true) { m_requestStop = req; }
    // bool GetRequestStop() const { return m_requestStop; }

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

// Visual properties

// Event handlers

    /// Custom event handlers
    void OnTimer(wxTimerEvent& event);

    void OnLeftClick(wxThumbnailEvent& event);

// Implementation
    
// Overrides

// Data members
private:

    // Work around calling selection callback twice
    int                 m_selectionCount;
    
    // Initial path or filename, if set
    wxString            m_initialSelection;

    wxImageCache*       m_imageCache;

    /// Are we busy adding thumbnails?
    bool                m_busy;

    /// Request stop
    // bool                m_requestStop;

    /// Timer for populating control
    wxTimer             m_timer;

    /// Files in the current folder, that we should populate the control with
    wxArrayString       m_files;

    /// Pointer saying where we are in the list of files to populate.
    /// If -1, we're not populating.
    int                 m_filesPtr;

    /// Current folder
    wxString            m_currentFolder;
};

/*!
 * wxCachedImageThumbnailItem class declaration
 */

class wxCachedImageThumbnailItem: public wxImageThumbnailItem
{
    DECLARE_CLASS(wxCachedImageThumbnailItem)
public:
// Constructors

    wxCachedImageThumbnailItem(const wxString& filename = wxEmptyString):
        wxImageThumbnailItem(filename) {}

// Overrideables

    /// Load the thumbnail
    virtual bool Load(wxThumbnailCtrl* ctrl, bool forceLoad) ;

};

#endif
    // _WX_CACHEDTHUMBNAILCTRL_H_
