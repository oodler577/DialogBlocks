/////////////////////////////////////////////////////////////////////////////
// Name:        tags.cpp
// Purpose:     Manages tags and UI elements related to them.
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "uiutils/tags.h"
#include "uiutils/bitmaps/tagmenubutton.xpm"
#include "variantutils/variantutils.h"

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wxTagTypeArray);
WX_DEFINE_OBJARRAY(wxTagColourArray);

IMPLEMENT_CLASS(wxTagType, wxObject)

IMPLEMENT_CLASS(wxTagManager, wxEvtHandler)

void wxTagManager::Init()
{
}

// Delete all tags
void wxTagManager::Clear()
{
    m_tagTypes.Clear();
}

// Remove a tag type
void wxTagManager::RemoveTagType(const wxString& name)
{
    int idx = FindTagType(name);
    if (idx != -1)
        m_tagTypes.RemoveAt(idx);
}

// Find a tag type
int wxTagManager::FindTagType(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_tagTypes.GetCount(); i++)
    {
        if (m_tagTypes[i].GetName() == name)
            return i;
    }
    return -1;
}

void wxTagManager::Copy(const wxTagManager& manager)
{
    m_tagTypes = manager.m_tagTypes;
}

int CompareTagTypes(wxTagType** item1, wxTagType** item2)
{
    wxString str1((*item1)->GetName());
    wxString str2((*item2)->GetName());
    return wxStricmp(str1.c_str(), str2.c_str());
}

void wxTagManager::Sort()
{
    m_tagTypes.Sort(CompareTagTypes);
}

// Find the colours for the array of tags
bool wxTagManager::FindColours(const wxArrayString tags, wxTagColourArray& colours)
{
    colours.Clear();
    size_t i;
    for (i = 0; i < tags.GetCount(); i++)
    {
        wxColour colour;
        int idx = FindTagType(tags[i]);
        if (idx != -1)
            colour = m_tagTypes[idx].GetColour();
        if (!colour.IsOk())
            colour = *wxWHITE;
        colours.Add(colour);
    }
    return true;
}

// Load tag definitions
bool wxTagManager::Load(wxInputStream& stream)
{
    m_tagTypes.Clear();
    if (!stream.Eof())
    {
        wxDataInputStream dataStream(stream);
        wxDataStreamHelper helper(stream, dataStream);
        wxVariant var;
        int count = 0;
        while (helper.Read(var))
        {
            wxString name(var.GetName());
            if (name == wxT("tag-types-count"))
                count = (int) var.GetLong();

            var.MakeNull();
        }
        int i;
        for (i = 0; i < count; i++)
        {
            wxTagType tagType;
            while (helper.Read(var))
            {
                wxString name(var.GetName());
                if (name == wxT("tag-type-name"))
                    tagType.SetName(var.GetString());
                else if (name == wxT("tag-type-description"))
                    tagType.SetDescription(var.GetString());
                else if (name == wxT("tag-type-colour"))
                {
                    wxColour colour(var.GetString());
                    tagType.SetColour(colour);
                }
                
                var.MakeNull();
            }
            m_tagTypes.Add(tagType);
        }
    }
    return true;
}

// Save tag definitions
bool wxTagManager::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((long) m_tagTypes.GetCount(), wxT("tag-types-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_tagTypes.GetCount(); i++)
    {
        const wxTagType& tagType = m_tagTypes[i];
        helper.Write(tagType.GetName(), wxT("tag-type-name"));
        helper.Write(tagType.GetDescription(), wxT("tag-type-description"));
        helper.Write(tagType.GetColour().GetAsString(wxC2S_HTML_SYNTAX), wxT("tag-type-colour"));
        helper.WriteEnd();
    }
    return true;
}


IMPLEMENT_CLASS(wxTagStrip, wxPanel)

BEGIN_EVENT_TABLE(wxTagStrip, wxPanel)
    EVT_ERASE_BACKGROUND(wxTagStrip::OnEraseBackground)
    EVT_PAINT(wxTagStrip::OnPaint)
    EVT_LEFT_DOWN(wxTagStrip::OnLeftClick)
END_EVENT_TABLE()

/// Constructor.
wxTagStrip::wxTagStrip(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

bool wxTagStrip::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    return wxPanel::Create(parent, id, pos, size, style|wxFULL_REPAINT_ON_RESIZE);
}

void wxTagStrip::Init()
{
    m_margin = 1;
    m_paddingX = 4;
    m_paddingY = 2;
    m_spacing = 2;
    m_needsLayout = true;
    m_showTagButton = true;
    m_tagButtonBitmap = wxBitmap(tagmenubutton_xpm);
}

void wxTagStrip::Clear()
{
    m_tags.Clear();
    m_colours.Clear();
    m_tagPositions.Clear();
    m_needsLayout = true;
}

wxSize wxTagStrip::GetBestSize()
{
    if (m_needsLayout)
    {
        wxClientDC dc(this);
        LayoutTags(dc);
    }

    return m_currentBestSize;
}

void wxTagStrip::SetTags(const wxArrayString tags, const wxTagColourArray& colours)
{
    m_tags = tags;
    m_colours = colours;
    m_needsLayout = true;
}

void wxTagStrip::SetTags(const wxArrayString tags)
{
    m_needsLayout = true;
    m_colours.Clear();
}

wxSize wxTagStrip::CalculateTagSize(int tagIdx, wxDC& dc, int& textHeight)
{
    if (tagIdx >= (int) m_tags.GetCount())
        return wxSize();

    wxString tag(m_tags[tagIdx]);

    dc.SetFont(GetFont());

    wxSize sz;
    
    wxCoord w, h, cw, ch;
    dc.GetTextExtent(tag, & w, & h);
    dc.GetTextExtent(wxT("X"), & cw, & ch); // Make sure the height is the same for all

    sz.x = w + 2*m_paddingX;
    sz.y = ch + 2*m_paddingY;

    textHeight = ch;

    return sz;
}

// returns the index of the tag, or tagCount+1 if tag button hit,
// or -1 if nothing at this point
int wxTagStrip::HitTest(const wxPoint& pt)
{
    if (m_tagPositions.GetCount() < m_tags.GetCount())
        return -1;

    size_t i;
    for (i = 0; i < m_tagPositions.GetCount(); i++)
    {
        int x = m_tagPositions[i];
        int nextX = x;
        if (i == (m_tagPositions.GetCount() - 1))
            nextX = GetClientSize().x - m_margin;
        else
            nextX = m_tagPositions[i+1];

        if (pt.x >= x && pt.x <= nextX)
            return i;
    }

    return -1;
}

bool wxTagStrip::LayoutTags(wxDC& dc)
{
    m_tagPositions.Clear();

    int x = m_margin;
    int y;

    int maxHeight = 0;

    size_t i;
    for (i = 0; i < m_tags.GetCount(); i++)
    {
        m_tagPositions.Add(x);
        int textHeight;
        wxSize sz = CalculateTagSize(i, dc, textHeight);
        x += sz.x;
        if (i < (m_tags.GetCount()-1))
            x += m_spacing;

        if (sz.y > maxHeight)
            maxHeight = sz.y;
    }

    if (m_showTagButton && m_tagButtonBitmap.IsOk())
    {
        x += m_spacing;
        m_tagPositions.Add(x);
        x += m_tagButtonBitmap.GetWidth();
        int maxBitmapHeight = m_tagButtonBitmap.GetWidth() + 2*m_paddingY + 2;
        if (maxBitmapHeight > maxHeight)
            maxHeight = maxBitmapHeight;
    }

    x += m_margin;
    y = maxHeight + 2*m_margin;

    m_currentBestSize = wxSize(x, y);

    m_needsLayout = false;

    return true;
}

bool wxTagStrip::DrawTag(int tagIdx, wxDC& dc)
{
    wxString tag = m_tags[tagIdx];
    wxColour colour;
    if (m_colours.GetCount() > 0 && (int) m_colours.GetCount() > tagIdx)
        colour = m_colours[tagIdx];
    else
        colour = *wxWHITE;

    int textHeight;
    wxSize sz = CalculateTagSize(tagIdx, dc, textHeight);
    wxPoint pt = wxPoint(m_tagPositions[tagIdx], (GetClientSize().y - sz.y)/2);

    wxColour darkGrey(wxColour(128, 128, 128));
    int inc = 80;
    wxColour lighterColour(wxMin(255, colour.Red() + inc), wxMin(255, colour.Green() + inc), wxMin(255, colour.Blue() + inc));

    dc.SetPen(wxPen(darkGrey));
    dc.SetBrush(wxBrush(colour));
    dc.DrawRoundedRectangle(pt.x, pt.y, sz.x, sz.y, 3);
    int textX = pt.x + m_paddingX;
    int textY = pt.y + (sz.y - textHeight)/2;
    dc.SetBackgroundMode(wxTRANSPARENT);
    
    dc.SetTextForeground(lighterColour);
    dc.DrawText(tag, textX, textY+1);

    dc.SetTextForeground(*wxBLACK);
    dc.DrawText(tag, textX, textY);

    return true;
}

bool wxTagStrip::DrawTags(wxDC& dc)
{
    if (m_needsLayout)
        LayoutTags(dc);
    size_t i;
    for (i = 0; i < m_tags.GetCount(); i++)
    {
        DrawTag(i, dc);
    }

    if (m_showTagButton && m_tagButtonBitmap.IsOk())
    {
        wxPoint pt;
        pt.x = m_tagPositions[m_tagPositions.GetCount()-1]; // button is last tag position
        pt.y = (GetClientSize().y - m_tagButtonBitmap.GetHeight())/2;
        dc.DrawBitmap(m_tagButtonBitmap, pt.x, pt.y, true);
    }

    return true;
}

void wxTagStrip::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);

    if (m_needsLayout)
        LayoutTags(dc);
    wxBrush brush(GetBackgroundColour());
    wxPen pen(GetBackgroundColour());
    wxRect rect = wxRect(wxPoint(0,0), GetClientSize());
    dc.SetPen(pen);
    dc.SetBrush(brush);
    dc.DrawRectangle(rect);
    
    DrawTags(dc);
}

void wxTagStrip::OnEraseBackground(wxEraseEvent& WXUNUSED(event))
{
}

void wxTagStrip::OnLeftClick(wxMouseEvent& event)
{
    int idx = HitTest(event.GetPosition());
    if (idx != -1)
    {
        // Borrow the listbox event
        wxCommandEvent cmdEvent(wxEVT_COMMAND_LISTBOX_SELECTED, GetId());
        cmdEvent.SetInt(idx);
        cmdEvent.SetEventObject(this);
        GetEventHandler()->ProcessEvent(cmdEvent);
    }
}

