/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/lineardial.h
// Purpose:     Implements wxLinearDial, a control like an interactive gauge
// Author:      Julian Smart
// Modified by: 
// Created:     2021-02-02
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _LINEARDIAL_H_
#define _LINEARDIAL_H_

#include "wx/timer.h"
#include "wx/dynarray.h"

class wxTextToolTip;

class wxLinearDialMarker
{
public:
    wxLinearDialMarker() { Init(); }
    wxLinearDialMarker(const wxLinearDialMarker& marker) { Copy(marker); }
    void Init();
    void Copy(const wxLinearDialMarker& marker);
    void operator=(const wxLinearDialMarker& marker) { Copy(marker); }

    int         m_logicalPosition;
    int         m_physicalPosition;
    wxColour    m_colour;
    int         m_width; // in pixels
    wxString    m_id;
    wxString    m_tip;
};

WX_DECLARE_OBJARRAY(wxLinearDialMarker, wxLinearDialMarkerArray);

class wxLinearDialSegment
{
public:
    wxLinearDialSegment() { Init(); }
    wxLinearDialSegment(int logicalSize, const wxString& id = wxEmptyString, const wxString& tip = wxEmptyString, const wxColour& col = wxColour());
    wxLinearDialSegment(const wxLinearDialSegment& segment) { Copy(segment); }
    void Init();
    void Copy(const wxLinearDialSegment& segment);
    void operator=(const wxLinearDialSegment& segment) { Copy(segment); }

    void AddMarker(const wxLinearDialMarker& marker) { m_markers.Add(marker); }

    wxLinearDialMarkerArray& GetMarkers() { return m_markers; }

    int                     m_logicalSize;
    int                     m_physicalSize;
    int                     m_y;
    wxString                m_id;
    wxString                m_tip;
    wxColour                m_colour;
    wxLinearDialMarkerArray m_markers;
};

WX_DECLARE_OBJARRAY(wxLinearDialSegment, wxLinearDialSegmentArray);

/**
    wxLinearDial class declaration
 */

class wxLinearDial: public wxControl
{    
    DECLARE_DYNAMIC_CLASS( wxLinearDial )
    DECLARE_EVENT_TABLE()

public:

    enum { NeedleStyle_Line, NeedStyle_LeftArrow, NeedStyle_RightArrow, NeedStyle_BothArrows };

    /// Constructors
    wxLinearDial();
    wxLinearDial(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(30, 120), long style = 0);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(30, 120), long style = 0);

    /// Destructor
    ~wxLinearDial();

// Operations

    /// Reset the control
    void Clear();

    /// Add a segment
    void AddSegment(const wxLinearDialSegment& segment) { m_segments.Add(segment); }

    /// Find a segment
    int FindSegment(const wxString& id) const;

// Accessors

    /// Set the needle position, given a segment identifier and the logical position within the segment
    bool SetNeedlePosition(int segment, int logicalPosition, bool refresh = true);

    /// Whether the segment positions have been computed
    bool IsValid() const { return m_isValid; }
    void SetValid(bool v) { m_isValid = v; }
    void Invalidate() { m_isValid = false; }

    /// The default segment colour
    const wxColour& GetDefaultSegmentColour() const { return m_defaultSegmentColour; }
    void SetDefaultSegmentColour(const wxColour& col) { m_defaultSegmentColour = col; }

    /// Segment colour for the current selection.
    /// Leave undefined to use the regular colour.
    const wxColour& GetCurrentSegmentColour() const { return m_currentSegmentColour; }
    void SetCurrentSegmentColour(const wxColour& col) { m_currentSegmentColour = col; }

    int GetDividerSize() const { return m_dividerSize; }
    void SetDividerSize(int w) { m_dividerSize = w; }
    
    int GetBorderSize() const { return m_borderSize; }
    void SetBorderSize(int w) { m_borderSize = w; }

    /// The logical position within the given segment
    int GetSegmentNeedlePosition() const { return m_segmentNeedlePosition; }
    void SetSegmentNeedlePosition(int logicalPos) { m_segmentNeedlePosition = logicalPos; }

    /// The segment associated with needle position
    int GetCurrentSegment() const { return m_currentSegment; }
    void SetCurrentSegment(int segment) { m_currentSegment = segment; }

    /// Physical overall needle position
    int GetPhysicalNeedlePosition() const { return m_physicalNeedlePosition; }
    void SetPhysicalNeedlePosition(int pos) { m_physicalNeedlePosition = pos; }

    /// Whether the needle is shown
    bool IsNeedleShown() const { return m_needleShown; }
    void ShowNeedle(bool b) { m_needleShown = b; }

    /// Needle style: see enum above
    int GetNeedleStyle() const { return m_needleStyle; }
    void SetNeedleStyle(int style) { m_needleStyle = style; }

    /// Needle arrow size
    int GetNeedleArrowSize() const { return m_needleArrowSize; }
    void SetNeedleArrowSize(int sz) { m_needleArrowSize = sz; }

    /// Needle line size
    int GetNeedleLineSize() const { return m_needleLineSize; }
    void SetNeedleLineSize(int sz) { m_needleLineSize = sz; }

    /// Needle colour
    const wxColour& GetNeedleColour() const { return m_needleColour; }
    void SetNeedleColour(const wxColour& col) { m_needleColour = col; }

    /// The array of segments
    wxLinearDialSegmentArray& GetSegments() { return m_segments; }

    /// The timer resolution: how many milliseconds between ticks
    int GetTimerResolution() const { return m_timerResolution; }
    void SetTimerResolution(int res) { m_timerResolution = res; }

    /// Whether to show segment tooltips on drag
    bool GetShowDragTooltips() const { return m_showDragTooltips; }
    void SetShowDragTooltips(bool b) { m_showDragTooltips = b; }

    /// The drag tooltip width
    int GetTooltipWidth() const { return m_tooltipWidth; }
    void SetTooltipWidth(int w) { m_tooltipWidth = w; }

    /// The drag tooltip background colour
    const wxColour& GetTooltipBackgroundColour() const { return m_tooltipBackgroundColour; }
    void SetTooltipBackgroundColour(const wxColour& col) { m_tooltipBackgroundColour = col; }

    /// The drag tooltip foreground colour
    const wxColour& GetTooltipForegroundColour() const { return m_tooltipForegroundColour; }
    void SetTooltipForegroundColour(const wxColour& col) { m_tooltipForegroundColour = col; }

    /// The drag tooltip font
    const wxFont& GetTooltipFont() const { return m_tooltipFont; }
    void SetTooltipFont(const wxFont& font) { m_tooltipFont = font; }

    /// Reverse the wheel direction, e.g. to override a system behaviour
    bool GetReverseWheelDirection() const { return m_reverseWheelDirection; }
    void SetReverseWheelDirection(bool b) { m_reverseWheelDirection = b; }

// Implementation

    /// Initialises member variables
    void Init();

    virtual wxSize DoGetBestSize() const;
    virtual bool AcceptsFocus() const { return true; }

    void OnPaint(wxPaintEvent& event);
    void OnErase(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnMouse(wxMouseEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnKeyEvent(wxKeyEvent& event);
    void OnCaptureLost(wxMouseCaptureLostEvent& event);

    void CreateBuffer();
    virtual void Compute();
    virtual void ComputeNeedlePosition();

    /// Returns a segment at this point or -1 if none found, and also returns the logical position
    /// within the segment.
    int HitTest(const wxPoint& pos, int& logicalPosition) const;

    /// Shows the tooltip at the given position
    void ShowTooltip(const wxString& text, const wxPoint& pos, long msDuration, bool initAppearance, int width);

    virtual void DrawBackground(wxDC& dc);
    virtual void DrawSegments(wxDC& dc);
    virtual void DrawNeedle(wxDC& dc);

    /// Is the mouse captured?
    bool IsMouseCaptured() const { return m_isMouseCaptured; }
    void DialCaptureMouse();
    void DialReleaseMouse();
    int ComputeMaxTooltipWidth();

// Member variables

    /// The timer resolution: how many milliseconds between ticks
    int             m_timerResolution;

    /// Timer
    wxTimer         m_timer;

    /// Buffer bitmap
    wxBitmap        m_buffer;

    /// Current drag state
    int             m_dragState;

    /// Last mouse position
    wxPoint         m_lastPosition;
    wxPoint         m_dragStartPosition;
    wxLongLong      m_lastDragTime;
    
    wxColour        m_defaultSegmentColour;

    int             m_dividerSize;
    int             m_borderSize;

    /// Logical position within the specified segment
    int             m_segmentNeedlePosition;
    int             m_currentSegment;
    
    /// Physical overall needle position
    int             m_physicalNeedlePosition;

    wxLinearDialSegmentArray m_segments;

    /// Whether the segment positions have been computed
    bool            m_isValid;

    /// Whether we are drawing segments, or reverting to drawing no segments
    /// (insufficient space)
    bool            m_drawingSegments;

    /// Whether the needle is shown
    bool            m_needleShown;

    /// Needle style
    int             m_needleStyle;

    /// Needle arrow size
    int             m_needleArrowSize;

    /// Needle line size
    int             m_needleLineSize;

    /// Needle colour
    wxColour        m_needleColour;

    /// Segment colour for the current selection.
    /// Leave undefined to use the regular colour.
    wxColour        m_currentSegmentColour;
    
    /// Is the mouse captured?
    bool            m_isMouseCaptured;

    /// Reverse the wheel direction, e.g. to override a system behaviour
    bool            m_reverseWheelDirection;

    bool            m_showDragTooltips;
    int             m_tooltipWidth;
    wxColour        m_tooltipBackgroundColour;
    wxColour        m_tooltipForegroundColour;
    wxFont          m_tooltipFont;

    int             m_hoverTipDelayBeforeShowing;
    wxLongLong      m_hoverTipLastMoveTime;
    wxPoint         m_hoverTipLastMovePosition;
    bool            m_hoverTipShowing;
    bool            m_hoverTipWasShown;

    wxTextToolTip*  m_toolTipWindow;
};

// Dragging state
#define wxLINEARDIAL_DRAG_NONE                    0
#define wxLINEARDIAL_DRAG_START                   1
#define wxLINEARDIAL_DRAG_DRAGGING                2

#endif
    // _LINEARDIAL_H_
