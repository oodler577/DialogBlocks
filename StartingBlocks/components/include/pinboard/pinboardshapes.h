/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardshapes.h
// Purpose:     Pinboard shape classes
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardshapes.h,v 1.2 2007/09/18 15:34:12 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PINBOARDSHAPES_H_
#define _PINBOARDSHAPES_H_

#include "wx/richtext/richtextctrl.h"

class wxPinboardData;
class wxPinboardShape;
class wxPinboardCtrl;
class wxDataInputStreamEx;
class wxPinboardCommandState;

// Display styles for shapes
#define wxPINBOARD_SHAPE_STYLE_DEFAULT          0x00
#define wxPINBOARD_SHAPE_STYLE_CAPTION          0x01
#define wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW    0x02
#define wxPINBOARD_SHAPE_STYLE_MULTILINE_CAPTION 0x04

// Flags to pass to drawing functions
#define wxPINBOARD_DRAW_NONE                    0x00
#define wxPINBOARD_DRAW_FOCUSED                 0x01
#define wxPINBOARD_DRAW_SELECTED                0x02
#define wxPINBOARD_DRAW_NO_RESIZE_CORNER        0x04

// Edge to align to

typedef enum
{
    wxPINBOARD_ALIGN_NONE,
    wxPINBOARD_ALIGN_TOP,
    wxPINBOARD_ALIGN_RIGHT,
    wxPINBOARD_ALIGN_BOTTOM,
    wxPINBOARD_ALIGN_LEFT
}  wxPinboardShapeAlignment;

/*!
 * A list of shapes.
 */

class wxPinboardShapes: public wxObject
{
DECLARE_CLASS(wxPinboardShapes)
 public:

    wxPinboardShapes();
    wxPinboardShapes(const wxPinboardShapes& shapes);
    ~wxPinboardShapes();

// Operations

    void Copy(const wxPinboardShapes& shapes);

    void operator=(const wxPinboardShapes& shapes) { Copy(shapes); }

    /// Add a shape.
    void AddShape(wxPinboardShape* shape, wxPinboardData* data);

    /// Remove a shape.
    void RemoveShape(wxPinboardShape* shape);

    /// Clears all shapes.
    void ClearShapes();

    /// Moves the shape up the list (towards the start).
    bool MoveShapeUp(wxPinboardShape* shape);

    /// Returns @true if we can moves the shape up the list.
    bool CanMoveShapeUp(wxPinboardShape* shape) const;

    /// Moves the shape down the list (towards the end).
    bool MoveShapeDown(wxPinboardShape* shape);

    /// Returns @true if we can moves the shape down the list.
    bool CanMoveShapeDown(wxPinboardShape* shape) const;

    /// Find all the shapes of the given alignment type
    bool GetShapesForAlignment(wxPinboardShapeAlignment& alignment, wxList& shapes);

    /// Get list of shapes sorted alphabetically by name
    void GetSortedShapes(const wxList& shapes, wxList& sortedShapes);

// Accessors

    // Returns the list of shapes
    wxList& GetShapes() { return m_shapes; }
    const wxList& GetShapes() const { return m_shapes; }

// Data members
private:

    wxList  m_shapes;
};


/*!
 * A canvas shape.
 */

class wxPinboardShape: public wxEvtHandler
{
DECLARE_CLASS(wxPinboardShape)
 public:

    wxPinboardShape();
    wxPinboardShape(const wxPinboardShape& shape) { Copy(shape); }
    ~wxPinboardShape();

// Operations

    void Init();

    void operator=(const wxPinboardShape& shape) { Assign(shape); }

    /// Clone the shape. Should be overridden by each class.
    virtual wxPinboardShape* Clone() = 0;

    /// Clone a minimum amount of information in the shape; can be used to avoid
    /// copying a lot of data if we're just e.g. moving or resizing the shape.
    /// By default, it's the same as Clone().
    virtual wxPinboardShape* MinimalClone() { return Clone(); }

    /// Copy the shape
    void Copy(const wxPinboardShape& shape);

    /// Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) = 0;

    /// Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL) = 0;

    /// Draw the background
    virtual void DrawBackground(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt = NULL);

    /// Draw the caption.
    virtual void DrawCaption(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    /// Draw the resizing corner
    virtual void DrawResizeCorner(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt = NULL);

    /// Erase the object.
    // ELIMINATED since we simply repaint the window now
    //virtual void Erase(wxDC& dc, wxPinboardData* data);

    /// Refresh the area of the shape
    virtual void Refresh(wxPinboardData* data, bool eraseBackground = false);

    /// Move the object.
    virtual void Move(const wxPoint& pos);

    /// Called when the object is resized.
    virtual void OnSize(const wxSize& WXUNUSED(sz), bool WXUNUSED(duringSize)) { }

    /// Called at the end of a resize.
    virtual void OnEndSize(const wxSize& WXUNUSED(sz)) { }

    /// Called when the object is moved.
    virtual void OnMove(const wxPoint& WXUNUSED(pt), bool WXUNUSED(duringMove)) { }

    /// Called at the end of an object move.
    virtual void OnEndMove(const wxPoint& WXUNUSED(pt)) { }

    /// Show the object.
    virtual void Show(bool show) { m_shown = show; }

    /// Show or hide the caption
    virtual void ShowCaption(bool show, wxPinboardData* data);

    /// Is caption shown?
    virtual bool IsCaptionShown() const { return (GetStyle() & (wxPINBOARD_SHAPE_STYLE_CAPTION|wxPINBOARD_SHAPE_STYLE_CAPTION_BELOW)) != 0; }

    /// Show/edit properties
    virtual bool EditProperties(wxPinboardCtrl* WXUNUSED(ctrl), wxWindow* WXUNUSED(parent)) { return false; }

    /// Can we edit properties?
    virtual bool CanEditProperties() { return false; }

    /// Can we move this shape?
    virtual bool CanMove() { return true; }

    /// Can we resize this shape?
    virtual bool CanResize() { return true; }

    /// Can we overlay other shapes when dragging?
    virtual bool CanOverlayWhenDragging() { return true; }

    /// Override to make the shape active or inactive, for example when
    /// the shape has a timer and is saved, where it should be dormant
    virtual void MakeActive(bool WXUNUSED(active), wxPinboardCtrl* WXUNUSED(ctrl)) { }

    /// Returns a code indicating a point on the shape.
    virtual int HitTest(const wxPoint& pos, wxPinboardData* data);

    /// Shows context menu and returns true, or returns false if doesn't show a context menu
    virtual bool ShowContextMenu(wxContextMenuEvent& event, const wxPoint& pos, wxPinboardCtrl* ctrl);

    /// Alternative to setting global menu in the clipboard control
    virtual wxMenu* CreateContextMenu(wxPinboardCtrl* WXUNUSED(ctrl)) { return NULL; }

    /// Deletes the stored context menu (one pointer shared between all shapes - the menu is always created on demand)
    static void DeleteContextMenu();

    /// Returns text to be copied to the clipboard
    virtual wxString GetClipboardText();

    /// Write data. This doesn't write the end marker, so you can add further attributes
    /// in derived classes.
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read data. Normally, override RecognizeAttribute rather than this function.
    virtual bool Read(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Read data attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Post-read action
    virtual void PostRead() {}

    /// Tool activated (double-click or return when focused)
    virtual bool OnActivateTool(wxPinboardCtrl* WXUNUSED(ctrl)) { return false; }

    /// Tool left-clicked
    virtual bool OnLeftClickTool(wxPinboardCtrl* WXUNUSED(ctrl)) { return false; }

    /// Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* WXUNUSED(ctrl), wxPinboardData* WXUNUSED(data)) { return false; }

    /// Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* WXUNUSED(ctrl), wxPinboardData* WXUNUSED(data), bool WXUNUSED(cancelEdit)) { return false; }

    // Save edits during edit-in-place, if we're editing.
    virtual bool SaveDuringEditing(wxPinboardCtrl* WXUNUSED(ctrl), wxPinboardData* WXUNUSED(data)) { return true; }

    /// Start editing caption
    virtual bool StartEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data);

    /// Finish editing caption
    virtual bool FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    /// Calculate the caption height
    virtual bool CalculateCaptionHeight(wxPinboardData* data);

    /// Format a string to a list of strings that fit in the given box.
    virtual wxArrayString FormatText(wxDC& dc, const wxString& text, double width);

    /// Draw an array of lines of text within the given rectangle
    virtual void DrawMultilineText(wxDC& dc, const wxRect& captionRect, const wxArrayString& lines);

    /// Perform initial layout tasks when first displayed
    virtual void InitialLayout(wxPinboardCtrl* ctrl);

    /// Called after properties have been been changed
    virtual void OnPropertiesChanged(wxPinboardCtrl* ctrl);

    /// Called after content has been been changed
    virtual void OnContentChanged(wxPinboardCtrl* WXUNUSED(ctrl)) {}

    /// Called after caption has been been changed
    virtual void OnCaptionChanged(wxPinboardCtrl* ctrl);

    /// Called in idle time
    virtual void OnIdle() {}

    /// Helpers for implementing undo-able move.
    virtual void SaveCurrentPositionInfo() {}
    virtual void CopySavedPositionInfoTo(wxPinboardCommandState* state) {}
    virtual void SwapPositionInfo(wxPinboardCommandState* state) {}

// Accessors

    /// Set the selected flag.
    virtual void SetSelected(bool sel) { m_selected = sel; }

    /// Get the current position.
    virtual const wxPoint& GetPosition() const { return m_position; }
    virtual void SetPosition(const wxPoint& pt ) { m_position = pt; }

    /// Get the current saved position (for dragging purposes)
    virtual const wxPoint& GetSavedPosition() const { return m_savedPosition; }
    void SetSavedPosition(const wxPoint& pt ) { m_savedPosition = pt; }

    /// Get the size.
    virtual wxSize GetSize() const { return m_size; }
    virtual void SetSize(const wxSize& size) { m_size = size; }

    /// Sets the overall size by setting the content size
    virtual void SetSizeFromContent(const wxSize& size);

    /// Gets the bounding box in canvas coordinates.
    virtual wxRect GetRect(wxPinboardData* data = NULL, wxPoint* shapePosition = NULL) const;

    /// Gets the bounding box for the caption. If shapePosition isn't NULL,
    /// use this for the shape position.
    virtual wxRect GetCaptionRect(wxPinboardData* data, wxPoint* shapePosition = NULL) const;

    /// Gets the bounding box for the content
    virtual wxRect GetContentRect(wxPinboardData* data, wxPoint* shapePosition = NULL) const;

    /// Gets the caption text colour
    virtual wxColour GetCaptionTextColour(wxPinboardData* data);

    /// Gets the caption background colour
    virtual wxColour GetCaptionBackgroundColour(wxPinboardData* data);

    /// Gets the focus rectangle outline colour (if not using native MSW method)
    virtual wxColour GetFocusRectangleOutlineColour(wxPinboardData* data);

    /// Gets the focus rectangle outline pen style
    virtual int GetFocusRectangleOutlineStyle(wxPinboardData* data);

    /// Get the physical rect on the screen taking into account scaling and
    /// scrolling.
    wxRect GetPhysicalRect(wxPinboardData* data) const;

    /// Is it shown?
    virtual bool IsShown() const { return m_shown; }

    /// Is it selected?
    virtual bool IsSelected() const { return m_selected; }

    /// Set/get display style
    void SetStyle(int style) { m_style = style; }
    int GetStyle() const { return m_style; }

    /// Can this be saved?
    void SetSaveable(bool saveable) { m_saveable = saveable; }
    bool GetSaveable() const { return m_saveable; }

    /// Set/get caption height
    void SetCaptionHeight(int height) { m_captionHeight = height; }
    int GetCaptionHeight() const { return m_captionHeight; }

    /// Set/get caption
    void SetCaption(const wxString& caption, wxPinboardCtrl* ctrl = NULL);
    const wxString& GetCaption() const { return m_caption; }

    /// Set font
    virtual void SetFont(const wxFont& font) { m_font = font; }
    virtual const wxFont& GetFont() const { return m_font; }

    /// Set/get background colour
    virtual const wxColour& GetBackgroundColour() const { return m_backgroundColour; }
    virtual void SetBackgroundColour(const wxColour& colour) { m_backgroundColour = colour; }

    /// Set/get text colour
    virtual const wxColour& GetTextColour() const { return m_textColour; }
    virtual void SetTextColour(const wxColour& colour) { m_textColour = colour; }

    /// Set/get tooltip
    virtual wxString GetToolTip() const { return m_toolTip; }
    virtual void SetToolTip(const wxString& tooltip) { m_toolTip = tooltip; }

    /// Set alignment
    virtual void SetAlignment(wxPinboardShapeAlignment alignment) { m_alignment = alignment; }
    wxPinboardShapeAlignment GetAlignment() const { return m_alignment; }

    /// Set/get data
    wxPinboardData* GetData() const { return m_data; }
    void SetData(wxPinboardData* data) { m_data = data; }

    /// Set/get border width
    int GetBorderWidth() const { return m_borderWidth; }
    void SetBorderWidth(int w) { m_borderWidth = w; }

    /// Get physical (unscrolled) window position
    wxPoint GetPhysicalPosition(wxPinboardCtrl* ctrl) const;

protected:
    wxPoint     m_position;
    wxPoint     m_savedPosition;
    wxSize      m_size;
    bool        m_shown;
    bool        m_selected;
    bool        m_saveable;
    int         m_style;
    int         m_captionHeight;
    int         m_borderWidth;
    wxString    m_caption;
    wxString    m_toolTip;
    wxColour    m_backgroundColour;
    wxColour    m_textColour;
    wxFont      m_font;
    wxPinboardShapeAlignment    m_alignment;
    wxPinboardData* m_data;
    static wxMenu*      sm_contextMenu;
};

/*!
 * A simple label shape, displaying a string
 */

class wxSimpleLabelPinboardShape: public wxPinboardShape
{
DECLARE_DYNAMIC_CLASS(wxSimpleLabelPinboardShape)
 public:

    wxSimpleLabelPinboardShape(const wxString& word = wxEmptyString);
    wxSimpleLabelPinboardShape(const wxSimpleLabelPinboardShape& shape) { Copy(shape); }
    ~wxSimpleLabelPinboardShape() {}

// Operations

    virtual wxPinboardShape* Clone() { return new wxSimpleLabelPinboardShape(*this); }

    /// Copy the shape
    void Copy(const wxSimpleLabelPinboardShape& shape);

    /// Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxSimpleLabelPinboardShape&) shape); }

    /// Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    /// Calculate the cached size
    virtual void CalculateSize(wxDC& dc) ;

    /// Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

// Accessors

    /// Returns text
    const wxString& GetText() const { return m_text; }

    /// Sets text
    void SetText(const wxString& text) { m_text = text; }

protected:
    wxString    m_text;
};

/*!
 * A class for editing a shape's caption
 */

class wxPinboardCaptionTextCtrl: public wxTextCtrl
{
DECLARE_CLASS(wxPinboardCaptionTextCtrl)
public:
    wxPinboardCaptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBORDER_NONE);

    void OnKillFocus(wxFocusEvent& event);
    void OnChar(wxKeyEvent& event);

    void SetData(wxPinboardData* data) { m_data = data; }

    void SetShape(wxPinboardShape* shape) { m_shape = shape; }
    wxPinboardShape* GetShape() const { return m_shape; }

protected:

DECLARE_EVENT_TABLE()

    wxPinboardData*     m_data;
    wxPinboardShape*    m_shape;
};

#endif
    // _PINBOARDSHAPES_H_
