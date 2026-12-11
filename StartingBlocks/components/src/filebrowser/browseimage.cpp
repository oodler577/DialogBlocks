/////////////////////////////////////////////////////////////////////////////
// Name:        browseimage.cpp
// Purpose:     Implements image browsing plugin
// Author:      Julian Smart
// Modified by:
// Created:     23/3/2000
// RCS-ID:      $Id: browseimage.cpp,v 1.4 2006/04/24 06:13:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/image.h"
#include "wx/palette.h"
#include "uiutils/uiutils.h"
#if !wxCHECK_VERSION(2,9,0)
#include "wx/effects.h"
#endif
#include "wx/quantize.h"
#include "wx/filename.h"
#include "core/wxcompat.h"

#include "filebrowser/browseimage.h"
#include "filebrowser/missimg.xpm"

// Returns the image type, or -1, determined from the extension.
static int wxDetermineImageType(const wxString& filename)
{
    wxString path, name, ext;

    wxFileName::SplitPath(filename, & path, & name, & ext);

    ext.MakeLower();
    if (ext == wxT("jpg") || ext == wxT("jpeg"))
        return wxBITMAP_TYPE_JPEG;
    if (ext == wxT("tif") || ext == wxT("tiff"))
        return wxBITMAP_TYPE_TIF;
    else if (ext == wxT("gif"))
        return wxBITMAP_TYPE_GIF;
    else if (ext == wxT("bmp"))
        return wxBITMAP_TYPE_BMP;
    else if (ext == wxT("png"))
        return wxBITMAP_TYPE_PNG;
    else if (ext == wxT("pnm"))
        return wxBITMAP_TYPE_PNM;
    else if (ext == wxT("pcx"))
        return wxBITMAP_TYPE_PCX;
    else if (ext == wxT("xpm"))
        return wxBITMAP_TYPE_XPM;
#ifdef __WXMSW__
    else if (ext == wxT("ico"))
        return wxBITMAP_TYPE_ICO;
#endif
    else
        return -1;
}

/*
 * wxFileBrowserPluginImage
 * Views images.
 */

IMPLEMENT_DYNAMIC_CLASS(wxFileBrowserPluginImage, wxFileBrowserPlugin)

wxFileBrowserPluginImage::wxFileBrowserPluginImage()
{
    m_currentPalette = NULL;
}

wxFileBrowserPluginImage::~wxFileBrowserPluginImage()
{
    if (m_currentPalette)
        delete m_currentPalette;
}

// Returns TRUE if this file is recognised by the plugin.
bool wxFileBrowserPluginImage::RecogniseFileType(wxFileBrowserWindow* WXUNUSED(fileBrowser), const wxString& filename) const
{
    int imageType = wxDetermineImageType(filename);
    if (imageType > -1)
        return TRUE;
    else
        return FALSE;
}

// Renders a preview of the item into the given device context.
// Must draw within the specified rect.

bool wxFileBrowserPluginImage::RenderPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem)
{
    return DoRenderPreview(fileBrowser, filename, filename, dc, rect, cacheItem);
}

// filename may not be the same as imageFilename, if previewing an image file
// that's within another file. imageFilename may be a temporary file.

bool wxFileBrowserPluginImage::DoRenderPreview(wxFileBrowserWindow* WXUNUSED(fileBrowser),
        const wxString& filename, const wxString& imageFilename, wxDC& dc,
        const wxRect& rect, wxFileBrowserCacheItem** cacheItem)
{
    wxImage image;
    bool inCache = FALSE;
    
    if (cacheItem && (* cacheItem))
    {
        wxASSERT( (* cacheItem)->IsKindOf(CLASSINFO(wxFileBrowserCacheItemImage)) );

        wxFileBrowserCacheItemImage* cacheItemImage = (wxFileBrowserCacheItemImage*) (*cacheItem);

        if (cacheItemImage->IsCacheUpToDate())
        {
            image = cacheItemImage->GetImage();
            inCache = TRUE;
        }
    }

    if (!inCache)
    {
        int imageType = wxDetermineImageType(imageFilename);
        if (imageType == -1)
            return FALSE;

        // Suppress error messages from image handlers
        wxLogNull nullLog;
        
#ifdef __WXMSW__
        if (imageType == wxBITMAP_TYPE_ICO)
        {
            wxIcon icoBitmap;
            if (!icoBitmap.LoadFile(imageFilename, (wxBitmapType) imageType /*, 16, 16 */))
                return FALSE;
            else
            {
                image = wxBitmap(icoBitmap).ConvertToImage();
            }
        }
        else
#endif
        if (!image.LoadFile(imageFilename, (wxBitmapType) imageType))
        {
            image = wxImage(missimg_xpm);
        }
    }

    wxSize originalSize(image.GetWidth(), image.GetHeight());
    
    dc.SetLogicalFunction(wxCOPY);

    // Better? (From copy that got out of sync, might be better)
#if 0
    wxColour faceColour(fileBrowser->GetFileBrowserPreviewWindow()->GetBackgroundColour());
    if (!faceColour.Ok())
        faceColour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
#endif
    wxColour faceColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxPen pen(faceColour, 1, wxPENSTYLE_SOLID);
    wxBrush brush(faceColour, wxBRUSHSTYLE_SOLID);

#if 1 // wxUSE_BACKINGBITMAP
    dc.SetBackground(brush);
    dc.SetPen(pen);
    dc.SetBrush(brush);
    dc.Clear();
#endif

    // There are 2 pixels all the way around, to allow for a border.
    int pictureBorder = 2;

    // We have to calculate the actual space for the picture
    wxRect pictureRect(rect);
    pictureRect.x += pictureBorder;
    pictureRect.y += pictureBorder;
    pictureRect.width -= 2*pictureBorder;
    pictureRect.height -= 2*pictureBorder;

    double scaleFactor = 1.0;

    if (image.GetWidth() > pictureRect.GetWidth() || image.GetHeight() > pictureRect.GetHeight())
    {
        if (image.GetWidth() > image.GetHeight())
            scaleFactor = ((double)pictureRect.GetWidth())/((double)image.GetWidth());
        else
            scaleFactor = ((double)pictureRect.GetHeight())/((double)image.GetHeight());
    }

    if (scaleFactor != 1.0)
    {
        image = image.Scale((int) (scaleFactor * image.GetWidth()), (int) (scaleFactor * image.GetHeight()));
    }

    wxBitmap bitmap;

    static bool is256Colour = (wxDisplayDepth() == 8) ;

    if (is256Colour)
    {
        if (m_currentPalette)
            delete m_currentPalette;
        m_currentPalette = NULL;

        if (wxQuantize::Quantize(image, image))
        {
            m_currentPalette = new wxPalette(image.GetPalette());
            bitmap = wxBitmap(image);
#ifdef __WXMSW__
            bitmap.SetPalette(* m_currentPalette);
#endif            
        }
        else
        {
            if (m_currentPalette)
            {
                delete m_currentPalette;
                m_currentPalette = NULL;
            }
            bitmap = wxBitmap(image);
        }

    }
    else
        bitmap = wxBitmap(image);


    // Centre the image
    int x = wxMax(pictureRect.GetWidth() - image.GetWidth(), 0) / 2 + pictureRect.x;
    int y = wxMax(pictureRect.GetHeight() - image.GetHeight(), 0) / 2 + pictureRect.y;

    wxMemoryDC dcMem;

    dcMem.SelectObject(bitmap);
    //dcMem.SetBackground(dc.GetBackground());
    //dcMem.Clear();
    if (bitmap.GetPalette() && is256Colour)
    {
        dc.SetPalette(* bitmap.GetPalette());
        dcMem.SetPalette(* bitmap.GetPalette());
    }

    dc.Blit(x, y, bitmap.GetWidth(), bitmap.GetHeight(), & dcMem, 0, 0, wxCOPY, true);

    dcMem.SelectObject(wxNullBitmap);

#ifdef __WXDEBUG__
//    bitmap.SaveFile("c:\\previewBitmap.bmp", wxBITMAP_TYPE_BMP);
#endif

    wxRect borderRect(x-pictureBorder, y-pictureBorder, image.GetWidth()+2*pictureBorder, image.GetHeight()+2*pictureBorder);
    wxEffects effects;
    effects.DrawSunkenEdge(dc, borderRect);

    // Now add to cache
    if (cacheItem)
    {
        if ((* cacheItem) == NULL)
        {
            (* cacheItem) = new wxFileBrowserCacheItemImage ;

            (* cacheItem)->SetFilename(filename);
            (* cacheItem)->SetModifiedTime();
        }
        wxFileBrowserCacheItemImage* cacheItemImage = (wxFileBrowserCacheItemImage*) (*cacheItem);
        if (!inCache)
        {
            cacheItemImage->SetOriginalSize(originalSize);
            cacheItemImage->SetImage(image);
            cacheItemImage->SetModifiedTime();
        }
    }
    return TRUE;
}

// Called when the user double-clicks on the preview itself
bool wxFileBrowserPluginImage::OnDLeftClickPreview(wxFileBrowserWindow* fileBrowser, const wxString& filename, const wxPoint& pos)
{
    if (fileBrowser->GetParent()->IsKindOf(CLASSINFO(wxDialog)))
    {
        wxDialog* dialog = (wxDialog*) fileBrowser->GetParent();
        if (dialog->IsModal())
        {
            dialog->EndModal(wxID_OK);
        }
    }
    return TRUE;
}

// You might need to override this in case you wish to set the current palette, for example
bool wxFileBrowserPluginImage::OnActivate(wxFileBrowserWindow* fileBrowser, const wxString& WXUNUSED(filename))
{
    if (m_currentPalette && fileBrowser->GetFileBrowserPreviewWindow())
    {
        wxClientDC dc(fileBrowser->GetFileBrowserPreviewWindow());
        dc.SetPalette(* m_currentPalette);
    }
    return TRUE;
}

/*
 * wxFileBrowserCacheItemImage.
 */

IMPLEMENT_CLASS(wxFileBrowserCacheItemImage, wxFileBrowserCacheItem)

