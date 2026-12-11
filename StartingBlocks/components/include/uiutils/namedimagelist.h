/////////////////////////////////////////////////////////////////////////////
// Name:        namedimagelist.h
// Purpose:     An image list wrapper with named images
// Author:      Julian Smart
// Modified by:
// Created:     2014-11-16
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_NAMEDIMAGELIST_H_
#define _WX_NAMEDIMAGELIST_H_

#include "wx/imaglist.h"
#include "wx/hash.h"
#include "wx/dynarray.h"
#include "uiutils/uiutils.h"

WX_DECLARE_STRING_HASH_MAP(int, wxNamedImageListHashMap);

/// A container for the image list allowing images to be accessed by name

class wxNamedImageList
{
public:
    wxNamedImageList(const wxSize& sz = wxDefaultSize, wxImageList* imageList = NULL, bool owned = false) { Init(); m_size = sz; Set(imageList, owned); }
    virtual ~wxNamedImageList();

    /// Initialisation
    void Init();

    /// Sets the image list
    void Set(wxImageList* imageList = NULL, bool owned = false);

    /// Creates an owned image list
    void CreateImageList(const wxSize& sz);

    /// Does this object own the image list?
    bool Owns() const { return m_owned; }

    /// Get the image list
    wxImageList* GetImageList() const { return m_imageList; }

    /// Deletes the image list if present and owned
    void Reset();

    /// Clears the image list
    void Clear();

    /// Adds an icon
    bool AddIcon(const wxString& name, const wxIcon& icon);

    /// Adds a bitmap
    bool AddBitmap(const wxString& name, const wxBitmap& bitmap);

    /// Finds the index in the image list, from the given icon name.
    int FindIconIndex(const wxString& name) const;

    /// Gets the icon from the list.
    wxIcon FindIcon(const wxString& name) const;

    /// Gets the bitmap from the list.
    wxBitmap FindBitmap(const wxString& name) const;

    /// Does this contain an image list?
    bool IsOk() const { return (m_imageList != NULL); }

    /// Gets the size for this image list
    wxSize GetSize() const { return m_size; }
    void SetSize(const wxSize& sz) { m_size = sz; }

    /// Gets the count for this image list
    size_t GetCount() const;

    wxImageList*            m_imageList;
    wxSize                  m_size;
    bool                    m_owned;
    wxNamedImageListHashMap m_hashMap;
};

/// An enhanced version of wxNamedImageList allowing images to be accessed by name,
/// but allowing multiple sizes and therefore maintaining multiple image lists.
/// All image lists must be owned by this class, not deleted by calling code.

WX_DEFINE_ARRAY_PTR(wxNamedImageList*, wxNamedImageListArray);

class wxImageListManager
{
public:
    wxImageListManager() { Init(); }
    virtual ~wxImageListManager();

    /// Initialisation
    void Init() {}

    /// Returns the array of named lists
    wxNamedImageListArray& GetNamedImageLists() { return m_namedImageLists; }

    /// Returns the number of named lists
    size_t GetCount() const { return m_namedImageLists.GetCount(); }

    /// Returns the named image list for the given size
    wxNamedImageList* GetNamedImageList(const wxSize& sz) const;

    /// Gets the image list for the given size
    wxImageList* GetImageList(const wxSize& sz) const;

    /// Finds or creates a named image list for the given size
    wxNamedImageList* FindOrCreateNamedImageList(const wxSize& sz);

    /// Creates an image list with this size, if not already created.
    void CreateImageList(const wxSize& sz);

    /// Finds or creates an image list for the given size
    wxImageList* FindOrCreateImageList(const wxSize& sz);

    /// Finds the index and named image list of the largest bitmap
    int FindLargestBitmap(const wxString& name, wxNamedImageList** namedImageList) const;

    /// Clears the image lists
    void Clear();

    /// Adds an icon
    bool AddIcon(const wxString& name, const wxIcon& icon);

    /// Adds a bitmap
    bool AddBitmap(const wxString& name, const wxBitmap& bitmap);

    /// Finds the index in the image list, from the given icon name.
    /// If the size is not specified, the first image list is used.
    int FindIconIndex(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Gets the icon from the list.
    wxIcon FindIcon(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Gets the bitmap from the list.
    wxBitmap FindBitmap(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Finds or creates an icon at the appropriate size.
    wxIcon FindOrCreateIcon(const wxString& name, const wxSize& sz);
    int FindOrCreateIconIndex(const wxString& name, const wxSize& sz);

    /// Finds or creates a bitmap at the appropriate size.
    wxBitmap FindOrCreateBitmap(const wxString& name, const wxSize& sz);

    /// Adds an image by scaling an existing one
    bool AddScaledBitmap(const wxString& name, const wxSize& sz);

    /// Gets a size for the images based on availability of image lists and their
    /// sizes, and various options in HiDPI.
    wxSize DetermineImageListSize(const wxSize& targetSize, const wxWindow* win) const;

    /// Find the nearest smallest and largest named image lists (that contain actual images) and their
    /// percentage difference from the target width.
    bool FindNearestImageLists(int targetWidth, wxNamedImageList** smaller, int& smallerDiff, wxNamedImageList** larger, int& largerDiff) const;

    wxNamedImageListArray m_namedImageLists;
};

WX_DECLARE_OBJARRAY(wxBitmapPack, wxBitmapPackArray);

/// A class for storing bitmap bundles by name, with the ability to create
/// image lists at a given size.

class wxBitmapPackStore
{
public:
    wxBitmapPackStore() { Init(); }
    wxBitmapPackStore(const wxBitmapPackStore& store) { Copy(store); }

    void Copy(const wxBitmapPackStore& store);
    void operator=(const wxBitmapPackStore& store) { Copy(store); }

    /// Initialisation
    void Init() {}

    /// Returns the bundles
    const wxBitmapPackArray& GetBundles() const { return m_bundles; }
    wxBitmapPackArray& GetBundles() { return m_bundles; }

    /// Returns the number of bundles
    size_t GetCount() const { return m_bundles.GetCount(); }

    /// Clears the bundles
    void Clear() { m_bundles.Clear(); m_hashMap.clear(); }

    /// Adds a bundle
    void Add(const wxBitmapPack& bundle);

    /// Finds an index into a bundle
    int GetBundleIndex(const wxString& name) const;

    /// Finds a bundle
    wxBitmapPack* GetBundle(const wxString& name) const;

    /// Get named bitmap
    wxBitmap GetBitmap(const wxString& name, const wxSize& sz);

    /// Get icon from named bitmap
    wxIcon GetIcon(const wxString& name, const wxSize& sz);

    /// Redo the hash map
    void Rehash();

    /// Gets a size for the images based on availability of images and their
    /// sizes, and various options in HiDPI.
    wxSize DetermineImageListSize(const wxSize& targetSize, const wxWindow* win) const;

    /// Adds a bitmap, i.e. a bundle with a single bitmap.
    bool AddBitmap(const wxString& name, const wxBitmap& bitmap);

    /// Populates a named image list at the given size - scaled if a window is provided
    bool Populate(wxNamedImageList* imageList, const wxSize& sz, const wxWindow* win = NULL);

#if 0
    /// Adds an icon
    bool AddIcon(const wxString& name, const wxIcon& icon);

    /// Adds a bitmap
    bool AddBitmap(const wxString& name, const wxBitmap& bitmap);

    /// Finds the index in the image list, from the given icon name.
    /// If the size is not specified, the first image list is used.
    int FindIconIndex(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Gets the icon from the list.
    wxIcon FindIcon(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Gets the bitmap from the list.
    wxBitmap FindBitmap(const wxString& name, const wxSize& sz = wxDefaultSize) const;

    /// Finds or creates an icon at the appropriate size.
    wxIcon FindOrCreateIcon(const wxString& name, const wxSize& sz);
    int FindOrCreateIconIndex(const wxString& name, const wxSize& sz);

    /// Finds or creates a bitmap at the appropriate size.
    wxBitmap FindOrCreateBitmap(const wxString& name, const wxSize& sz);

    /// Adds an image by scaling an existing one
    bool AddScaledBitmap(const wxString& name, const wxSize& sz);

    /// Gets a size for the images based on availability of image lists and their
    /// sizes, and various options in HiDPI.
    wxSize DetermineImageListSize(const wxSize& targetSize, const wxWindow* win) const;

    /// Find the nearest smallest and largest named image lists (that contain actual images) and their
    /// percentage difference from the target width.
    bool FindNearestImageLists(int targetWidth, wxNamedImageList** smaller, int& smallerDiff, wxNamedImageList** larger, int& largerDiff) const;
#endif

    wxBitmapPackArray     m_bundles;
    wxNamedImageListHashMap m_hashMap;
};

#endif
    // _WX_NAMEDIMAGELIST_H_
