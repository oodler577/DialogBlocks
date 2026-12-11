/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardshapes.cpp
// Purpose:     Pinboard shape classes
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardshapes.cpp,v 1.3 2007/11/03 20:18:46 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/filename.h"

#if !wxCHECK_VERSION(2,9,0)
#include "wx/effects.h"
#endif

#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "uiutils/uiutils.h"
#include "core/wxcompat.h"

#include "pinboard/pinboarddata.h"
#include "pinboard/pinboardshapes.h"
#include "pinboard/pinboardctrl.h"

wxMenu* wxPinboardShape::sm_contextMenu = NULL;

/*!
 * A list of shapes.
 */

IMPLEMENT_CLASS(wxPinboardShapes, wxObject)

wxPinboardShapes::wxPinboardShapes()
{
}

wxPinboardShapes::wxPinboardShapes(const wxPinboardShapes& shapes)
{
    Copy(shapes);
}

wxPinboardShapes::~wxPinboardShapes()
{
    ClearShapes();
}

void wxPinboardShapes::Copy(const wxPinboardShapes& shapes)
{
    ClearShapes();

    for (wxList::compatibility_iterator node = shapes.m_shapes.GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        m_shapes.Append(shape->Clone());
    }
}

/// Add a shape.
void wxPinboardShapes::AddShape(wxPinboardShape* shape, wxPinboardData* data)
{
    wxASSERT( !m_shapes.Member(shape) );
    m_shapes.Append(shape);

    shape->SetData(data);
}

/// Remove a shape.
void wxPinboardShapes::RemoveShape(wxPinboardShape* shape)
{
    m_shapes.DeleteObject(shape);
    shape->SetData(NULL);
}

/// Clears all shapes.
void wxPinboardShapes::ClearShapes()
{
    m_shapes.DeleteContents(true);
    m_shapes.Clear();
    m_shapes.DeleteContents(false);
}

/// Find all the shapes of the given alignment type
bool wxPinboardShapes::GetShapesForAlignment(wxPinboardShapeAlignment& alignment, wxList& shapes)
{
    for (wxList::compatibility_iterator node = m_shapes.GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

        if (shape->IsShown() && shape->GetAlignment() == alignment)
            shapes.Append(shape);
    }

    return shapes.GetCount() > 0;
}

/// Get list of shapes sorted alphabetically by name
void wxPinboardShapes::GetSortedShapes(const wxList& shapes, wxList& sortedShapes)
{
    sortedShapes.Clear();

    int n = 0;
    // This array's elements will correspond to the positions of the
    // shapes, so we can map from temporary names/positions to actual shapes
    wxArrayString unsortedNames;

    for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        wxString title(shape->GetCaption());

        wxString uniqueName(wxString::Format(wxT("%s-%d"), title.c_str(), n));

        unsortedNames.Add(uniqueName);

        n ++;
    }

    wxArrayString sortedNames(unsortedNames);
    sortedNames.Sort();

    size_t i;
    for (i = 0; i < sortedNames.GetCount(); i++)
    {
        wxString name(sortedNames[i]);
        int pos = unsortedNames.Index(name);
        wxPinboardShape* shape = (wxPinboardShape*) shapes.Item(pos)->GetData();
        sortedShapes.Append(shape);
    }
}

/// Moves the shape up the list (towards the start).
bool wxPinboardShapes::MoveShapeUp(wxPinboardShape* shape)
{
    if (CanMoveShapeUp(shape))
    {
        wxList::compatibility_iterator node = m_shapes.Find(shape);
        wxList::compatibility_iterator previous = node->GetPrevious();
        wxPinboardShape* previousData = (wxPinboardShape*) previous->GetData();
        node->SetData(previousData);
        previous->SetData(shape);
        return true;
    }
    else
        return false;
}

/// Returns @true if we can moves the shape up the list.
bool wxPinboardShapes::CanMoveShapeUp(wxPinboardShape* shape) const
{
    wxList::compatibility_iterator node = m_shapes.Find(shape);
    return (node != NULL && node->GetPrevious());
}

/// Moves the shape down the list (towards the end).
bool wxPinboardShapes::MoveShapeDown(wxPinboardShape* shape)
{
    if (CanMoveShapeDown(shape))
    {
        wxList::compatibility_iterator node = m_shapes.Find(shape);
        wxList::compatibility_iterator next = node->GetNext();
        wxPinboardShape* nextData = (wxPinboardShape*) next->GetData();
        node->SetData(nextData);
        next->SetData(shape);
        return true;
    }
    else
        return false;
}

/// Returns @true if we can moves the shape down the list.
bool wxPinboardShapes::CanMoveShapeDown(wxPinboardShape* shape) const
{
    wxList::compatibility_iterator node = m_shapes.Find(shape);
    return (node != NULL && node->GetNext());
}


/*!
 * A canvas shape.
 */

IMPLEMENT_CLASS(wxPinboardShape, wxEvtHandler)

wxPinboardShape::wxPinboardShape()
{
    Init();
}

void wxPinboardShape::Copy(const wxPinboardShape& shape)
{
    m_position = shape.m_position;
    m_shown = shape.m_shown;
    m_selected = false;
    m_size = shape.m_size;
    m_style = shape.m_style;
    m_captionHeight = shape.m_captionHeight;
    m_caption = shape.m_caption;
    m_backgroundColour = shape.m_backgroundColour;
    m_font = shape.m_font;
    m_textColour = shape.m_textColour;
    m_alignment = shape.m_alignment;
    m_saveable = shape.m_saveable;
    m_data = shape.m_data;
    m_borderWidth = shape.m_borderWidth;
}

wxPinboardShape::~wxPinboardShape()
{
}

void wxPinboardShape::Init()
{
    m_position = wxPoint(0, 0);
    m_shown = true;
    m_selected = false;
    m_style = wxPINBOARD_SHAPE_STYLE_DEFAULT;
    m_captionHeight = 0;
    m_backgroundColour = *wxWHITE;
    m_alignment = wxPINBOARD_ALIGN_NONE;
    m_saveable = true;
    m_textColour = *wxBLACK;
    m_data = NULL;
    m_borderWidth = wxPINBOARD_SHAPE_BORDER_WIDTH;
}

// Draw the background
void wxPinboardShape::DrawBackground(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    wxPoint pos = GetPosition();
    if (pt)
        pos = *pt;

    wxPen pen;

    wxBrush brush(m_backgroundColour, wxBRUSHSTYLE_SOLID);
    // wxBrush brush = *wxTRANSPARENT_BRUSH;

    if (flags & (wxPINBOARD_DRAW_FOCUSED|wxPINBOARD_DRAW_SELECTED))
    {
        wxColour outlineColour = GetFocusRectangleOutlineColour(data);
        int style = GetFocusRectangleOutlineStyle(data);
        pen = wxPen(outlineColour, 1, (wxPenStyle) style);
    }
    else
    {
        // pen = wxPen(*wxBLACK);
        // pen = wxPen(wxColour(128, 128, 128));
        if (GetBorderWidth() > 0)
            pen = wxPen(wxColour(100, 100, 100), GetBorderWidth());
        else
            pen = wxPen(m_backgroundColour, 1);
    }

    dc.SetPen(pen);
    dc.SetBrush(brush);

    dc.DrawRectangle(pos.x, pos.y, m_size.x, m_size.y);

    if (data->GetVisualProperties().GetShapeBackgroundStyle() == wxT("Bitmap") && data->GetVisualProperties().GetShapeBackgroundBitmap().Ok())
    {        
        int margin = 2 * GetBorderWidth();
        
        wxRect rect(pos, m_size);
        wxRect rect2(rect);
        rect2.x += margin;
        rect2.y += margin;
        rect2.width -= 2*margin;
        rect2.height -= 2*margin;
        
        dc.SetClippingRegion(rect2);
        
        wxBitmap textureBitmap(data->GetVisualProperties().GetShapeBackgroundBitmap());
        wxEffects effects;
        effects.TileBitmap(rect2, dc, textureBitmap);

        dc.DestroyClippingRegion();
    }    
}

// Not currently used
#if 0
// wxAuiBlendColour is used by wxAuiStepColour
static double wxBlendColour(double fg, double bg, double alpha)
{
    double result = bg + (alpha * (fg - bg));
    if (result < 0.0)
        result = 0.0;
    if (result > 255)
        result = 255;
    return result;
}

// wxAuiStepColour() it a utility function that simply darkens
// or lightens a color, based on the specified percentage
// ialpha of 0 would be completely black, 100 completely white
// an ialpha of 100 returns the same colour
static wxColor wxStepColour(const wxColor& c, int ialpha)
{
    if (ialpha == 100)
        return c;

    double r = c.Red(), g = c.Green(), b = c.Blue();
    double bg;

    // ialpha is 0..200 where 0 is completely black
    // and 200 is completely white and 100 is the same
    // convert that to normal alpha 0.0 - 1.0
    ialpha = wxMin(ialpha, 200);
    ialpha = wxMax(ialpha, 0);
    double alpha = ((double)(ialpha - 100.0))/100.0;

    if (ialpha > 100)
    {
        // blend with white
        bg = 255.0;
        alpha = 1.0 - alpha;  // 0 = transparent fg; 1 = opaque fg
    }
    else
    {
        // blend with black
        bg = 0.0;
        alpha = 1.0 + alpha;  // 0 = transparent fg; 1 = opaque fg
    }

    r = wxBlendColour(r, bg, alpha);
    g = wxBlendColour(g, bg, alpha);
    b = wxBlendColour(b, bg, alpha);

    return wxColour((unsigned char)r, (unsigned char)g, (unsigned char)b);
}
#endif

#if 0
static wxColor wxLightContrastColour(const wxColour& c)
{
    int amount = 120;

    // if the color is especially dark, then
    // make the contrast even lighter
    if (c.Red() < 128 && c.Green() < 128 && c.Blue() < 128)
        amount = 160;

    return wxStepColour(c, amount);
}
#endif

static void GetGradientColours(wxColour& col1, wxColour& col2, int flags)
{
#if 0 // def __WXMAC__
    wxBrush toolbarbrush;
    toolbarbrush.MacSetTheme( kThemeBrushToolbarBackground );
    wxColor base_colour = toolbarbrush.GetColour();
#else
    wxColor base_colour;
    if (flags & (wxPINBOARD_DRAW_SELECTED))
    {
        base_colour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
    }
    else
    {
        base_colour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
    }
#endif

    // TESTING
#if 1
    col1 = base_colour;
    col2 = base_colour;
#else
    // the base_colour is too pale to use as our base colour,
    // so darken it a bit --
    if ((255-base_colour.Red()) +
        (255-base_colour.Green()) +
        (255-base_colour.Blue()) < 60)
    {
        base_colour = wxStepColour(base_colour, 92);
    }

    wxColor darker1_colour = wxStepColour(base_colour, 85);
    wxColor darker2_colour = wxStepColour(base_colour, 75);
    wxColor darker3_colour = wxStepColour(base_colour, 60);
    //wxColor darker4_colour = wxStepColour(base_colour, 50);
    wxColor darker5_colour = wxStepColour(base_colour, 40);

    col1 = darker1_colour;
    col2 = wxStepColour(base_colour, 97);
#endif
}


static void DrawGradientRectangle(wxDC& dc,
                                  const wxRect& rect,
                                  const wxColour& start_color,
                                  const wxColour& end_color,
                                  int direction)
{
    int rd, gd, bd, high = 0;
    rd = end_color.Red() - start_color.Red();
    gd = end_color.Green() - start_color.Green();
    bd = end_color.Blue() - start_color.Blue();

    if (true) // (direction == wxAUI_GRADIENT_VERTICAL)
        high = rect.GetHeight()-1;
    else
        high = rect.GetWidth()-1;

    for (int i = 0; i <= high; ++i)
    {
        int r,g,b;


        r = start_color.Red() + (high <= 0 ? 0 : (((i*rd*100)/high)/100));
        g = start_color.Green() + (high <= 0 ? 0 : (((i*gd*100)/high)/100));
        b = start_color.Blue() + (high <= 0 ? 0 : (((i*bd*100)/high)/100));

        wxPen p(wxColor((unsigned char)r,
                        (unsigned char)g,
                        (unsigned char)b));
        dc.SetPen(p);

        if (true) // (direction == wxAUI_GRADIENT_VERTICAL)
            dc.DrawLine(rect.x, rect.y+i, rect.x+rect.width, rect.y+i);
        else
            dc.DrawLine(rect.x+i, rect.y, rect.x+i, rect.y+rect.height);
    }
}


// Draw the background
void wxPinboardShape::DrawCaption(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    if (GetStyle() & (wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW))
    {
        wxRect captionRect = GetCaptionRect(data, pt);
        
        wxColour captionColour = GetCaptionBackgroundColour(data);
        wxColour textColour = GetCaptionTextColour(data);

        // wxPen pen(*wxBLACK_PEN);
#if 0
        wxPen pen(wxColour(100, 100, 100));
        dc.SetPen(pen);
        dc.SetBrush(wxBrush(captionColour));

        dc.DrawRectangle(captionRect);
#endif

        wxColour col1, col2;
        GetGradientColours(col1, col2, flags);
        wxRect gradientRect = captionRect;
        gradientRect.Deflate(1,1);

#if 0
        if (flags & (wxPINBOARD_DRAW_FOCUSED|wxPINBOARD_DRAW_SELECTED))
        {
            int rendererFlags = 0;
            if (flags & wxPINBOARD_DRAW_FOCUSED)
                rendererFlags |= wxCONTROL_FOCUSED;
            if (flags & wxPINBOARD_DRAW_SELECTED)
                rendererFlags |= wxCONTROL_SELECTED;
            wxRendererNative::Get().DrawItemSelectionRect(data->GetPinboardCtrl(), dc, gradientRect, rendererFlags);
        }
        else
#endif
            DrawGradientRectangle(dc, gradientRect, col2, col1, 0);

        wxPen pen(wxColour(100, 100, 100));
        dc.SetPen(pen);
        dc.SetBrush(*wxTRANSPARENT_BRUSH /* wxBrush(captionColour) */);
        dc.DrawRectangle(captionRect);

        if (flags & wxPINBOARD_DRAW_FOCUSED)
        {
#ifdef __WXMSW__
            RECT mswRect;
            mswRect.left = captionRect.x;
            mswRect.top = captionRect.y;
            mswRect.bottom = captionRect.y + captionRect.height;
            mswRect.right = captionRect.x + captionRect.width;
            ::DrawFocusRect((HDC) dc.GetHDC(), & mswRect);
#else
            // For now, do nothing for focus rectangle on other platforms.
#if 0
            wxColour outlineColour = GetFocusRectangleOutlineColour(data);
            dc.SetBrush(* wxTRANSPARENT_BRUSH);
            dc.SetPen(wxPen(outlineColour));
            dc.DrawRectangle(captionRect);
#endif
#endif
        }

        if (!m_caption.IsEmpty() && data->GetPinboardCtrl())
        {
            if (data->GetVisualProperties().GetCaptionFont().Ok())
                dc.SetFont(data->GetVisualProperties().GetCaptionFont());
            else
                dc.SetFont(data->GetPinboardCtrl()->GetFont());
            
            dc.SetClippingRegion(captionRect);
            dc.SetTextForeground(textColour);
            dc.SetBackgroundMode(wxTRANSPARENT);

            int margin = 2;
                
            if (GetStyle() & wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION)
            {
                wxArrayString lines = FormatText(dc, m_caption, captionRect.GetWidth() - 2*margin);
                DrawMultilineText(dc, captionRect, lines);
            }
            else
            {
                wxCoord tx, ty;
                
                dc.GetTextExtent(m_caption, & tx, & ty);
                
                int x = (wxMax(margin, (captionRect.width - tx)/2)) + captionRect.x;
                int y = (captionRect.height - ty)/2 + captionRect.y;
                
                dc.DrawText(m_caption, x, y);
            }
            dc.DestroyClippingRegion();
        }
    }
}

// Draw the resizing corner
void wxPinboardShape::DrawResizeCorner(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    wxPinboardCtrl* window = data->GetPinboardCtrl();
    if (window)
        window->DrawResizeCorner(this, dc, data, flags, pt);
#if 0
    wxRect rect = GetRect(data, pt);

    int cornerSize = 6;

    wxPoint pos = GetPosition();
    if (pt)
    {
        pos = *pt;
    }

    wxPoint pts[3];

    pts[0] = wxPoint(rect.GetRight(), rect.GetBottom() - cornerSize);
    pts[1] = wxPoint(rect.GetRight() - cornerSize, rect.GetBottom());
    pts[2] = wxPoint(rect.GetRight(), rect.GetBottom());

    wxPen pen(*wxBLACK_PEN);
    wxBrush brush(*wxBLACK_BRUSH);

    dc.SetPen(pen);
    dc.SetBrush(brush);

    dc.DrawPolygon(3, pts);
    
    pen = *wxWHITE_PEN;
    brush = *wxTRANSPARENT_BRUSH;

    dc.SetPen(pen);
    dc.SetBrush(brush);

    dc.DrawPolygon(3, pts);
#endif
}

// Move the object.
void wxPinboardShape::Move(const wxPoint& pos)
{
    m_position = pos;    
}

#if 0
// Erase the object.
void wxPinboardShape::Erase(wxDC& dc, wxPinboardData* data)
{
    wxRect rect = GetPhysicalRect(data);

    wxPinboardCtrl* window = data->GetPinboardCtrl();

    dc.SetClippingRegion(rect);
    window->DrawBackground(dc, true);
    dc.DestroyClippingRegion();
}
#endif

void wxPinboardShape::Refresh(wxPinboardData* data, bool eraseBackground)
{
#if joUSE_BUFFERED_PAINT
    eraseBackground = false;
#endif

    wxPinboardCtrl* window = data->GetPinboardCtrl();
    if (window)
    {
        wxRect rect = GetPhysicalRect(data);

        // Compensate for scaling errors
        rect.x -= 2;
        rect.y -= 2;
        rect.width += 4;
        rect.height += 4;
        window->Refresh(eraseBackground, & rect);
    }
}

wxRect wxPinboardShape::GetPhysicalRect(wxPinboardData* data) const
{
    wxPinboardCtrl* window = data->GetPinboardCtrl();
    if (window)
    {
        wxRect rect = window->GetScaledRect(GetRect(data));

        // Take scrolling and origin into account
        wxPoint pt = rect.GetPosition() - window->GetCurrentPixelScrollPosition() + window->GetOrigin();
        rect.SetPosition(pt);
        return rect;
    }
    else
        return wxRect(0,0,0,0);
}

// Show or hide the caption
void wxPinboardShape::ShowCaption(bool show, wxPinboardData* data)
{
    if (show)
    {
        SetStyle(GetStyle() | wxPINBOARD_SHAPE_STYLE_CAPTION);
        CalculateCaptionHeight(data);
    }
    else
    {
        SetStyle(GetStyle() & ~(wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW));
        SetCaptionHeight(0);
    }
}

// Returns a code indicating a point on the shape.
int wxPinboardShape::HitTest(const wxPoint& pos, wxPinboardData* data)
{
    wxRect rect = GetRect(data);
    if (rect.Contains(pos))
    {
        // Now see if it's in a rectangle at the bottom right
        int cornerSize = 5;
        wxRect rectSizing = wxRect(rect.x + rect.width - cornerSize, rect.y + rect.height - cornerSize, cornerSize, cornerSize);

        if (rectSizing.Contains(pos))
            return wxPINBOARD_HITTEST_RESIZE_CORNER;
        else
        {
            if (GetStyle() & (wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW))
            {
                wxRect captionRect = GetCaptionRect(data);
                if (captionRect.Contains(pos))
                    return wxPINBOARD_HITTEST_SHAPE_TITLE;
            }

            return wxPINBOARD_HITTEST_SHAPE_BODY;
        }
    }
    return wxPINBOARD_HITTEST_NONE;
}

/// Gets the bounding box in canvas coordinates.
wxRect wxPinboardShape::GetRect(wxPinboardData* WXUNUSED(data), wxPoint* shapePosition) const
{
    wxPoint pt = GetPosition();
    if (shapePosition)
        pt = *shapePosition;

    return wxRect(pt, GetSize());
}

/// Gets the bounding box for the caption
wxRect wxPinboardShape::GetCaptionRect(wxPinboardData* data, wxPoint* shapePos) const
{
    wxPoint pt = GetPosition();
    if (shapePos)
        pt = *shapePos;

    wxRect rect;
    if (GetStyle() & wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW)
    {
        wxPoint captionPos = wxPoint(pt.x, pt.y + GetSize().y - m_captionHeight);
        rect = wxRect(captionPos, wxSize(GetSize().x, m_captionHeight));
    }
    else
    {
        rect = wxRect(pt, wxSize(GetSize().x, m_captionHeight));
    }
    return rect;
}

/// Gets the bounding box for the content
wxRect wxPinboardShape::GetContentRect(wxPinboardData* data, wxPoint* shapePosition) const
{
    wxPoint pt = GetPosition();
    if (shapePosition)
        pt = *shapePosition;

    if (GetStyle() & wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW)
    {
        return wxRect(pt, wxSize(GetSize().x, GetSize().y - m_captionHeight));
    }
    else if (GetStyle() & wxPINBOARD_SHAPE_STYLE_CAPTION)
    {
        return wxRect(wxPoint(pt.x, pt.y + m_captionHeight), wxSize(GetSize().x, GetSize().y - m_captionHeight));
    }
    else
        return GetRect(data, shapePosition);
}

/// Sets the shape's size by content size
void wxPinboardShape::SetSizeFromContent(const wxSize& contentSize)
{
    m_size.x = contentSize.x + 2*GetBorderWidth();
    m_size.y = contentSize.y + 2*GetBorderWidth() + m_captionHeight;
    // JACS - caption height includes both borders
    if (m_captionHeight > 0)
        m_size.y -= GetBorderWidth();
#if 0
    if (m_captionHeight > 0)
        m_size.y += GetBorderWidth();
#endif
}

// Calculate the caption height
bool wxPinboardShape::CalculateCaptionHeight(wxPinboardData* data)
{
    if ((GetStyle() & (wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW)))
    {
        if (data->GetPinboardCtrl())
        {
            wxClientDC dc(data->GetPinboardCtrl());
            if (data->GetVisualProperties().GetCaptionFont().Ok())
                dc.SetFont(data->GetVisualProperties().GetCaptionFont());
            else
                dc.SetFont(data->GetPinboardCtrl()->GetFont());
            wxCoord x, y;
            dc.GetTextExtent(wxT("X"), & x, & y);
            
            int border = 2*GetBorderWidth();

#ifdef __WXMAC__
            // Seems tight on Mac
            border += 2;
#endif
            
            if (GetStyle() & wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION)
            {
                wxArrayString lines = FormatText(dc, m_caption, GetCaptionRect(data).GetWidth() - 2*border);
                m_captionHeight = (y * wxMax(1, lines.GetCount())) + (border*2);
            }
            else
            {
                m_captionHeight = y + (border*2);
            }
        }
        
        return true;
    }
    else
        m_captionHeight = 0;

    return true;
}

/// Gets the caption text colour
wxColour wxPinboardShape::GetCaptionTextColour(wxPinboardData* data)
{
    if (IsSelected())
        return wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);
    else
        return wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
}

/// Gets the caption background colour
wxColour wxPinboardShape::GetCaptionBackgroundColour(wxPinboardData* data)
{
    if (IsSelected())
        return wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
    else
        return wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE);
}

/// Gets the focus rectangle outline colour (if not using native MSW method)
wxColour wxPinboardShape::GetFocusRectangleOutlineColour(wxPinboardData* data)
{
    if (data && data->GetVisualProperties().GetFocusOutlineColour().IsOk())
        return data->GetVisualProperties().GetFocusOutlineColour();
    else
        return wxPINBOARD_FOCUS_OUTLINE_COLOUR;
}

/// Gets the focus rectangle outline pen style
int wxPinboardShape::GetFocusRectangleOutlineStyle(wxPinboardData* data)
{
    if (data)
        return data->GetVisualProperties().GetFocusOutlineStyle();
    else
        return wxPENSTYLE_SOLID;
}

// Write data
bool wxPinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxWriteAttributeValue(wxVariant((long) GetPosition().x, wxT("shape-x")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetPosition().y, wxT("shape-y")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetSize().x, wxT("shape-width")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetSize().y, wxT("shape-height")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_saveable, wxT("shape-saveable")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(m_shown, wxT("shape-shown")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetStyle(), wxT("shape-style")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetCaptionHeight(), wxT("shape-caption-height")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(GetCaption(), wxT("shape-caption")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetAlignment(), wxT("shape-alignment")), stream, dataStream);
    wxWriteAttributeValue(wxVariant((long) GetBorderWidth(), wxT("shape-border-width")), stream, dataStream);

    wxWriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetBackgroundColour()), wxT("shape-background-colour")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(DataUtilities::ColourToHexString(GetTextColour()), wxT("shape-text-colour")), stream, dataStream);
    if (GetFont().Ok())
        wxWriteAttributeValue(wxVariant(DataUtilities::FontToString(GetFont()), wxT("shape-font")), stream, dataStream);
    
    return true;
}

// Read data
bool wxPinboardShape::Read(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxVariant attr;
    attr.MakeNull();
    while (wxReadAttributeValue(attr, stream, dataStream, fileIsUnicode))
    {
        RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);
        attr.MakeNull();
    }

    PostRead();

    return true;
}

// Read data at attribute at a time
bool wxPinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& WXUNUSED(stream), wxDataInputStreamEx& WXUNUSED(dataStream), bool WXUNUSED(fileIsUnicode))
{
    wxString name(attr.GetName());
    if (name == wxT("shape-x"))
        SetPosition(wxPoint(attr.GetLong(), GetPosition().y));
    else if (name == wxT("shape-y"))
        SetPosition(wxPoint(GetPosition().x, attr.GetLong()));
    else if (name == wxT("shape-width"))
        SetSize(wxSize(attr.GetLong(), GetSize().y));
    else if (name == wxT("shape-height"))
        SetSize(wxSize(GetSize().x, attr.GetLong()));
    else if (name == wxT("shape-style"))
        SetStyle((int) attr.GetLong());
    else if (name == wxT("shape-caption-height"))
        SetCaptionHeight((int) attr.GetLong());
    else if (name == wxT("shape-caption"))
        SetCaption(attr.GetString());
    else if (name == wxT("shape-background-colour"))
        SetBackgroundColour(DataUtilities::HexStringToColour(attr.GetString()));
    else if (name == wxT("shape-text-colour"))
        SetTextColour(DataUtilities::HexStringToColour(attr.GetString()));
    else if (name == wxT("shape-font"))
        SetFont(DataUtilities::StringToFont(attr.GetString()));
    else if (name == wxT("shape-alignment"))
        SetAlignment((wxPinboardShapeAlignment) attr.GetLong());
    else if (name == wxT("shape-saveable"))
        SetSaveable(attr.GetBool());
    else if (name == wxT("shape-shown"))
        Show(attr.GetBool());
    else if (name == wxT("shape-border-width"))
        SetBorderWidth((int) attr.GetLong());
    else
        return false;

    return true;
}

// Start editing caption
bool wxPinboardShape::StartEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    wxPinboardCaptionTextCtrl* textCtrl = ctrl->GetCaptionCtrl();

    if (!textCtrl)
    {
        textCtrl = new wxPinboardCaptionTextCtrl(ctrl, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE|wxTE_PROCESS_ENTER|wxWANTS_CHARS|wxTE_CENTRE);
        if (data->GetVisualProperties().GetCaptionFont().Ok())
            textCtrl->SetFont(data->GetVisualProperties().GetCaptionFont());
        else if (ctrl->GetFont().Ok())
            textCtrl->SetFont(ctrl->GetFont());
        textCtrl->Show(false);
        ctrl->SetCaptionCtrl(textCtrl);
    }

    //textCtrl->SetForegroundColour(GetCaptionTextColour(data));
    //textCtrl->SetBackgroundColour(GetCaptionBackgroundColour(data));

    textCtrl->Clear();

    if ((GetStyle() & (wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW)) == 0)
        ShowCaption(true, data);

    wxRect rect = GetCaptionRect(data);
    int margin = 2;
    rect.x += margin;
    rect.y += margin;
    rect.width -= 2*margin;
    rect.height -= 2*margin;
    
    wxPoint viewStart = ctrl->GetCurrentPixelScrollPosition();
    rect.x -= viewStart.x;
    rect.y -= viewStart.y;
    
    textCtrl->SetSize(rect);
    textCtrl->SetValue(GetCaption());
    textCtrl->DiscardEdits();

    textCtrl->SetShape(this);
    textCtrl->SetData(data);

    textCtrl->Show(true);
    textCtrl->SetFocus();

    return true;
}

// Finish editing caption
bool wxPinboardShape::FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    wxPinboardCaptionTextCtrl* textCtrl = ctrl->GetCaptionCtrl();
    textCtrl->SetShape(NULL);

    if (!cancelEdit)
    {
        wxPinboardShape* oldShape = this->Clone();

        wxString cmdName(_("Edit Caption"));
        wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, data, NULL, true /* ignore first time */);

        SetCaption(textCtrl->GetValue(), ctrl);
        ctrl->RefreshCtrl();

        // oldShape is passed in where new shape would normally be, but it's OK because
        // we're ignoring the first Do().
        cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_CHANGE_PROPERTIES, oldShape, this));
        
        data->GetCommandProcessor()->Submit(cmd);
    }

    textCtrl->Show(false);
    textCtrl->SetData(NULL);

    if (wxWindow::FindFocus() == textCtrl)
        ctrl->wxWindow::SetFocus();

    return true;
}

/// Called after caption has been been changed
void wxPinboardShape::OnCaptionChanged(wxPinboardCtrl* ctrl)
{
    CalculateCaptionHeight(ctrl->GetData());
}

/// Called after properties have been been changed
void wxPinboardShape::OnPropertiesChanged(wxPinboardCtrl* ctrl)
{
    CalculateCaptionHeight(ctrl->GetData());
}

// Returns text to be copied to the clipboard
wxString wxPinboardShape::GetClipboardText()
{
    return GetCaption();
}

// Format a string to a list of strings that fit in the given box.
wxArrayString wxPinboardShape::FormatText(wxDC& dc, const wxString& text, double width)
{
    // First, parse the string into a list of words
    wxArrayString word_list;
    
    // Make new lines into NULL strings at this point
    int i = 0; int j = 0; int len = text.Length();
    wxChar word[1024]; word[0] = 0;
    bool end_word = FALSE; bool new_line = FALSE;
    while (i < len)
    {
        switch ((long) text[i])
        {
#if 0
        case wxT('%'):
            {
                i ++;
                if (i == len)
                { word[j] = wxT('%'); j ++; }
                else
                {
                    if (text[i] == wxT('n'))
                    { new_line = TRUE; end_word = TRUE; i++; }
                    else
                    { word[j] = wxT('%'); j ++; word[j] = text[i]; j ++; i ++; }
                }
                break;
            }
#endif
        case 10:
            {
                new_line = TRUE; end_word = TRUE; i++;
                break;
            }
        case 13:
            {
                new_line = TRUE; end_word = TRUE; i++;
            }
        case wxT(' '):
            {
                end_word = TRUE;
                i ++;
                break;
            }
        default:
            {
                word[j] = text[i];
                j ++; i ++;
                break;
            }
        }
        if (i == len) end_word = TRUE;
        if (end_word)
        {
            word[j] = 0;
            j = 0;
            word_list.Add(word);
            end_word = FALSE;
        }
        if (new_line)
        {
            word_list.Add(wxT("\n"));
            new_line = FALSE;
        }
    }

    // Now, make a list of strings which can fit in the box
    wxArrayString string_list;
    
    wxString buffer;
    wxCoord x, y;
    
    size_t k;
    for (k = 0; k < word_list.GetCount(); k++)
    {
        wxString oldBuffer(buffer);
        
        const wxString& s = word_list[k];
        if (s == wxT("\n"))
        {
            // FORCE NEW LINE
            // if (buffer.Length() > 0)
            string_list.Add(buffer);
            
            buffer.Empty();
        }
        else
        {
            if (buffer.Length() != 0)
                buffer += wxT(" ");
            
            buffer += s;
            dc.GetTextExtent(buffer, &x, &y);
            
            if (x > width)
            {
                wxCoord wordX, wordY;
                dc.GetTextExtent(s, & wordX, & wordY);

                // If the word is greater than the available width,
                // split the word.
                if (wordX > width)
                {
                    wxString bufferBefore(buffer);
                    int bufferLengthBefore = buffer.Length();

                    while (buffer.Length() > 0)
                    {
                        buffer = buffer.Left(buffer.Length()-1);
                        dc.GetTextExtent(buffer, & x, & y);

                        if (x <= width)
                        {
                            break;
                        }
                    }

                    // Now we use the partial word.
                    int diff = bufferLengthBefore - buffer.Length();
                    if (buffer.IsEmpty())
                    {
                        // Can't split, so add even though it won't fit
                        string_list.Add(bufferBefore);
                    }
                    else
                    {
                        wxString lastPart = s.Mid(s.Length() - diff);
                        word_list[k] = lastPart;
                        k --;
                        
                        string_list.Add(buffer);
                        buffer.Empty();
                    }
                }
                else
                {
                    string_list.Add(oldBuffer);
                
                    buffer.Empty();
                    buffer += s;
                }
            }
        }
    }
    
    if (buffer.Length() != 0)
        string_list.Add(buffer);
    
    return string_list;
}

// Draw an array of lines of text within the given rectangle
void wxPinboardShape::DrawMultilineText(wxDC& dc, const wxRect& captionRect, const wxArrayString& lines)
{
    int charHeight = dc.GetCharHeight();
    int y = captionRect.y + (captionRect.GetHeight() - (int(lines.GetCount()) * charHeight))/2;

    size_t i;
    for (i = 0; i < lines.GetCount(); i++)
    {
        wxString line(lines[i]);

        wxCoord w, h;
        dc.GetTextExtent(line, & w, & h);

        int x = captionRect.GetX() + wxMax(2, (captionRect.GetWidth() - w)/2);

        dc.DrawText(line, x, y);

        y += charHeight;
    }
}

void wxPinboardShape::SetCaption(const wxString& caption, wxPinboardCtrl* ctrl)
{
    m_caption = caption;

    if (ctrl && (GetStyle() & wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION))
    {
        CalculateCaptionHeight(ctrl->GetData());
    }
}

// Perform initial layout tasks when first displayed
void wxPinboardShape::InitialLayout(wxPinboardCtrl* ctrl)
{
    if (ctrl)
        CalculateCaptionHeight(ctrl->GetData());
}

/// Get physical (unscrolled) window position
wxPoint wxPinboardShape::GetPhysicalPosition(wxPinboardCtrl* ctrl) const
{
    wxPoint viewStart = ctrl->GetCurrentPixelScrollPosition();

    wxPoint pt = GetPosition() - viewStart;
    return pt;
}

/// Deletes the stored context menu (one pointer shared between all shapes - the menu is always created on demand)
void wxPinboardShape::DeleteContextMenu()
{
    if (sm_contextMenu)
        delete sm_contextMenu;
    sm_contextMenu= NULL;
}

// Shows context menu and returns true, or returns false if doesn't show a context menu
bool wxPinboardShape::ShowContextMenu(wxContextMenuEvent& WXUNUSED(event), const wxPoint& pos, wxPinboardCtrl* ctrl)
{
    if (sm_contextMenu)
        delete sm_contextMenu;
    
    sm_contextMenu = CreateContextMenu(ctrl);

    if (sm_contextMenu)
    {
        ctrl->SetMenuPosition(pos);
        ctrl->PopupMenu(sm_contextMenu);
        ctrl->SetMenuPosition(wxPoint(-1,-1));

        return true;
    }
    else
        return false;
}

/*!
 * A simple label shape, display a string
 */

IMPLEMENT_DYNAMIC_CLASS(wxSimpleLabelPinboardShape, wxPinboardShape)

wxSimpleLabelPinboardShape::wxSimpleLabelPinboardShape(const wxString& word)
{
    m_text = word;
}

void wxSimpleLabelPinboardShape::Copy(const wxSimpleLabelPinboardShape& shape)
{
    wxPinboardShape::Copy(shape);

    m_text = shape.m_text;
}

// Calculate the cached size
void wxSimpleLabelPinboardShape::CalculateSize(wxDC& dc)
{
    int x, y;
    dc.GetTextExtent(m_text, & x, & y);

    int border = 3;
    m_size = wxSize(x + 2*border, y + 2*border);
}


// Draw the object.
void wxSimpleLabelPinboardShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    wxPoint pos = GetPosition();
    if (pt)
        pos = *pt;

    pos.y += GetCaptionHeight();

    DrawBackground(dc, data, flags, pt);
    DrawCaption(dc, data, flags, pt);

    int x, y;
    dc.SetFont(data->GetVisualProperties().GetShapeFont());
    dc.GetTextExtent(m_text, & x, & y);

    int textX = (int) (pos.x + (m_size.x - x) / 2);
    int textY = (int) (pos.y + (m_size.y - y) / 2);

    dc.SetFont(data->GetVisualProperties().GetShapeFont());
    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(data->GetVisualProperties().GetShapeColour());
    dc.DrawText(m_text, textX, textY);
}

// Write data
bool wxSimpleLabelPinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxPinboardShape::Write(stream, dataStream);

    wxWriteAttributeValue(wxVariant(GetText(), wxT("shape-text")), stream, dataStream);
    
    return true;
}

// Read data at attribute at a time
bool wxSimpleLabelPinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());
    if (name == wxT("shape-text"))
        SetText(attr.GetString());
    else
        return wxPinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);

    return true;
}

/*!
 * A class for editing a shape's caption
 */

IMPLEMENT_CLASS(wxPinboardCaptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(wxPinboardCaptionTextCtrl, wxTextCtrl)
    EVT_KILL_FOCUS(wxPinboardCaptionTextCtrl::OnKillFocus)
    EVT_CHAR(wxPinboardCaptionTextCtrl::OnChar)
END_EVENT_TABLE()

wxPinboardCaptionTextCtrl::wxPinboardCaptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
                                                     const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style)
{
    m_data = NULL;
    m_shape = NULL;
}

void wxPinboardCaptionTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    if (GetShape() && m_data && m_data->GetPinboardCtrl())
        m_data->GetPinboardCtrl()->FinishEditingCaption(GetShape(), false);
}

void wxPinboardCaptionTextCtrl::OnChar(wxKeyEvent& event)
{
    if (!m_data)
    {
        event.Skip();
        return;
    }

    if (event.GetKeyCode() == WXK_RETURN)
    {
        m_data->GetPinboardCtrl()->FinishEditingCaption(GetShape(), false);
    }
    else if (event.GetKeyCode() == WXK_CANCEL)
    {
        m_data->GetPinboardCtrl()->FinishEditingCaption(GetShape(), true);
    }
    else
        event.Skip();
}
