    ///////////////////////////////////////////////////////////////////////////////
// Name:        dropshadow.cpp
// Purpose:     Class to draw a drop shadow behind a window.
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-29
// RCS-ID:      $$
// Copyright:   (c) 2008 Julian Smart
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/dropshadow.h"

// ============================================================================
// implementation
// ============================================================================

IMPLEMENT_ABSTRACT_CLASS(wxDropShadowRenderer, wxObject)

// ----------------------------------------------------------------------------
// constructors and destructors
// ----------------------------------------------------------------------------

wxDropShadowRenderer::~wxDropShadowRenderer()
{
}

void wxDropShadowRenderer::Init()
{
    m_cornerOffset = 0;
}

// clear bitmaps
void wxDropShadowRenderer::ClearBitmaps()
{
    size_t i;
    for (i = 0; i < 8; i++)
    {
        m_bitmaps[i] = wxNullBitmap;
    }
}

void wxDropShadowRenderer::Copy(const wxDropShadowRenderer& dropShadow)
{
    m_cornerOffset = dropShadow.m_cornerOffset;

    size_t i;
    for (i = 0; i < 8; i++)
    {
        m_bitmaps[i] = dropShadow.m_bitmaps[i];
    }
}

// render
bool wxDropShadowRenderer::Draw(const wxRect& rect, wxDC& dc)
{
    wxRect dropShadowRectTopLeft;
    wxRect dropShadowRectTopRight;
    wxRect dropShadowRectBottomRight;
    wxRect dropShadowRectBottomLeft;

    int bitmapSize = 80;

    wxRect topClippingRect(0, 0, rect.x + rect.width + bitmapSize, rect.y);
    wxRect rightClippingRect(rect.x + rect.width, rect.y, bitmapSize, rect.height);
    wxRect bottomClippingRect(0, rect.y + rect.height, rect.x + rect.width + bitmapSize, bitmapSize);
    wxRect leftClippingRect(0, rect.y, rect.x, rect.height);
    
    // Experimental

    if (m_bitmaps[wxDropShadowTopLeft].Ok())
    {
        // Top left
        size_t i;
        for (i = 0; i < 2; i++)
        {
            if (i == 0)
                dc.SetClippingRegion(topClippingRect);
            else
                dc.SetClippingRegion(leftClippingRect);

            wxPoint pt;
            pt.x = rect.x - m_bitmaps[wxDropShadowTopLeft].GetWidth() + m_cornerOffset;
            pt.y = rect.y - m_bitmaps[wxDropShadowTopLeft].GetHeight() + m_cornerOffset;

#ifdef __WXMAC__
            // Necessary on Mac to avoid grey lines at top-left, visible in dark mode. Other platforms?
            pt.x += 1;
            pt.y += 1;
#endif
            dropShadowRectTopLeft = wxRect(pt, wxSize(m_bitmaps[wxDropShadowTopLeft].GetWidth(), m_bitmaps[wxDropShadowTopLeft].GetHeight()));

            dc.DrawBitmap(m_bitmaps[wxDropShadowTopLeft], pt, true);
            dc.DestroyClippingRegion();
        }
    }

    if (m_bitmaps[wxDropShadowTopRight].Ok())
    {
        size_t i;
        for (i = 0; i < 2; i++)
        {
            if (i == 0)
                dc.SetClippingRegion(topClippingRect);
            else
                dc.SetClippingRegion(rightClippingRect);

            // Top right
            wxPoint pt;
            pt.x = rect.x + rect.width - m_cornerOffset;
            pt.y = rect.y - m_bitmaps[wxDropShadowTopRight].GetHeight() + m_cornerOffset;

            dropShadowRectTopRight = wxRect(pt, wxSize(m_bitmaps[wxDropShadowTopRight].GetWidth(), m_bitmaps[wxDropShadowTopRight].GetHeight()));

            dc.DrawBitmap(m_bitmaps[wxDropShadowTopRight], pt, true);

            dc.DestroyClippingRegion();
        }
    }

    if (m_bitmaps[wxDropShadowBottomRight].Ok())
    {
        // Bottom right
        size_t i;
        for (i = 0; i < 2; i++)
        {
            if (i == 0)
                dc.SetClippingRegion(bottomClippingRect);
            else
                dc.SetClippingRegion(rightClippingRect);

            wxPoint pt;
            pt.x = rect.x + rect.width - m_cornerOffset;
            pt.y = rect.y + rect.height - m_cornerOffset;
            
            dropShadowRectBottomRight = wxRect(pt, wxSize(m_bitmaps[wxDropShadowBottomRight].GetWidth(), m_bitmaps[wxDropShadowBottomRight].GetHeight()));
            
            dc.DrawBitmap(m_bitmaps[wxDropShadowBottomRight], pt, true);

            dc.DestroyClippingRegion();
        }
    }

    if (m_bitmaps[wxDropShadowBottomLeft].Ok())
    {
        // Bottom right
        size_t i;
        for (i = 0; i < 2; i++)
        {
            if (i == 0)
                dc.SetClippingRegion(bottomClippingRect);
            else
                dc.SetClippingRegion(leftClippingRect);

            wxPoint pt;
            pt.x = rect.x - m_bitmaps[wxDropShadowBottomLeft].GetWidth() + m_cornerOffset;
            pt.y = rect.y + rect.height - m_cornerOffset;

            dropShadowRectBottomLeft = wxRect(pt, wxSize(m_bitmaps[wxDropShadowBottomLeft].GetWidth(), m_bitmaps[wxDropShadowBottomLeft].GetHeight()));

            dc.DrawBitmap(m_bitmaps[wxDropShadowBottomLeft], pt, true);

            dc.DestroyClippingRegion();
        }
    }

    if (m_bitmaps[wxDropShadowTop].Ok())
    {
        // Top
        // int bitmapWidth = m_bitmaps[wxDropShadowTop].GetWidth();
        int bitmapHeight = m_bitmaps[wxDropShadowTop].GetHeight();
        wxPoint pos(dropShadowRectTopLeft.x + dropShadowRectTopLeft.width,
                    rect.y - bitmapHeight);
        wxRect areaRect(pos, wxSize(dropShadowRectTopRight.x - pos.x, bitmapHeight));

        TileBitmap(areaRect, dc, m_bitmaps[wxDropShadowTop], true);
    }

    if (m_bitmaps[wxDropShadowRight].Ok())
    {
        // Right
        int bitmapWidth = m_bitmaps[wxDropShadowRight].GetWidth();
        // int bitmapHeight = m_bitmaps[wxDropShadowRight].GetHeight();
        wxPoint pos(rect.x + rect.width, dropShadowRectTopRight.y + dropShadowRectTopRight.height);
        wxRect areaRect(pos, wxSize(bitmapWidth, dropShadowRectBottomRight.y - pos.y));

        TileBitmap(areaRect, dc, m_bitmaps[wxDropShadowRight], false);
    }

    if (m_bitmaps[wxDropShadowBottom].Ok())
    {
        // Bottom
        // int bitmapWidth = m_bitmaps[wxDropShadowBottom].GetWidth();
        int bitmapHeight = m_bitmaps[wxDropShadowBottom].GetHeight();
        wxPoint pos(dropShadowRectTopLeft.x + dropShadowRectTopLeft.width,
                    rect.y + rect.height);
        wxRect areaRect(pos, wxSize(dropShadowRectBottomRight.x - pos.x, bitmapHeight));

        TileBitmap(areaRect, dc, m_bitmaps[wxDropShadowBottom], true);
    }

    if (m_bitmaps[wxDropShadowLeft].Ok())
    {
        // Left
        int bitmapWidth = m_bitmaps[wxDropShadowLeft].GetWidth();
        // int bitmapHeight = m_bitmaps[wxDropShadowLeft].GetHeight();
        wxPoint pos(rect.x - bitmapWidth,
                    dropShadowRectTopLeft.y + dropShadowRectTopLeft.height);
        wxRect areaRect(pos, wxSize(bitmapWidth, dropShadowRectBottomLeft.y - pos.y));

        TileBitmap(areaRect, dc, m_bitmaps[wxDropShadowLeft], false);
    }

    return true;
}

// tile (draw a row or column)
bool wxDropShadowRenderer::TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap, bool isHorizontal)
{
    dc.SetClippingRegion(rect);

    int bitmapWidth = bitmap.GetWidth();
    int bitmapHeight = bitmap.GetHeight();

    if (isHorizontal)
    {
        int i;
        for (i = rect.x; i <= (rect.x + rect.width /* - bitmapWidth */); i += bitmapWidth)
        {
            dc.DrawBitmap(bitmap, wxPoint(i, rect.y), true);
        }
    }
    else
    {
        int i;
        for (i = rect.y; i <= (rect.y + rect.height /* - bitmapHeight */); i += bitmapHeight)
        {
            dc.DrawBitmap(bitmap, wxPoint(rect.x, i), true);
        }
    }

    dc.DestroyClippingRegion();

    return true;
}

