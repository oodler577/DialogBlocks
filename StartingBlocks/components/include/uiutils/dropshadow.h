///////////////////////////////////////////////////////////////////////////////
// Name:        dropshadow.h
// Purpose:     Class to draw a drop shadow behind a window.
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-29
// RCS-ID:      $$
// Copyright:   (c) 2008 Julian Smart
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _DROPSHADOW_H_
#define _DROPSHADOW_H_

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// wxDropShadowRenderer
// ----------------------------------------------------------------------------

class wxDropShadowRenderer: public wxObject
{
public:
    // construction
    // ------------

    wxDropShadowRenderer(int cornerOffset = 0)
    {
        Init();
        m_cornerOffset = cornerOffset;
    }

    wxDropShadowRenderer(const wxDropShadowRenderer& dropShadow)
    {
        Init();
        Copy(dropShadow);
    }

    void operator=(const wxDropShadowRenderer& dropShadow)
    {
        Copy(dropShadow);
    }

    // dtor
    virtual ~wxDropShadowRenderer();

    // copy
    void Copy(const wxDropShadowRenderer& dropShadow);

    // common part of all ctors
    void Init();

    // render
    bool Draw(const wxRect& rect, wxDC& dc);

    // tile (draw a row or column)
    bool TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap, bool isHorizontal);

    // accessors
    // ---------

    // get/set bitmap
    const wxBitmap& GetBitmap(size_t i) const { return m_bitmaps[i]; }
    void SetBitmap(size_t i, const wxBitmap& bitmap) { m_bitmaps[i] = bitmap; }

    // clear bitmaps
    void ClearBitmaps();

    // are the bitmaps valid? Just test one.
    bool IsValid() const { return m_bitmaps[0].IsOk(); }

    // get/set corner offset (same in both directions)
    int GetCornerOffset() const { return m_cornerOffset; }
    void SetCornerOffset(int offset) { m_cornerOffset = offset; }

    enum {
        wxDropShadowTopLeft = 0,
        wxDropShadowTopRight,
        wxDropShadowBottomRight,
        wxDropShadowBottomLeft,
        wxDropShadowTop,
        wxDropShadowRight,
        wxDropShadowBottom,
        wxDropShadowLeft
    };
protected:

    // bitmaps
    wxBitmap    m_bitmaps[8];

    // corner offset
    int         m_cornerOffset;

    DECLARE_ABSTRACT_CLASS(wxDropShadowRenderer)
};

#endif
  // _DROPSHADOW_H_
