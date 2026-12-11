/////////////////////////////////////////////////////////////////////////////
// Name:        pxthumbnail.h
// Purpose:     Thumbnail classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-07
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PX_PXTHUMBNAIL_H_
#define _PX_PXTHUMBNAIL_H_

#include "thumbnail/thumbnailctrl.h"
//#include "imageutils/imagecache.h"
#include "imageutils/imageblock.h"
#include "wx/dynarray.h"

/*!
    @class pxThumbnailItem
 */

class pxThumbnailItem: public wxObject
{
DECLARE_DYNAMIC_CLASS(pxThumbnailItem)

public:

    /// Constructor
    pxThumbnailItem() { Init(); }
    pxThumbnailItem(const pxThumbnailItem& item) { Copy(item); }

    /// Destructor.
    ~pxThumbnailItem() {}

    /// Init
    void Init() {}

    /// Copy
    void Copy(const pxThumbnailItem& item);

    /// Assignment
    void operator=(const pxThumbnailItem& item) { Copy(item); }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream) const;

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);


// Accessors

    void SetThumbnail(const wxImage& image, const wxString& label, const wxString& date = wxEmptyString);
    void SetThumbnail(const wxBitmap& bitmap, const wxString& label, const wxString& date = wxEmptyString);

    wxImageBlock& GetImageBlock() { return m_imageBlock; }
    const wxImageBlock& GetImageBlock() const { return m_imageBlock; }

    wxBitmap GetBitmap();

    void SetSize(const wxSize& sz) { m_thumbnailSize = sz; }
    wxSize GetSize() const { return m_thumbnailSize; }

    void SetLabel(const wxString& label) { m_label = label; }
    wxString GetLabel() const { return m_label; }

    void SetDate(const wxString& date) { m_date = date; }
    wxString GetDate() const { return m_date; }

protected:
    wxImageBlock    m_imageBlock;
    wxSize          m_thumbnailSize;
    wxString        m_label;
    wxString        m_date;
};

WX_DECLARE_OBJARRAY(pxThumbnailItem, pxThumbnailItemArray);

/*!
  @class pxThumbnailBundle

  An array of thumbnails; we might store several different resolutions
  in the thumbnail object.
 */

class pxThumbnailBundle: public wxObject
{
DECLARE_DYNAMIC_CLASS(pxThumbnailBundle)

public:

    /// Constructor
    pxThumbnailBundle() { Init(); }
    pxThumbnailBundle(const pxThumbnailBundle& bundle) { Copy(bundle); }

    /// Destructor.
    ~pxThumbnailBundle() {}

    /// Init
    void Init() {}

    /// Copy
    void Copy(const pxThumbnailBundle& bundle);

    /// Assignment
    void operator=(const pxThumbnailBundle& bundle) { Copy(bundle); }

    /// Save to stream
    virtual bool SaveStream(wxOutputStream& stream) const;

    /// Load from stream
    virtual bool LoadStream(wxInputStream& stream);

    /// Find best thumbnail item for size. Pass desired size; the actual size
    /// is assigned back to the size parameter.
    pxThumbnailItem* FindThumbnail(wxSize& size, bool onlySpecifiedSize = false) const;

    /// Add thumbnail
    void AddThumbnail(const pxThumbnailItem& item) { m_thumbnailItems.Add(item); }
    void AddThumbnail(const wxImage& image, const wxString& label, const wxString& date = wxEmptyString);
    void AddThumbnail(const wxBitmap& bitmap, const wxString& label, const wxString& date = wxEmptyString);

    /// Gets the item count
    size_t GetCount() const { return m_thumbnailItems.GetCount(); }

    /// Gets an item
    const pxThumbnailItem& GetItem(size_t i) const { return m_thumbnailItems[i]; }
    pxThumbnailItem& GetItem(size_t i) { return m_thumbnailItems[i]; }

// Accessors

    pxThumbnailItemArray& GetThumbnailItems() { return m_thumbnailItems; }
    const pxThumbnailItemArray& GetThumbnailItems() const { return m_thumbnailItems; }

protected:
    pxThumbnailItemArray    m_thumbnailItems;
};

#endif
    // _PX_PXTHUMBNAIL_H_

