/////////////////////////////////////////////////////////////////////////////
// Name:        namedimagelist.cpp
// Purpose:     An image list wrapper with named images
// Author:      Julian Smart
// Modified by:
// Created:     2014-11-16
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/namedimagelist.h"
#include "uiutils/uiutils.h"
#include "wx/arrimpl.cpp"

wxNamedImageList::~wxNamedImageList()
{
    Reset();
}

// Initialisation
void wxNamedImageList::Init()
{
    m_imageList = NULL;
    m_owned = false;
}

// Sets the image list
void wxNamedImageList::Set(wxImageList* imageList, bool owned)
{
    Reset();
    m_imageList = imageList;
    m_owned = owned;
}

// Creates an owned image list
void wxNamedImageList::CreateImageList(const wxSize& sz)
{
    m_size = sz;
    m_imageList = new wxImageList(sz.x, sz.y);
    m_owned = true;
}

// Deletes the image list if present and owned
void wxNamedImageList::Reset()
{
    if (m_imageList && m_owned)
        delete m_imageList;
    m_imageList = NULL;
    m_owned = false;
    m_hashMap.clear();
}

// Clears the image list
void wxNamedImageList::Clear()
{
    if (m_imageList)
        m_imageList->RemoveAll();
    m_hashMap.clear();
}

bool wxNamedImageList::AddIcon(const wxString& name, const wxIcon& icon)
{
    if (!m_imageList)
        return false;

    wxNamedImageListHashMap::const_iterator it = m_hashMap.find(name);
    wxNamedImageListHashMap::const_iterator end = m_hashMap.end();

    if (!(it == end))
        return false;

    int index = m_imageList->Add(icon);
    m_hashMap[name] = index;

    return true;
}

// Adds a bitmap
bool wxNamedImageList::AddBitmap(const wxString& name, const wxBitmap& bitmap)
{
    if (!m_imageList)
        return false;

    wxNamedImageListHashMap::const_iterator it = m_hashMap.find(name);
    wxNamedImageListHashMap::const_iterator end = m_hashMap.end();

    if (!(it == end))
        return false;

    int index = m_imageList->Add(bitmap);
    m_hashMap[name] = index;

    return true;
}

// Finds the index in the image list, from the given icon name.
// This function will normally only be used internally by the framework.
int wxNamedImageList::FindIconIndex(const wxString& name) const
{
    if (!m_imageList)
        return -1;

    wxNamedImageListHashMap::const_iterator it = m_hashMap.find(name);
    wxNamedImageListHashMap::const_iterator end = m_hashMap.end();

    if (it == end)
        return -1;

    int index = it->second;
    return index;
}

// Gets the icon from the list.
wxIcon wxNamedImageList::FindIcon(const wxString& name) const
{
    if (!m_imageList)
        return wxIcon();

    int index = FindIconIndex(name);
    if (index != -1)
        return m_imageList->GetIcon(index);
    else
        return wxIcon();
}

// Gets the bitmap from the list.
wxBitmap wxNamedImageList::FindBitmap(const wxString& name) const
{
    if (!m_imageList)
        return wxBitmap();

    int index = FindIconIndex(name);
    if (index != -1)
        return m_imageList->GetBitmap(index);
    else
        return wxBitmap();
}

// Gets the count for this image list
size_t wxNamedImageList::GetCount() const
{
    if (m_imageList)
        return m_imageList->GetImageCount();
    else
        return 0;
}


/// wxImageListManager

/*
Problems on Mac

wxBitmap and wxIcon are both stored, and we don't know which it is at an index
until we retrieve it, and if it's the wrong kind (bitmap for GetIcon()), it asserts.

listctrl_mac.cpp uses GetBitmap, which converts from an icon to a bitmap
if necessary. HOWEVER, GetIcon cannot convert from a bitmap to an icon on Mac.
So beware when using wxImageList::GetIcon - or wxImageListManager::GetIcon.
On Mac, could ALWAYS use GetImage and convert to wxIcon, since we don't know
whether we have a wxBitmap or wxIcon. Or could add a Mac-specific IsIcon() function
to image list.

GetIcon doesn't fail currently on Mac because we always add icons in our applications.

The generic tree control uses wxImageList::Draw so doesn't need to know
whether there is a bitmap or icon for a given index.

wxIcon::CopyFromBitmap exists in the Mac port, so should use this in image list.
BUT no bitmap scaling is taken into account.

How does wxIcon work for hi-dpi on Mac??

*/

wxImageListManager::~wxImageListManager()
{
    Clear();
}

// Returns the named image list for the given size
wxNamedImageList* wxImageListManager::GetNamedImageList(const wxSize& sz) const
{
    size_t i;
    for (i = 0; i < m_namedImageLists.GetCount(); i++)
    {
        wxSize listSize = m_namedImageLists[i]->GetSize();
        if ((sz.x == -1) || (listSize.x == sz.x))
            return m_namedImageLists[i];
    }
    return NULL;
}

// Gets the image list for the given size
wxImageList* wxImageListManager::GetImageList(const wxSize& sz) const
{
    wxNamedImageList* imageList = GetNamedImageList(sz);
    if (imageList)
        return imageList->GetImageList();
    else
        return NULL;
}

// Creates an image list with this size, if not already created.
void wxImageListManager::CreateImageList(const wxSize& sz)
{
    (void) FindOrCreateNamedImageList(sz);
}

// Finds or creates a named image list for the given size
wxNamedImageList* wxImageListManager::FindOrCreateNamedImageList(const wxSize& sz)
{
    wxNamedImageList* namedImageList = GetNamedImageList(sz);
    if (!namedImageList)
    {
        wxImageList* imageList = new wxImageList(sz.x, sz.y);
        namedImageList = new wxNamedImageList(sz, imageList, true);
        m_namedImageLists.Add(namedImageList);
    }
    return namedImageList;
}

// Finds or creates an image list for the given size
wxImageList* wxImageListManager::FindOrCreateImageList(const wxSize& sz)
{
    wxNamedImageList* namedImageList = FindOrCreateNamedImageList(sz);
    if (namedImageList)
        return namedImageList->GetImageList();
    else
        return NULL;
}

// Finds the index and named image list of the largest bitmap
int wxImageListManager::FindLargestBitmap(const wxString& name, wxNamedImageList** namedImageList) const
{
    wxSize largestSize(0, 0);
    int largestIndex = -1;
    wxNamedImageList* largestNamedImageList = NULL;
    size_t i;
    for (i = 0; i < m_namedImageLists.GetCount(); i++)
    {
        wxSize imageListSize = m_namedImageLists[i]->GetSize();
        if (imageListSize.x > largestSize.x)
        {
            int idx = m_namedImageLists[i]->FindIconIndex(name);
            if (idx != -1)
            {
                largestIndex = idx;
                largestNamedImageList = m_namedImageLists[i];
                largestSize = imageListSize;
            }
        }
    }
    (*namedImageList) = largestNamedImageList;
    return largestIndex;
}

// Clears the image lists
void wxImageListManager::Clear()
{
    size_t i;
    for (i = 0; i < m_namedImageLists.GetCount(); i++)
    {
        delete m_namedImageLists[i];
    }
    m_namedImageLists.Clear();
}

// Adds an icon
bool wxImageListManager::AddIcon(const wxString& name, const wxIcon& icon)
{
    wxNamedImageList* namedImageList = FindOrCreateNamedImageList(wxSize(icon.GetWidth(), icon.GetHeight()));
    if (namedImageList)
        return namedImageList->AddIcon(name, icon);
    return false;
}

// Adds a bitmap
bool wxImageListManager::AddBitmap(const wxString& name, const wxBitmap& bitmap)
{
    wxNamedImageList* namedImageList = FindOrCreateNamedImageList(wxSize(bitmap.GetWidth(), bitmap.GetHeight()));
    if (namedImageList)
        return namedImageList->AddBitmap(name, bitmap);
    return false;
}

// Finds the index in the image list, from the given icon name.
int wxImageListManager::FindIconIndex(const wxString& name, const wxSize& sz) const
{
    wxNamedImageList* namedImageList = GetNamedImageList(sz);
    if (namedImageList)
        return namedImageList->FindIconIndex(name);
    else
        return -1;
}

// Gets the icon from the list.
wxIcon wxImageListManager::FindIcon(const wxString& name, const wxSize& sz) const
{
    wxNamedImageList* namedImageList = GetNamedImageList(sz);
    if (namedImageList)
        return namedImageList->FindIcon(name);
    else
        return wxIcon();
}

// Gets the bitmap from the list.
wxBitmap wxImageListManager::FindBitmap(const wxString& name, const wxSize& sz) const
{
    wxNamedImageList* namedImageList = GetNamedImageList(sz);
    if (namedImageList)
        return namedImageList->FindBitmap(name);
    else
        return wxBitmap();
}

// Adds an image by scaling an existing one
bool wxImageListManager::AddScaledBitmap(const wxString& name, const wxSize& sz)
{
    (void) FindOrCreateImageList(sz);

    // Finds the index and named image list of the largest bitmap
    wxNamedImageList* namedImageList = NULL;
    int largestIdx = FindLargestBitmap(name, & namedImageList);
    if (largestIdx == -1)
        return false;

    wxBitmap bitmap = FindBitmap(name, namedImageList->GetSize());
    if (bitmap.IsOk())
    {
        double scaleFactor = 1.0;

        // On Mac, if we have a hi-res display, make it a scaled bitmap with twice the size.
        if (HiDPI::BenefitsFromBitmapScaling(NULL, 2.0))
            scaleFactor = 2.0;

        int newWidth = sz.x * scaleFactor;
        int maxWidth = bitmap.GetWidth();

        wxImage image = bitmap.ConvertToImage();

        // Use wxImage::InitAlpha to convert a mask to an alpha channel. This can then
        // be scaled.
        if (image.HasMask())
            image.InitAlpha();

        int newHeight = (int) (float(image.GetHeight()) * (float(newWidth) / float(maxWidth)) + 0.5);
        image.Rescale(newWidth, newHeight, wxIMAGE_QUALITY_HIGH);

#if wxCHECK_VERSION(3,1,0)
        wxBitmap bmp(image, -1, scaleFactor);
#else
        wxBitmap bmp(image);
#endif
        return AddBitmap(name, bmp);
    }
    else
        return false;
}

// Finds or creates an icon at the appropriate size.
// FIXME: won't work on Mac because image list can't return icon for bitmaps.
// So always add an icon on Mac in FindOrCreateIcon.
wxIcon wxImageListManager::FindOrCreateIcon(const wxString& name, const wxSize& sz)
{
    int idx = FindIconIndex(name, sz);
    
    if (idx == -1)
    {
        // On Mac, can't scale icon, so find first icon we can.
#ifdef __WXMAC__
        return FindIcon(name, wxSize(-1, -1));
#endif
        if (AddScaledBitmap(name, sz))
        {
            idx = FindIconIndex(name, sz);
        }
    }

    if (idx != -1)
        return FindIcon(name, sz);
    else
        return wxIcon();
}

int wxImageListManager::FindOrCreateIconIndex(const wxString& name, const wxSize& sz)
{
    int idx = FindIconIndex(name, sz);
    
    if (idx == -1)
    {
        if (AddScaledBitmap(name, sz))
        {
            idx = FindIconIndex(name, sz);
        }
    }
    return idx;
}

// Finds or creates a bitmap at the appropriate size.
wxBitmap wxImageListManager::FindOrCreateBitmap(const wxString& name, const wxSize& sz)
{
    int idx = FindIconIndex(name, sz);
    
    if (idx == -1)
    {
        if (AddScaledBitmap(name, sz))
        {
            idx = FindIconIndex(name, sz);
        }
    }

    if (idx != -1)
        return FindBitmap(name, sz);
    else
        return wxBitmap();
}

// Find the nearest smallest and largest named image lists (that contain actual images) and their
// percentage difference from the target width.
bool wxImageListManager::FindNearestImageLists(int targetWidth, wxNamedImageList** smaller, int& smallerDiff, wxNamedImageList** larger, int& largerDiff) const
{
    (*smaller) = NULL;
    (*larger) = NULL;
    smallerDiff = 0;
    largerDiff = 0;

    int smallerWidth = -1;
    int largerWidth = -1;

    size_t i;
    for (i = 0; i < m_namedImageLists.GetCount(); i++)
    {
        if (m_namedImageLists[i]->GetCount() > 0)
        {
            wxSize imageListSize = m_namedImageLists[i]->GetSize();
            if (imageListSize.x <= targetWidth)
            {
                if ((smallerWidth == -1) || ((targetWidth - imageListSize.x) < (targetWidth - smallerWidth)))
                {
                    smallerWidth = imageListSize.x;
                    smallerDiff = wxRound(100.0*(targetWidth - smallerWidth)/double(targetWidth));
                    (*smaller) = m_namedImageLists[i];
                }
            }
            if (imageListSize.x >= targetWidth)
            {
                if ((largerWidth == -1) || ((imageListSize.x - targetWidth) < (largerWidth - targetWidth)))
                {
                    largerWidth = imageListSize.x;
                    largerDiff = wxRound(100.0*(largerWidth - targetWidth)/double(targetWidth));
                    (*larger) = m_namedImageLists[i];
                }
            }
        }
    }

    return (*smaller) || (*larger);
}

// Gets a size for the images based on availability of image lists and their
// sizes, and various options in HiDPI.
wxSize wxImageListManager::DetermineImageListSize(const wxSize& targetSize, const wxWindow* win) const
{
    wxSize scaledSize = HiDPI::Scale(targetSize, win);

    wxNamedImageList* imageList = GetNamedImageList(targetSize);
    if (imageList && imageList->GetCount() > 0)
        return scaledSize;

    int smallerDiff, largerDiff;
    wxNamedImageList* smaller;
    wxNamedImageList* larger;
    
    if ((HiDPI::GetBitmapScaleMode() != HiDPI::ScaleBitmapsAlways) && FindNearestImageLists(scaledSize.x, & smaller, smallerDiff, & larger, largerDiff))
    {
        if (smaller != NULL && larger != NULL && smallerDiff == largerDiff)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                if (HiDPI::GetBitmapChooseSmaller())
                    return smaller->GetSize();
                else
                    return larger->GetSize();
            }
        }
        else if (smaller != NULL && larger != NULL && smallerDiff != largerDiff)
        {
            if (smallerDiff < largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
                {
                    return smaller->GetSize();
                }
            }
            else if (smallerDiff > largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
                {
                    return larger->GetSize();
                }
            }
        }
        else if (smaller != NULL)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return smaller->GetSize();
            }
        }
        else if (larger != NULL)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return larger->GetSize();
            }
        }

        // Still no joy? If we really don't want to scale bitmaps, just find the first one.
        if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) && (GetCount() > 0))
            return m_namedImageLists[0]->GetSize();
    }

    return scaledSize;
}

// wxBitmapPackStore

WX_DEFINE_OBJARRAY(wxBitmapPackArray);

void wxBitmapPackStore::Copy(const wxBitmapPackStore& store)
{
    m_bundles = store.m_bundles;
    Rehash();
}

// Adds a bundle
void wxBitmapPackStore::Add(const wxBitmapPack& bundle)
{
    wxASSERT(!bundle.GetName().IsEmpty());

    m_bundles.Add(bundle);

    if (!bundle.GetName().IsEmpty())
    {
        wxNamedImageListHashMap::const_iterator it = m_hashMap.find(bundle.GetName());
        wxASSERT(it == m_hashMap.end());
        if (it == m_hashMap.end())
        {
            int index = int(m_bundles.GetCount()-1);
            m_hashMap[bundle.GetName()] = index;
        }
    }
}

// Finds an index into a bundle
int wxBitmapPackStore::GetBundleIndex(const wxString& name) const
{
    wxNamedImageListHashMap::const_iterator it = m_hashMap.find(name);
    if (it == m_hashMap.end())
        return -1;
    else
        return it->second;
}

// Finds a bundle
wxBitmapPack* wxBitmapPackStore::GetBundle(const wxString& name) const
{
    int idx = GetBundleIndex(name);
    if (idx == -1)
        return NULL;
    else
        return & m_bundles[idx];
}

// Get named bitmap
wxBitmap wxBitmapPackStore::GetBitmap(const wxString& name, const wxSize& sz)
{
    wxBitmapPack* bundle = GetBundle(name);
    if (bundle)
    {
        return bundle->GetBitmap(sz);
    }
    else
        return wxBitmap();
}

// Get icon from named bitmap
wxIcon wxBitmapPackStore::GetIcon(const wxString& name, const wxSize& sz)
{
    wxBitmap bitmap = GetBitmap(name, sz);
    if (bitmap.IsOk())
    {
        wxIcon icon;
        icon.CopyFromBitmap(bitmap);
        return icon;
    }
    else
        return wxIcon();
}

// Redo the hash map
void wxBitmapPackStore::Rehash()
{
    m_hashMap.clear();
    size_t i;
    for (i = 0; i < m_bundles.GetCount(); i++)
    {
        if (!m_bundles[i].GetName().IsEmpty())
            m_hashMap[m_bundles[i].GetName()] = (int) i;
    }
}

// Adds a bitmap, i.e. a bundle with a single bitmap.
bool wxBitmapPackStore::AddBitmap(const wxString& name, const wxBitmap& bitmap)
{
    Add(wxBitmapPack(bitmap).Name(name));
    return true;
}

// Gets a size for the images based on availability of images and their
// sizes, and various options in HiDPI.
wxSize wxBitmapPackStore::DetermineImageListSize(const wxSize& targetSize, const wxWindow* win) const
{
    wxSize scaledSize = HiDPI::Scale(targetSize, win);

    if (m_bundles.GetCount() > 0)
    {
        // Uses global options to choose whether we want to take a nearest size, or scale
        int idx = m_bundles[0].FindIndexOfNearestSize(scaledSize);
        if (idx != -1)
        {
            return m_bundles[0].GetItem(idx).GetSize();
        }
    }
    return scaledSize;
}

// Populates an image list at the given size - scaled if a window is provided
bool wxBitmapPackStore::Populate(wxNamedImageList* imageList, const wxSize& sz, const wxWindow* win)
{
    wxSize scaledSize = sz;
    if (win)
        scaledSize = DetermineImageListSize(sz, win);

    if (!imageList->GetImageList())
        imageList->CreateImageList(scaledSize);
    else
    {
        // See whether we have code that adds to the list before calling Populate
        wxASSERT(imageList->GetCount() == 0);
#if 0
        if (imageList->GetCount() > 0)
            imageList->Clear();
#endif
    }

#if defined(__WXOSX__) && wxCHECK_VERSION(3,2,9)
    // To defeat the new wxBitmapBundle code in wxWidgets which wants to
    // take over multiple bitmap handling
    if (imageList->GetImageList())
        imageList->GetImageList()->SetApplicationManaged(true);
#endif

    size_t i;
    for (i = 0; i < m_bundles.GetCount(); i ++)
    {
        wxBitmapPack& bundle = m_bundles[i];
        wxASSERT(!bundle.GetName().IsEmpty());

        if (!bundle.GetName().IsEmpty())
        {
            wxBitmap bitmap(bundle.GetBitmap(scaledSize));
            if (bitmap.IsOk())
            {
                imageList->AddBitmap(bundle.GetName(), bitmap);
            }
        }
    }

    return true;
}
