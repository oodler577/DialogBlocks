/////////////////////////////////////////////////////////////////////////////
// Name:        browseimage.h
// Purpose:     File browser image plugin
// Author:      Julian Smart
// Modified by:
// Created:     21/3/2000
// RCS-ID:      $Id: browseimage.h,v 1.2 2005/12/05 11:00:46 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_BROWSEIMAGE_H_
#define _WX_BROWSEIMAGE_H_

#include "browser.h"
#include "wx/image.h"

/*
 * wxFileBrowserPluginImage
 * A plugin for viewing images
 */

class WXDLLEXPORT wxFileBrowserPluginImage: public wxFileBrowserPlugin
{
    DECLARE_DYNAMIC_CLASS(wxFileBrowserPluginImage)

    wxFileBrowserPluginImage();
    ~wxFileBrowserPluginImage();

    // Returns TRUE if this file is recognised by the plugin.
    virtual bool RecogniseFileType(wxFileBrowserWindow* fileBrowser, const wxString& filename) const;

    // Renders a preview of the item into the given device context.
    // Must draw within the specified rect.
    virtual bool RenderPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem);

    // Implements the rendering, allowing for the possibility that the
    // image file is distinct from the actual filename (e.g. we're previewing an image
    // within an application-specific file).
    virtual bool DoRenderPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, const wxString& imageFilename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem);

    // Called when the user double-clicks on the preview itself
    virtual bool OnDLeftClickPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, const wxPoint& pos);

    // You might need to override this in case you wish to set the current palette, for example
    virtual bool OnActivate(wxFileBrowserWindow* fileBrowser, const wxString& filename);

protected:
    wxPalette*  m_currentPalette;
};

/*
 * wxFileBrowserCacheItemImage
 */

class WXDLLEXPORT wxFileBrowserCacheItemImage: public wxFileBrowserCacheItem
{
    DECLARE_CLASS(wxFileBrowserCacheItemImage)

public:
    wxFileBrowserCacheItemImage() {};
    ~wxFileBrowserCacheItemImage() {};

    void SetImage(const wxImage& image) { m_image = image; };
    const wxImage& GetImage() const { return m_image; }

    /// Sets the original size
    void SetOriginalSize(const wxSize& size) { m_originalSize = size; }

    /// Gets the original size
    wxSize GetOriginalSize() { return m_originalSize; }

protected:
    wxImage m_image;
    wxSize  m_originalSize;
};

#endif
    // _WX_BROWSEIMAGE_H_
