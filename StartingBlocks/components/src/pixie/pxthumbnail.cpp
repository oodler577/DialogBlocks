/////////////////////////////////////////////////////////////////////////////
// Name:        pxthumbnail.cpp
// Purpose:     Thumbnail classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-07
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"

#include "pixie/pxthumbnail.h"

WX_DEFINE_OBJARRAY(pxThumbnailItemArray);

IMPLEMENT_DYNAMIC_CLASS(pxThumbnailItem, wxObject)

IMPLEMENT_DYNAMIC_CLASS(pxThumbnailBundle, wxObject)

// Copy
void pxThumbnailItem::Copy(const pxThumbnailItem& item)
{
    m_imageBlock = item.m_imageBlock;
    m_thumbnailSize = item.m_thumbnailSize;
    m_label = item.m_label;
    m_date = item.m_date;
}

// Save to stream
bool pxThumbnailItem::SaveStream(wxOutputStream& stream) const
{
    wxDataOutputStream dataStream(stream);
    dataStream << m_label;
    dataStream << m_date;
    dataStream << m_thumbnailSize.x << m_thumbnailSize.y;
    m_imageBlock.Write(stream, dataStream);

    return true;
}

// Load from stream
bool pxThumbnailItem::LoadStream(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    dataStream >> m_label;
    dataStream >> m_date;
    dataStream >> m_thumbnailSize.x >> m_thumbnailSize.y;
    m_imageBlock.Read(stream, dataStream);

    return true;
}

void pxThumbnailItem::SetThumbnail(const wxBitmap& bitmap, const wxString& label, const wxString& date)
{
    wxImage image = bitmap.ConvertToImage();
    SetThumbnail(image, label, date);
}

void pxThumbnailItem::SetThumbnail(const wxImage& image, const wxString& label, const wxString& date)
{
    if (!date.IsEmpty())
        m_date = date;
    else
        m_date = wxDateTime::Now().Format();

    m_label = label;
    m_thumbnailSize = wxSize(image.GetWidth(), image.GetHeight());
    m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_JPEG);
}

wxBitmap pxThumbnailItem::GetBitmap()
{
    wxImage image;
    if (m_imageBlock.Load(image))
        return wxBitmap(image);
    else
        return wxBitmap();
}

// Copy
void pxThumbnailBundle::Copy(const pxThumbnailBundle& bundle)
{
    m_thumbnailItems = bundle.m_thumbnailItems;
}

// Save to stream
bool pxThumbnailBundle::SaveStream(wxOutputStream& stream) const
{
    wxDataOutputStream dataStream(stream);
    dataStream << (int) m_thumbnailItems.GetCount();

    size_t i;
    for (i = 0; i < m_thumbnailItems.GetCount(); i++)
        m_thumbnailItems[i].SaveStream(stream);

    return true;
}

// Load from stream
bool pxThumbnailBundle::LoadStream(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    int count = 0;
    dataStream >> count;

    size_t i;
    for (i = 0; i < (size_t) count; i++)
    {
        pxThumbnailItem item;
        if (item.LoadStream(stream))
            m_thumbnailItems.Add(item);
    }

    return true;
}

// Find best thumbnail item for size. Pass desired size; the actual size
// is assigned back to the size parameter.
pxThumbnailItem* pxThumbnailBundle::FindThumbnail(wxSize& size, bool onlyThisSize) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_thumbnailItems[i].GetSize() == size)
            return & m_thumbnailItems[i];
    }
    if (GetCount() > 0 && !onlyThisSize)
    {
        size = m_thumbnailItems[0].GetSize();
        return & m_thumbnailItems[0];
    }
    return NULL;    
}

void pxThumbnailBundle::AddThumbnail(const wxImage& image, const wxString& label, const wxString& date)
{
    wxSize sz = wxSize(image.GetWidth(), image.GetHeight());

    pxThumbnailItem* item = FindThumbnail(sz, true);
    if (item)
        item->SetThumbnail(image, label, date);
    else
    {
        m_thumbnailItems.Add(pxThumbnailItem());
        m_thumbnailItems[m_thumbnailItems.GetCount()-1].SetThumbnail(image, label, date);
    }
}

void pxThumbnailBundle::AddThumbnail(const wxBitmap& bitmap, const wxString& label, const wxString& date)
{
    wxSize sz = wxSize(bitmap.GetWidth(), bitmap.GetHeight());

    pxThumbnailItem* item = FindThumbnail(sz, true);
    if (item)
        item->SetThumbnail(bitmap, label, date);
    else
    {
        m_thumbnailItems.Add(pxThumbnailItem());
        m_thumbnailItems[m_thumbnailItems.GetCount()-1].SetThumbnail(bitmap, label, date);
    }
}
