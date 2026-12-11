/////////////////////////////////////////////////////////////////////////////
// Name:        cachedthumbnailctrl.cpp
// Purpose:     Displays a scrolling window of cached thumbnails
// Author:      Julian Smart
// Modified by: 
// Created:     03/08/04 17:22:46
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"

#include "thumbnail/cachedthumbnailctrl.h"

#define wxBROWSER_TIMER_INTERVAL 10

// Use advanced thumbnail loading for JPEGs
#define wxBROWSER_ADVANCED_THUMBNAIL_LOADING 1

#if wxBROWSER_ADVANCED_THUMBNAIL_LOADING
// For stDetermineImageType
#include "imageutils/imageblock.h"
#include "imageutils/imageutils.h"
#endif

IMPLEMENT_CLASS( wxCachedThumbnailCtrl, wxThumbnailCtrl )

BEGIN_EVENT_TABLE( wxCachedThumbnailCtrl, wxThumbnailCtrl )
    EVT_TIMER(-1, wxCachedThumbnailCtrl::OnTimer)
    // EVT_THUMBNAIL_LEFT_CLICK(wxID_ANY, wxCachedThumbnailCtrl::OnLeftClick)
END_EVENT_TABLE()

/*!
 * wxCachedThumbnailCtrl
 */

wxCachedThumbnailCtrl::wxCachedThumbnailCtrl( )
{
    Init();
}

wxCachedThumbnailCtrl::wxCachedThumbnailCtrl( wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(imageCache, parent, id, pos, size, style);
}

/// Creation
bool wxCachedThumbnailCtrl::Create( wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    m_imageCache = imageCache;

    if (!wxThumbnailCtrl::Create(parent, id, pos, size, style
#if wxCHECK_VERSION(2,5,1)
        |wxFULL_REPAINT_ON_RESIZE
#endif
        ))
        return false;
    
    return true;
}

/// Member initialisation
void wxCachedThumbnailCtrl::Init()
{
    m_imageCache = NULL;
    m_selectionCount = -1;
    m_imageCache = NULL;
    m_busy = false;
    // m_requestStop = false;
    m_filesPtr = -1;
    m_timer.SetOwner(this);
}

/// Shows the images in the given dir
void wxCachedThumbnailCtrl::ShowFolder(const wxString& path)
{
    if (path == m_currentFolder)
        return;

    wxBusyCursor busy;

    if (m_imageCache)
    {
        m_imageCache->LoadFolderCache(path);
        m_imageCache->PurgeCache(GetThumbnailImageSize());
    }

    // RequestStop(false);

    Clear();

    m_files.Empty();
    m_currentFolder = path;
    
    {
        wxLogNull logNull;
        wxDir dir;
        if (dir.Open(path))
        {
            wxString filename;
            
            bool cont = dir.GetFirst(&filename, wxT("*.*"), wxDIR_FILES);
            while ( cont )
            {
                wxString file = path;
                if (file.Last() != wxFILE_SEP_PATH)
                    file += wxFILE_SEP_PATH;
                file += filename;

                int fileType = wxImageBlock::DetermineImageType(file);
                
                if (wxFileExists(file) && fileType != -1 && fileType != wxBITMAP_TYPE_ICO)
                {
                    m_files.Add(filename);
                }
                
                cont = dir.GetNext(&filename);
            }                
        }
    }

    if (m_files.GetCount() > 0)
    {
        Freeze();

        // Make a list of the first images that have cached images,
        // display them, then populate the rest.

        // Populate whole thing first
        size_t i;
        for (i = 0; i < m_files.GetCount(); i++)
        {
            wxString filename(m_files[i]);
            /* wxImageThumbnailItem* item = */ AddImage(filename, false /* don't cache */);
        }

        // Work out where we need to start loading images
        m_filesPtr = -1;
        for (i = 0; i < (size_t) GetCount(); i++)
        {
            wxImageThumbnailItem* item = wxDynamicCast(GetItem(i), wxImageThumbnailItem);
            if (item && !item->GetCachedBitmap().Ok())
            {
                m_filesPtr = i;
                break;
            }
        }
        m_files.Clear();

        Thaw();

        if (m_filesPtr != -1)
            StartPopulating();
    }
}

/// Display all cached images and remove from timer-displayed list
void wxCachedThumbnailCtrl::DisplayCachedImages(wxArrayString& files)
{
    wxArrayString tempList;

    size_t i;
    for (i = 0; i < files.GetCount(); i++)
    {
        wxString filename(files[i]);
        
        // Get the cached bitmap if any.
        wxImageCacheItem* cacheItem = m_imageCache ? m_imageCache->FindCacheItem(filename) : (wxImageCacheItem*) NULL;
        if (cacheItem)
            tempList.Add(filename);
        else
        {
            // Just do the first contiguous block of files
            break;
        }
    }

    if (tempList.GetCount() > 0)
        Freeze();

    for (i = 0; i < tempList.GetCount(); i++)
    {
        wxString filename(tempList[i]);

        files.Remove(filename);
        
        wxString file = m_currentFolder;
        if (file.Last() != wxFILE_SEP_PATH)
            file += wxFILE_SEP_PATH;
        file += filename;
        
        wxImageThumbnailItem* item = new wxCachedImageThumbnailItem(file);
        
        // Get the cached bitmap if any.
        wxImageCacheItem* cacheItem = m_imageCache ? m_imageCache->FindCacheItem(filename) : (wxImageCacheItem*) NULL;
        
        bool foundInCache = false;
        if (cacheItem)
        {
            wxImage image;
            cacheItem->m_imageBlock.Load(image);
            
            if (image.Ok())
            {
                wxBitmap bitmap = image;
                item->GetCachedBitmap() = bitmap;
                
                foundInCache = item->GetCachedBitmap().Ok();
            }
            Append(item);
        }
    }
    if (tempList.GetCount() > 0)
        Thaw();        
}

void wxCachedThumbnailCtrl::SetSelection(const wxString& filename)
{
    m_selectionCount = -1;

    int index = FindItemForFilename(filename);
    if (index > -1)
    {
        Select(index);
        EnsureVisible(index);
    }
}

wxString wxCachedThumbnailCtrl::GetSelection()
{
    int sel = wxThumbnailCtrl::GetSelection();
    if (sel > -1)
    {
        wxThumbnailItem* item = GetItem(sel);
        if (item)
        {
            return item->GetFilename();
        }
    }
    return wxEmptyString;
}

void wxCachedThumbnailCtrl::OnTimer(wxTimerEvent& WXUNUSED(event))
{
    if (m_filesPtr != -1 && m_filesPtr < GetCount())
    {
        wxImageThumbnailItem* item = wxDynamicCast(GetItem(m_filesPtr), wxImageThumbnailItem);
        if (item)
        {
            if (!item->GetCachedBitmap().Ok())
            {
                LoadImage(m_filesPtr, item);
            }
        }
        
        m_filesPtr ++;
        
        m_timer.Start(wxBROWSER_TIMER_INTERVAL, true);
    }
    else
    {
        m_filesPtr = -1;
        EndPopulating();
    }
}

/// Start timer and populate folder
void wxCachedThumbnailCtrl::StartPopulating()
{
    m_busy = true;
    m_timer.Start(wxBROWSER_TIMER_INTERVAL, true);
}

/// Stop timer
void wxCachedThumbnailCtrl::EndPopulating()
{
    m_filesPtr = -1;
    m_files.Empty();
    m_busy = false;
    m_timer.Stop();
}

#if 0
/// Add one image
void wxCachedThumbnailCtrl::AddImage(const wxString& filename)
{
    wxString file = m_currentFolder;
    if (file.Last() != wxFILE_SEP_PATH)
        file += wxFILE_SEP_PATH;
    file += filename;

    wxImageThumbnailItem* item = new wxImageThumbnailItem(file);
    
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = m_imageCache ? m_imageCache->FindCacheItem(filename) : (wxImageCacheItem*) NULL;
    
    bool foundInCache = false;
    if (cacheItem)
    {
        wxImage image;
        cacheItem->m_imageBlock.Load(image);
        
        if (image.Ok())
        {
            wxBitmap bitmap = image;
            item->GetCachedBitmap() = bitmap;
            
            foundInCache = item->GetCachedBitmap().Ok();
        }
    }
    else if (m_imageCache)
    {
        wxImage image;
        item->Load(this, false);
        if (item->GetCachedBitmap().Ok())
        {
            image = wxImage(item->GetCachedBitmap().ConvertToImage());
            
            m_imageCache->AddCacheItem(image, filename, GetThumbnailImageSize());
        }
    }
    
    Append(item);
    
    EnsureVisible(GetCount()-1);
    Update();
}
#endif

/// Add one image
wxImageThumbnailItem* wxCachedThumbnailCtrl::AddImage(const wxString& filename, bool loadCache)
{
    wxString file = m_currentFolder;
    if (file.Last() != wxFILE_SEP_PATH)
        file += wxFILE_SEP_PATH;
    file += filename;

    wxImageThumbnailItem* item = new wxCachedImageThumbnailItem(file);
    
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = NULL;
    if (m_imageCache && m_imageCache->IsEnabled())
        cacheItem = m_imageCache->FindCacheItem(filename);

    //  If cached, load immediately, but don't display
    if (cacheItem && loadCache)
        LoadImage(GetCount(), item, false);
    else
    {
        // Don't load the image otherwise, we'll do it later
    }

    Append(item, false /* don't immediately load image */);

    // Don't do this or will scroll like mad.
    // EnsureVisible(GetCount()-1);

    return item;
}

/// Load an image
void wxCachedThumbnailCtrl::LoadImage(int n, wxImageThumbnailItem* item, bool refresh)
{
    item->Load(this, false);

    if (refresh && item->GetCachedBitmap().Ok())
    {
        wxRect rect;
        GetItemRect(n, rect);
        RefreshRect(rect);
        Update();
    }
}


/// Custom event handlers
void wxCachedThumbnailCtrl::OnLeftClick(wxThumbnailEvent& event)
{
    int index = event.GetIndex();
    wxImageThumbnailItem* item = wxDynamicCast(GetItem(index), wxImageThumbnailItem);
    if (item && !item->GetCachedBitmap().Ok())
    {
        LoadImage(index, item);
    }

    event.Skip();

    if (event.GetFlags() & wxTHUMBNAIL_ALT_DOWN)
    {
        Tag(index, !IsTagged(index));
    }
}

/*!
 * wxCachedImageThumbnailItem
 */

IMPLEMENT_CLASS(wxCachedImageThumbnailItem, wxImageThumbnailItem)

/// Load the thumbnail
bool wxCachedImageThumbnailItem::Load(wxThumbnailCtrl* ctrl, bool forceLoad)
{
    wxCachedThumbnailCtrl* cachedThumbnailCtrl = wxDynamicCast(ctrl, wxCachedThumbnailCtrl);
    if (!cachedThumbnailCtrl)
        return wxImageThumbnailItem::Load(ctrl, forceLoad);

    wxString filename = wxFileNameFromPath(GetFilename());
    
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = NULL;
    if (cachedThumbnailCtrl->GetImageCache() && cachedThumbnailCtrl->GetImageCache()->IsEnabled())
        cacheItem = cachedThumbnailCtrl->GetImageCache()->FindCacheItem(filename);
    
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
    else
    {
        wxImage image;

#if wxBROWSER_ADVANCED_THUMBNAIL_LOADING
        bool isJpeg = wxBITMAP_TYPE_JPEG == wxImageBlock::DetermineImageType(GetFilename());

        if (isJpeg)
        {
            gaLoadJpegThumbnailImage(GetFilename(), ctrl->GetThumbnailImageSize(), image);
            if (image.Ok())
            {
                wxBitmap cachedBitmap = wxBitmap(image);
                GetCachedBitmap() = cachedBitmap;
            }
        }
#endif
        if (!image.Ok())
            wxImageThumbnailItem::Load(ctrl, false);
        if (GetCachedBitmap().Ok() && !image.Ok())
            image = wxImage(GetCachedBitmap().ConvertToImage());

        if (image.Ok() && cachedThumbnailCtrl->GetImageCache() && cachedThumbnailCtrl->GetImageCache()->IsEnabled())
            cachedThumbnailCtrl->GetImageCache()->AddCacheItem(image, filename, cachedThumbnailCtrl->GetThumbnailImageSize());
    }

    return true;
}
