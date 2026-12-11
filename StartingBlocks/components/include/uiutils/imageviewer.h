/////////////////////////////////////////////////////////////////////////////
// Name:        imageviewer.h
// Purpose:     Image viewer classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-29
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_IMAGEVIEWER_H_
#define _WX_IMAGEVIEWER_H_

#include "wx/image.h"

//----------------------------------------------------------------------------
// wxPictureBrowserWindow
//----------------------------------------------------------------------------

class wxImageViewer: public wxScrolledWindow
{
    DECLARE_CLASS(wxImageViewer)
public:
    // constructors and destructors
    wxImageViewer( wxWindow *parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = 0 );

    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnRightUp(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnLeftDoubleClick(wxMouseEvent& event);
    void SetBitmap(const wxImage& image);
    void SetBitmap(const wxBitmap& bitmap);
    void Clear();

    /// Zoom value is percentage proportion, or -1 to indicate
    /// fit to window
    long GetZoomLevel() const { return m_zoomLevel; }
    void SetZoomLevel(long zoomLevel) { m_zoomLevel = zoomLevel; }

    void UpdateScrollbarSizes();

    // Get size of rect including borders
    bool GetPictureRect(wxRect& rect) const ;

    // Get max size of bitmap that will fit in viewer (without borders)
    wxSize GetMaxPictureSize() const ;

    void EraseBackground(const wxRect& exceptRect, wxDC& dc);

    void DrawBorder(wxDC& dc, const wxRect& rect);
 
    // Border around image
    int GetPadding() const { return m_padding; }
    void SetPadding(int padding) { m_padding = padding; }

    /// Optional caption (works in fit-to-window mode only)
    const wxString& GetCaption() const { return m_caption; }
    void SetCaption(const wxString& caption) { m_caption = caption; }

    /// Sets/gets the caption font
    const wxFont& GetCaptionFont() const { return m_captionFont; }
    void SetCaptionFont(const wxFont& font) { m_captionFont = font; }

    /// Sets/gets the caption colour
    const wxColour& GetCaptionColour() const { return m_captionColour; }
    void SetCaptionColour(const wxColour& colour) { m_captionColour = colour; }

    bool HasCaption() const { return !m_caption.IsEmpty(); }

    void SetHasImageBorder(bool b) { m_hasImageBorder = b; }
    bool GetHasImageBorder() const { return m_hasImageBorder; }

private:
    wxBitmap    m_bitmap;
    wxBitmap    m_cachedBitmap; // possibly scaled
    long        m_zoomLevel;
    int         m_padding; // border around image
    wxString    m_caption;
    wxFont      m_captionFont;
    wxColour    m_captionColour;
    bool        m_hasImageBorder;

    DECLARE_EVENT_TABLE()
};

#endif
    // _WX_IMAGEVIEWER_H_

