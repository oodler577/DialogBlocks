/////////////////////////////////////////////////////////////////////////////
// Name:        tags.h
// Purpose:     Manages tags and UI elements related to them.
// Author:      Julian Smart
// Modified by:
// Created:     2011-05-14
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_TAGS_H_
#define _ANTHEMION_TAGS_H_

#include "wx/dynarray.h"

/*!
 * A tag type: name, colour etc.
 */

class wxTagType: public wxObject
{
    DECLARE_CLASS(wxTagType)
public:

    /// Ctors
    wxTagType() { Init(); }
    wxTagType(const wxTagType& tag) { Copy(tag); }
    wxTagType(const wxString& name, const wxColour& colour, const wxString& descr = wxEmptyString)
    {
        m_name = name; m_colour = colour; m_description = descr;
    }
    
    void Init() {}

    void operator=(const wxTagType& tag) { Copy(tag); }
    void Copy(const wxTagType& tag) { m_name = tag.m_name; m_description = tag.m_description; m_colour = tag.m_colour; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& description) { m_description = description; }

    const wxColour& GetColour() const { return m_colour; }
    void SetColour(const wxColour& colour) { m_colour = colour; }

protected:
    wxString    m_name;
    wxString    m_description;
    wxColour    m_colour;
};

WX_DECLARE_OBJARRAY(wxTagType, wxTagTypeArray);

WX_DECLARE_OBJARRAY(wxColour, wxTagColourArray);

/*!
 * The tag manager
 */

class wxTagManager: public wxEvtHandler
{
    DECLARE_CLASS(wxTagManager)
 public:
    /// Ctors
     wxTagManager(const wxTagManager& manager) { Copy(manager); }
    wxTagManager() { Init(); }
    ~wxTagManager() { Clear(); }

    void Init();

    void Copy(const wxTagManager& manager);
    void operator=(const wxTagManager& manager) { Copy(manager); }

/// Overrides

//// Event handlers
    
//// Accessors

    const wxTagTypeArray& GetTagTypes() const { return m_tagTypes; }
    wxTagTypeArray& GetTagTypes() { return m_tagTypes; }

/// Operations

    // Delete all tags
    void Clear();

    // Add a tag type
    void AddTagType(const wxTagType& tagType) { m_tagTypes.Add(tagType); }
    
    // Remove a tag type
    void RemoveTagType(const wxString& name);
    
    // Find a tag type
    int FindTagType(const wxString& name) const;

    // Sort
    void Sort();

    // Find the colours for the array of tags
    bool FindColours(const wxArrayString tags, wxTagColourArray& colours);

    // Load tag definitions
    virtual bool Load(wxInputStream& stream);

    // Save tag definitions
    virtual bool Save(wxOutputStream& stream);

//// Implementation

protected:
    wxTagTypeArray m_tagTypes;
};

/**
    @class wxTagStrip

    Displays tags in a strip, with an optional button to display a menu of options.
  */

class wxTagStrip: public wxPanel
{
    DECLARE_CLASS(wxTagStrip)
    DECLARE_EVENT_TABLE()
public:
    /// Constructor.
    wxTagStrip(wxWindow *parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    bool Create(wxWindow *parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER);

    void Init();
    void Clear();
    virtual wxSize GetBestSize();

    void SetTags(const wxArrayString tags, const wxTagColourArray& colours);
    void SetTags(const wxArrayString tags);

    void Invalidate() { m_needsLayout = true; Refresh(); }

    virtual wxSize CalculateTagSize(int tagIdx, wxDC& dc, int& textHeight);
    virtual bool LayoutTags(wxDC& dc);
    virtual bool DrawTag(int tagIdx, wxDC& dc);
    virtual bool DrawTags(wxDC& dc);

    // returns the index of the tag, or tagCount+1 if tag button hit,
    // or -1 if nothing at this point
    virtual int HitTest(const wxPoint& pt);

    const wxArrayString& GetTags() const { return m_tags; }
    const wxTagColourArray& GetColours() const { return m_colours; }
    const wxArrayInt& GetTagPositions() const { return m_tagPositions; }

    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnLeftClick(wxMouseEvent& event);

    // Margins around border
    int GetMargin() const { return m_margin; }
    void SetMargin(int margin) { m_margin = margin; }

    // Gap between text and rectangle
    int GetPaddingX() const { return m_paddingX; }
    int GetPaddingY() const { return m_paddingY; }
    void SetPadding(int paddingX, int paddingY) { m_paddingX = paddingX; m_paddingY = paddingY; }

    // Gap between items
    int GetSpacing() const { return m_spacing; }
    void SetSpacing(int spacing) { m_spacing = spacing; }

    // Show tag button
    bool GetShowTagButton() const { return m_showTagButton; }
    void ShowTagButton(bool show) { m_showTagButton = show; }

    const wxBitmap& GetTagButtonBitmap() const { return m_tagButtonBitmap; }
    void SetTagButtonBitmap(const wxBitmap& bitmap) { m_tagButtonBitmap = bitmap; }

protected:
    wxArrayString       m_tags;
    wxTagColourArray    m_colours;
    wxArrayInt          m_tagPositions;
    // Margins around border
    int                 m_margin;
    // Gap between text and rectangle
    int                 m_paddingX;
    int                 m_paddingY;
    // Gap between items
    int                 m_spacing;

    bool                m_needsLayout;
    bool                m_showTagButton;
    wxSize              m_currentBestSize;
    wxBitmap            m_tagButtonBitmap;
};

#endif
    // _ANTHEMION_TAGS_H_

