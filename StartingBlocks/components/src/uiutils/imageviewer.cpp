/////////////////////////////////////////////////////////////////////////////
// Name:        imageviewer.h
// Purpose:     Image viewer class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-29
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dirdlg.h"
#include "wx/dcbuffer.h"

#include "uiutils/uiutils.h"
#include "uiutils/imageviewer.h"
#include "core/wxcompat.h"

#define USE_MAC_HDPI 1

IMPLEMENT_CLASS(wxImageViewer, wxScrolledWindow)

BEGIN_EVENT_TABLE(wxImageViewer, wxScrolledWindow)
    EVT_PAINT(wxImageViewer::OnPaint)
    EVT_ERASE_BACKGROUND(wxImageViewer::OnEraseBackground)
    EVT_CHAR(wxImageViewer::OnChar)
    EVT_RIGHT_UP(wxImageViewer::OnRightUp)
    EVT_LEFT_UP(wxImageViewer::OnLeftUp)
    EVT_LEFT_DCLICK(wxImageViewer::OnLeftDoubleClick)
END_EVENT_TABLE()

wxImageViewer::wxImageViewer( wxWindow *parent, wxWindowID id,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxScrolledWindow(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL|wxFULL_REPAINT_ON_RESIZE)
{
    if (UIUtilities::UsingDarkTheme())
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    else
        SetBackgroundColour(wxColour(128,128,128));

    SetBackgroundStyle(wxBG_STYLE_CUSTOM);

    m_zoomLevel = -1;
    m_padding = 0;
    m_captionFont = *wxNORMAL_FONT;
    m_captionFont.SetWeight(wxFONTWEIGHT_BOLD);
    m_captionColour = *wxWHITE;
    m_hasImageBorder = true;
}

void wxImageViewer::OnEraseBackground(wxEraseEvent& WXUNUSED(event))
{
}

void wxImageViewer::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxBufferedPaintDC dc(this);

    wxRect rect;
    GetPictureRect(rect);
    EraseBackground(rect, dc);

    PrepareDC(dc);

    if (m_bitmap.Ok())
    {
        int borderSize = 1 + m_padding;

        // The picture rect actually includes the border size,
        // so subtract it for the actual image size.
        wxRect bitmapRect = rect;
        bitmapRect.width = wxMax(0, bitmapRect.width - 2*borderSize);
        bitmapRect.height = wxMax(0, bitmapRect.height - 2*borderSize);
        bitmapRect.x += borderSize;
        bitmapRect.y += borderSize;

        if ((!m_cachedBitmap.Ok() ||
            (bitmapRect.GetWidth() != wxBitmapGetScaledWidth(m_cachedBitmap)) ||
            (bitmapRect.GetHeight() != wxBitmapGetScaledHeight(m_cachedBitmap)))
            && bitmapRect.GetWidth() > 0 && bitmapRect.GetHeight() > 0)
        {
            // Don't do the scaling unnecesarily
            if (bitmapRect.GetWidth() == wxBitmapGetScaledWidth(m_bitmap) &&
                bitmapRect.GetHeight() == wxBitmapGetScaledHeight(m_bitmap))
            {
                m_cachedBitmap = m_bitmap;
            }
            else
            {
#if USE_MAC_HDPI && wxCHECK_VERSION(3,0,0)
                if (m_bitmap.GetScaleFactor() > 1.0)
                {
                    m_cachedBitmap = wxBitmap(m_bitmap.ConvertToImage().Scale(2*bitmapRect.GetWidth(), 2*bitmapRect.GetHeight(), wxIMAGE_QUALITY_HIGH),
                        -1, 2.0);
                }
                else
#endif
                    m_cachedBitmap = wxBitmap(m_bitmap.ConvertToImage().Scale(bitmapRect.GetWidth(), bitmapRect.GetHeight(), wxIMAGE_QUALITY_HIGH));
            }
        }
        
        if (m_cachedBitmap.Ok())
        {
            wxRect borderRect = rect;
            borderRect.x += m_padding;
            borderRect.y += m_padding;
            borderRect.width -= 2*m_padding;
            borderRect.height -= 2*m_padding;

            if (HasCaption())
            {
                int textW, textH;
                dc.SetFont(m_captionFont);
                dc.GetTextExtent(m_caption, & textW, & textH);
                int x = wxMax(0, (GetClientSize().x - textW)/2);
                int y = rect.GetBottom()+1;
                dc.SetBackgroundMode(wxTRANSPARENT);
                dc.SetTextForeground(m_captionColour);
                dc.DrawText(m_caption, x, y);
            }

            if (GetHasImageBorder())
                DrawBorder(dc, borderRect);
            dc.DrawBitmap(m_cachedBitmap, bitmapRect.x, bitmapRect.y, true);
        }
    }
}

void wxImageViewer::SetBitmap(const wxImage& image)
{
#if wxVERSION_NUMBER > 2302
    m_bitmap = wxBitmap(image);
#else
    m_bitmap = image.ConvertToBitmap();
#endif
    m_cachedBitmap = wxNullBitmap;
    Refresh();
}

void wxImageViewer::SetBitmap(const wxBitmap& bitmap)
{
    m_bitmap = bitmap;
    m_cachedBitmap = wxNullBitmap;
    Refresh();
}

void wxImageViewer::Clear()
{
    m_bitmap = wxNullBitmap;
    m_cachedBitmap = wxNullBitmap;
    Refresh();
}

void wxImageViewer::OnRightUp(wxMouseEvent& WXUNUSED(event))
{
#if 0
    wxPictureBrowser* frame = (wxPictureBrowser*) GetParent();
    wxMenu* menu = NULL;
    if (frame->IsFullScreen())
        menu = frame->m_fullScreenMenu;
    else
        menu = frame->m_menu;

    PopupMenu(menu, event.GetPosition());
#endif
}

void wxImageViewer::OnLeftUp(wxMouseEvent& event)
{
    wxCommandEvent cmdEvent(wxEVT_COMMAND_LEFT_CLICK, GetId());
    cmdEvent.SetEventObject(this);
    if (!GetEventHandler()->ProcessEvent(cmdEvent))
        event.Skip();
}

void wxImageViewer::OnLeftDoubleClick(wxMouseEvent& event)
{
    wxCommandEvent cmdEvent(wxEVT_COMMAND_LEFT_DCLICK, GetId());
    cmdEvent.SetEventObject(this);
    if (!GetEventHandler()->ProcessEvent(cmdEvent))
        event.Skip();
}

void wxImageViewer::OnChar(wxKeyEvent& event)
{
#if 0
    // Key events handled by accelerators for now, except for
    // Escape
    if (event.GetKeyCode() == WXK_ESCAPE)
    {
        wxPictureBrowser* frame = (wxPictureBrowser*) GetParent();
        wxCommandEvent cmdEvent;
        frame->OnCancelFullscreen(cmdEvent);
    }
    else
#endif
        event.Skip();
}

bool wxImageViewer::GetPictureRect(wxRect& rect) const
{
    if (m_bitmap.IsOk())
    {
        wxSize sz = GetClientSize();
        int textW = 0, textH = 0;
        if (HasCaption())
        {
            wxClientDC dc((wxWindow*) this);
            dc.SetFont(m_captionFont);
            dc.GetTextExtent(m_caption, & textW, & textH);

            sz.y -= textH;
            sz.y -= 2; // gap between picture and caption, and caption and window edge
        }

        int w = wxBitmapGetScaledWidth(m_bitmap);
        int h = wxBitmapGetScaledHeight(m_bitmap);
        int scaledWindowW;
        int scaledWindowH;
        int x, y;
        int borderSize = 1 + m_padding;
            
        if (GetZoomLevel() == -1)
        {
            double scale = 0;
            double scaleX = 1.0;
            double scaleY = 1.0;
            if (w > sz.x)
                scaleX = ((double) sz.x - 2*borderSize)/(double) w;
            if (h > sz.y)
                scaleY = ((double) sz.y - 2*borderSize)/(double) h;
            scale = wxMin(scaleX, scaleY);

            scaledWindowW = int((wxBitmapGetScaledWidth(m_bitmap)) * scale);
            scaledWindowH = int((wxBitmapGetScaledHeight(m_bitmap)) * scale);
        }
        else
        {
            long zoomLevel = GetZoomLevel();
            if (zoomLevel <= 0)
                zoomLevel = 100;
            if (zoomLevel > 500)
                zoomLevel = 100;

            double scale = ((double) zoomLevel) / 100.0 ;

            scaledWindowW = int((wxBitmapGetScaledWidth(m_bitmap) * scale));
            scaledWindowH = int((wxBitmapGetScaledHeight(m_bitmap) * scale));
        }
        scaledWindowW += 2*borderSize;
        scaledWindowH += 2*borderSize;

        x = wxMax(0, (sz.x - scaledWindowW)/2);
        y = wxMax(0, (sz.y - scaledWindowH)/2);

        rect.x = x;
        rect.y = y;
        rect.width = scaledWindowW;
        rect.height = scaledWindowH;
        
        return true;
    }
    return false;
}

// Get size of bitmap that will fit in viewer (without borders)
wxSize wxImageViewer::GetMaxPictureSize() const
{
    wxSize sz = GetClientSize();
    int borderSize = 1 + m_padding;
    sz.x -= (2 * borderSize);
    sz.y -= (2 * borderSize);
    return sz;
}

void wxImageViewer::UpdateScrollbarSizes()
{
    if (m_bitmap.Ok())
    {
        wxRect pictureRect; 
        if (GetZoomLevel() == -1 || !GetPictureRect(pictureRect))
        {
            SetScrollbars(0, 0, 0, 0);
            return;
        }
        wxSize sz = GetClientSize();

        int horzScrollLength, vertScrollLength;
        int ppuX = 1, ppuY = 1;

        if (pictureRect.GetWidth() > sz.x)
        {
            horzScrollLength = (pictureRect.GetWidth() / ppuX) ;
            if (horzScrollLength * ppuX < pictureRect.GetWidth())
                horzScrollLength ++;
        }
        else
            horzScrollLength = pictureRect.GetWidth();

        if (pictureRect.GetHeight() > sz.y)
        {
            vertScrollLength = (pictureRect.GetHeight() / ppuY);
            if (vertScrollLength * ppuY < pictureRect.GetHeight())
                vertScrollLength ++;
        }
        else
            vertScrollLength = pictureRect.GetHeight();

        SetScrollbars(ppuX, ppuY, horzScrollLength, vertScrollLength);
    }
    else
        SetScrollbars(0, 0, 0, 0);

}

void wxImageViewer::EraseBackground(const wxRect& WXUNUSED(exceptRect), wxDC& dc)
{
    wxSize sz = GetClientSize();

    wxColour colour = GetBackgroundColour();
    // wxColour colour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    wxBrush brush(colour, wxBRUSHSTYLE_SOLID);
    wxPen pen(colour, 1, wxPENSTYLE_SOLID);
    dc.SetBrush(brush);
    dc.SetPen(pen);

    dc.DrawRectangle(wxPoint(0, 0), sz);
}

void wxImageViewer::DrawBorder(wxDC& dc, const wxRect& rect)
{
    //dc.SetPen(*wxWHITE_PEN);
    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(rect);
}
