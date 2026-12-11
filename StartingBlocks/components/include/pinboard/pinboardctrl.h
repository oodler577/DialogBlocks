/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardctrl.h
// Purpose:     Implements a pinboard control.
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardctrl.h,v 1.3 2007/09/15 15:21:49 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PINBOARDCTRL_H_
#define _PINBOARDCTRL_H_

#include "wx/longlong.h"
#include "wx/docview.h"
#include "wx/splitter.h"
#include "wx/image.h"
#include "wx/generic/dragimgg.h"
#include "wx/html/htmlwin.h"

#if wxUSE_POPUPWIN
#include "wx/popupwin.h"
#endif

#include "pinboard/pinboarddata.h"

// Dragging modes
#define wxPINBOARD_DRAG_NONE                    0
#define wxPINBOARD_DRAG_START                   1
#define wxPINBOARD_DRAG_DRAGGING                2
#define wxPINBOARD_DRAG_RUBBERBAND_START        3
#define wxPINBOARD_DRAG_RUBBERBAND_DRAGGING     4
#define wxPINBOARD_DRAG_SIZING_DRAGGING         5
#define wxPINBOARD_DRAG_SCROLL_START            6
#define wxPINBOARD_DRAG_SCROLL_DRAGGING         7

// Auto-scroll directions
#define wxPINBOARD_AUTOSCROLL_NONE              0
#define wxPINBOARD_AUTOSCROLL_LEFT              1
#define wxPINBOARD_AUTOSCROLL_RIGHT             2
#define wxPINBOARD_AUTOSCROLL_UP                3
#define wxPINBOARD_AUTOSCROLL_DOWN              4

// Default scroll increment
#define wxPINBOARD_SCROLL_INCREMENT             5

#define wxPINBOARD_HITTEST_NONE                 0
#define wxPINBOARD_HITTEST_SHAPE_BODY           1
#define wxPINBOARD_HITTEST_SHAPE_TITLE          2
#define wxPINBOARD_HITTEST_RESIZE_CORNER        3

#ifdef __WXMAC__
#define wxPINBOARD_USE_BUFFERED_PAINT 0
#else
#define wxPINBOARD_USE_BUFFERED_PAINT 1
#endif

#define wxPINBOARD_USE_PINBOARD_DRAG_IMAGE 0

class wxPinboardCtrlDragImage;
class wxPinboardTextCtrl;
class wxPinboardShape;
class wxPinboardCaptionTextCtrl;
class wxPinboardToolTip;

#define wxID_PINBOARD_IMAGE_SLIDESHOW   15970
#define wxID_PINBOARD_SHOW_CAPTION      15971
#define wxID_PINBOARD_SELECT            15972

// Constants for determining whether to scale images
enum {
    wxPINBOARD_SCALE_IMAGES_NEVER,
    wxPINBOARD_SCALE_IMAGES_ALWAYS,
    wxPINBOARD_SCALE_IMAGES_CONFIRM
};

/*!
 * The canvas window.
 */

class wxPinboardCtrl: public wxScrolledWindow
{
// friend class stDragImage;
 public:

    wxPinboardCtrl() { Init(); }
    wxPinboardCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxPinboardCtrl();
    
    bool Create(wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    void Init();

    // Accept focus
    virtual bool AcceptsFocus() const { return true; }

    virtual void DoPrepareDC(wxDC& dc);

//// Event handlers
    
    void OnMouseEvent(wxMouseEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnChar(wxKeyEvent& event);
    void OnMouseCaptureChanged(wxMouseCaptureChangedEvent& event);
    void OnContextMenu(wxContextMenuEvent& event);
    void OnPaint(wxPaintEvent& event);
    void OnTipTimer(wxTimerEvent& event);
    void OnSetFocus(wxFocusEvent& event);
    void OnKillFocus(wxFocusEvent& event);
    void OnIdle(wxIdleEvent& event);

    /// Properties
    void OnShapeProperties(wxCommandEvent& event);
    void OnUpdateShapeProperties(wxUpdateUIEvent& event);

    /// Slideshow controls
    void OnImageSlideshow(wxCommandEvent& event);
    void OnUpdateImageSlideshow(wxUpdateUIEvent& event);

//// Accessors
    int GetDragMode() const { return m_dragMode; }
    void SetDragMode(int mode) { m_dragMode = mode; }

    bool IsEditingCaption() const { return m_editingCaption; }
    void SetEditingCaption(bool b) { m_editingCaption = b; }

    // Get last pos
    const wxPoint& GetLastPosition() const { return m_lastPos; }

    wxPinboardShape* GetDraggedShape() const { return m_draggedShape; }
    void SetDraggedShape(wxPinboardShape* shape) { m_draggedShape = shape; }

    bool IsDragging() const { return m_dragMode != wxPINBOARD_DRAG_NONE; }

    wxPinboardShape* GetEditedShape() const { return m_editedShape; }
    void SetEditedShape(wxPinboardShape* shape) { m_editedShape = shape; }

    wxPinboardShape* FindShape(const wxPoint& pos);

    wxWindow* GetEditInPlaceCtrl() { return m_editInPlaceCtrl; }
    void SetEditInPlaceCtrl(wxWindow* window) { m_editInPlaceCtrl = window; }

    wxPinboardCaptionTextCtrl* GetCaptionCtrl() const { return m_captionEditCtrl; }
    void SetCaptionCtrl(wxPinboardCaptionTextCtrl* ctrl) { m_captionEditCtrl = ctrl; }

    bool GetDragToScroll() const { return m_dragToScroll; }
    void SetDragToScroll(bool b) { m_dragToScroll = b; }

    /// Whether a shape will be brought to the front when dragged or clicked
    bool GetAutoBringToFront() const { return m_autoBringToFront; }
    void SetAutoBringToFront(bool b) { m_autoBringToFront = b; }

    // Returns the current scroll position
    wxPoint GetCurrentPixelScrollPosition() const;

    /// Get a list of shapes that we should process, depending on available selections, clicked shape, and current focus
    bool GetActiveShapes(wxList& shapes) const;

    /// Get the first shape in the list
    wxPinboardShape* GetFirstShape(const wxList& shapes) const;

    /// Get the edited or dragged shape
    wxPinboardShape* GetEditedOrDraggedShape() const;

    // Set/get caption state
    bool GetCaptionState() const { return m_captionOn; }
    void SetCaptionState(bool state) { m_captionOn = state; }

    // Set/get normal cursor
    void SetNormalCursor(const wxCursor& cursor) { m_normalCursor = cursor; }
    const wxCursor& GetNormalCursor() const { return m_normalCursor; }

//// Operations

    // The action to take when left up is received, or the drag must be finished
    // for a different reason such as a time-out
    virtual void StopDragging(const wxPoint& pos, wxMouseEvent& event);

    // Abort drag operation because we lost the capture
    virtual void CancelDragging();

    // Wrappers for capture/end capture mouse, with checking
    void CheckCaptureMouse();
    void CheckReleaseMouse();

    // Override to do something different with the dragged shapes than move them
    virtual void DoEndDragShapes(wxList& shapes, const wxPoint& pos);

    // Drawing functions
    virtual void DrawBackground(wxDC& dc, wxRegion* updateRegion = NULL, bool transformed = false);
    virtual void DrawShapes(wxDC& dc, wxRegion* updateRegion = NULL);
    virtual void DrawAfter(wxDC& WXUNUSED(dc), wxRegion* WXUNUSED(updateRegion) = NULL, bool WXUNUSED(transformed) = false) { }

    // Draw the resizing corner
    virtual void DrawResizeCorner(wxPinboardShape* shape, wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt);

    // Start editing in place
    virtual bool StartEditing(wxPinboardShape* shape);

    // Finish editing in place
    virtual bool FinishEditing(wxPinboardShape* shape, bool cancelEdit = false);

    // Save edits during edit-in-place, if we're editing.
    virtual bool SaveDuringEditing();

    // Start editing caption
    virtual bool StartEditingCaption(wxPinboardShape* shape);

    // Finish editing caption
    virtual bool FinishEditingCaption(wxPinboardShape* shape, bool cancelEdit = false);

    // Finish any editing in place
    virtual bool FinishAllEditing();

    // Are we editing in place?
    virtual bool IsEditing() const { return (m_editInPlaceCtrl != NULL && m_editInPlaceCtrl->IsShown()); }

    // Get the current view in virtual coordinates
    virtual void GetVirtualRect(wxRect& rect);

    // Reset the background colour
    virtual void ResetColours();

    // Find the largest area demanded by the content
    virtual wxRect FindContentRect();
    
    // Reset the scrollbars according to the window
    // contents
    virtual void CalculateScrollbars(int pixelsPerUnit = wxPINBOARD_SCROLL_INCREMENT);

    // Deselect currently-selected shapes
    virtual void DeselectAll(wxPinboardShape* exceptThis = NULL);

    // Select all
    virtual void SelectAll();

    // Bring a shape to the front
    virtual bool BringToFront(wxPinboardShape* shape, bool refresh = true);

    // Send a shape to the back
    virtual bool SendToBack(wxPinboardShape* shape, bool refresh = true);

    // Do initial layout for each shape
    virtual bool DoInitialLayout();

    /// Deactivate any timers etc.
    virtual void DeactivateObjects();

    // Returns the total bounding box of all shapes which may be dragged.
    virtual wxRect GetBoundingBox(wxList& shapes) const;

    // Set the new focus
    virtual void SetShapeFocus(wxPinboardShape* shape);

    /// Get the focused shape
    virtual wxPinboardShape* GetShapeFocus() const { return m_data ? m_data->GetShapeFocus() : NULL; }

    // Ensure this shape is visible, by scrolling if necessary
    virtual void EnsureVisible(wxPinboardShape* shape);

    // Navigate via keyboard
    virtual void KeyboardNavigate(int direction);

    // Go to the start or end of the view
    virtual void GoHomeOrEnd(bool goHome);

    // Called when we get a double-click
    virtual void OnDoubleClick(wxPinboardShape* shape, const wxPoint& pos);

    // Called when a command has been executed via Do or Undo
    virtual void OnDoOrUndo(bool WXUNUSED(isDo), wxPinboardCommandState* WXUNUSED(state)) { }

    // Get a suitable position for a new note
    virtual wxPoint GetNewNotePosition();

    // Autoscroll
    void StartStopAutoScrollIfNecessary(const wxPoint& mousePos);
    bool NeedsAutoScroll(int& direction, const wxPoint& mousePos);
    void DoAutoscrollStep(int direction);

    // Drag scroll helper
    void DoDragScroll(const wxPoint& pos);
    void ScrollToPos(const wxPoint& pos);

    // Install file drop target
    void InstallFileDropTarget();

    // Respond to file dropping
    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                     const wxArrayString& filenames);

    // Toggle the caption
    void ToggleCaption();

    // Return true if the caption is toggled on
    bool UpdateToggleCaption();

    // Change the font
    bool ChangeFont();

    // Change the background colour
    bool ChangeBackgroundColour();

#if wxPINBOARD_USE_BUFFERED_PAINT
    /// Recreate buffer bitmap if necessary
    bool RecreateBuffer(const wxSize& size = wxDefaultSize);
#endif

    // Refreshes foreground, and background depending on buffer mode
    void RefreshCtrl();

    // Show the tip frame
    void ShowTip(wxPinboardShape* shape);
    virtual void ShowTip(const wxString& tip, const wxRect& rect);

    // Hide the tip frame
    virtual void HideTip();

    // Make tip HTML
    virtual wxString MakeTipHTML(const wxString& text);

    wxPinboardData* GetData() const { return m_data; }
    void SetData(wxPinboardData* data) { m_data = data; }

    wxMenu* GetBackgroundContextMenu() const { return m_backgroundContextMenu; }
    void SetBackgroundContextMenu(wxMenu* menu);

    wxMenu* GetShapeContextMenu() const { return m_shapeContextMenu; }
    void SetShapeContextMenu(wxMenu* menu);

    // The shape clicked on to invoke the context menu
    wxPinboardShape* GetClickedShape() const { return m_clickedShape; } 
    void SetClickedShape(wxPinboardShape* shape) { m_clickedShape = shape; } 

    // The position at which the context menu was invoked
    wxPoint GetMenuPosition() const { return m_menuPosition; }
    void SetMenuPosition(const wxPoint& pos) { m_menuPosition = pos; }

    wxPoint         GetDragStartPosition() const { return m_dragStartPos; }
    wxRect          GetDragRect() const { return m_dragRect; }
    wxPoint         GetLastPos() const { return m_lastPos; }
    wxList&         GetDraggedShapes() { return m_draggedShapes; }
    wxPinboardCtrlDragImage* GetDragImage() const { return m_dragImage; }

    wxPinboardVisualProperties& GetDefaultVisualProperties() { return m_defaultVisualProperties; }
    const wxPinboardVisualProperties& GetDefaultVisualProperties() const { return m_defaultVisualProperties; }
    void SetDefaultVisualProperties(const wxPinboardVisualProperties& v) { m_defaultVisualProperties = v; }

    void SetScrollable(bool scrollable) { m_scrollable = scrollable; }
    bool GetScrollable() const { return m_scrollable; }

    // Returns the window used to display the tooltip
    wxPinboardToolTip* GetToolTipWindow() { return m_pinboardToolTipWindow; }
    void SetToolTipWindow(wxPinboardToolTip* win) { m_pinboardToolTipWindow = win; }

    /// Set/get tooltip delay in milliseconds
    int GetToolTipDelay() const { return m_toolTipDelay; }
    void SetToolTipDelay(int toolTipDelay) { m_toolTipDelay = toolTipDelay; }

    /// Set/get tooltip enabled status
    bool GetToolTipsEnabled() const { return m_toolTipsEnabled; }
    void SetToolTipsEnabled(bool enabled) { m_toolTipsEnabled = enabled; }

    /// Is tooltip showing?
    bool IsToolTipShowing() const;

    /// Is the control read-only?
    bool IsReadOnly() const { return m_readonly; }

    /// Set the control to b read-only
    void SetReadOnly(bool b) { m_readonly = b; }

    /// Get the scale factor.
    double GetScaleFactor() const { return m_scaleFactor; }

    /// Set the scale factor.
    void SetScaleFactor(double scale) { m_scaleFactor = scale; }

    /// Get an unscaled point
    wxPoint GetUnscaledPoint(const wxPoint& pt) const;

    /// Get a scaled point
    wxPoint GetScaledPoint(const wxPoint& pt) const;

    /// Get an unscaled size
    wxSize GetUnscaledSize(const wxSize& sz) const;

    /// Get a scaled size
    wxSize GetScaledSize(const wxSize& sz) const;

    /// Get an unscaled rect
    wxRect GetUnscaledRect(const wxRect& rect) const;

    /// Get a scaled rect
    wxRect GetScaledRect(const wxRect& rect) const;

    /// Get the origin, in unscaled pixels
    const wxPoint& GetOrigin() const { return m_origin; }

    /// Set the origin, in unscaled pixels
    void SetOrigin(const wxPoint& origin) { m_origin = origin; }

    /// Begin collapsing undo/redo commands. Note that this may not work properly
    /// if combining commands that delete or insert content, changing ranges for
    /// subsequent actions.
    virtual bool BeginBatchUndo(const wxString& cmdName);

    /// End collapsing undo/redo commands
    virtual bool EndBatchUndo();

    /// Collapsing commands?
    virtual bool BatchingUndo() const { return m_batchedCommandDepth > 0; }

    /// Submit immediately, or delay according to whether collapsing is on
    virtual bool SubmitAction(wxPinboardCommandState* action);

    /// Get collapsed command
    virtual wxPinboardCommand* GetBatchedCommand() const { return m_batchedCommand; }

    /// Create a command state object
    virtual wxPinboardCommandState* CreateCommandState() const;

    /// Set the singular and plural names to use for objects/shapes/notes.
    /// TODO: move this to data, or somewhere, to allow for different names for different
    /// usages of wxPinboardCtrl.
    static void SetObjectName(const wxString& nameSingular, const wxString& namePlural) { sm_objectNameSingular = nameSingular; sm_objectNamePlural = namePlural; }

    static wxString GetObjectNameSingular() { return sm_objectNameSingular; }
    static wxString GetObjectNamePlural() { return sm_objectNamePlural; }

    /// Combine an object name with a command string, e.g. "Move" -> "Move Note".
    /// In case we don't have a translation for the individual words, use
    /// the fallback.
    static wxString GetCommandName(const wxString& cmd, bool plural = false, const wxString& fallback = wxEmptyString);

DECLARE_EVENT_TABLE()

protected:
    int                         m_dragMode;
    wxPoint                     m_dragStartPos;
    wxPoint                     m_dragScrollStartPos;
    wxRect                      m_dragRect;         // The initial position/size of the area being dragged
    wxPoint                     m_lastPos;          // Last mouse event position
    bool                        m_mouseCaptured;
    wxList                      m_draggedShapes;
    wxPinboardCtrlDragImage*    m_dragImage;
    wxPinboardShape*            m_draggedShape;
    wxPinboardShape*            m_editedShape;
    wxWindow*                   m_editInPlaceCtrl;
    wxPinboardCaptionTextCtrl*  m_captionEditCtrl;
    wxLongLong                  m_lastFlashed;     // Last time focus-flashing was done
    wxLongLong                  m_lastAutoscrolled; // Last time we auto-scrolled
    int                         m_autoScrollState;
    wxPinboardData*             m_data;
    wxPinboardVisualProperties  m_defaultVisualProperties;
    wxMenu*                     m_backgroundContextMenu;
    wxMenu*                     m_shapeContextMenu;
    wxPinboardShape*            m_clickedShape; // The shape clicked on to invoke the context menu
    wxPinboardShape*            m_originalFocusShape; // The focus at the time the shape was clicked on
    wxPoint                     m_menuPosition; // The position at which the context menu was invoked
    bool                        m_editingCaption;
    bool                        m_dragToScroll;
    bool                        m_scrollable;
    bool                        m_captionOn;
    wxPinboardToolTip*          m_pinboardToolTipWindow;
    int                         m_toolTipDelay;
    bool                        m_toolTipsEnabled;
    wxTimer                     m_timer;
    wxPinboardShape*            m_toolTipShape;
    wxPoint                     m_lastNotePosition;
    wxCursor                    m_normalCursor;
    bool                        m_autoBringToFront;
    double                      m_scaleFactor;
    wxPoint                     m_origin;
    bool                        m_readonly;

#if wxCHECK_VERSION(2,9,0)
    wxOverlay                   m_overlay;
#endif

#if wxPINBOARD_USE_BUFFERED_PAINT
    /// Buffer bitmap
    wxBitmap                    m_bufferBitmap;
#endif

    /// Collapsed command stack
    int                         m_batchedCommandDepth;

    /// Name for collapsed command
    wxString                    m_batchedCommandsName;

    /// Current collapsed command accumulating actions
    wxPinboardCommand*          m_batchedCommand;

    static wxString             sm_objectNameSingular;
    static wxString             sm_objectNamePlural;
};

/*!
 * Floating 'tooltip' window
 */

#if wxUSE_POPUPWIN
class wxPinboardToolTip: public wxPopupWindow
#else
class wxPinboardToolTip: public wxFrame
#endif
{
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxPinboardToolTip)
public:
    wxPinboardToolTip(wxPinboardCtrl* window);
    ~wxPinboardToolTip();

    void OnCloseWindow(wxCloseEvent& event);

    // Set the plain text or HTML
    void SetTip(const wxString& tip);

    // Use this to start showing the tip
    void StartShowing();

    // Move the tip to a suitable position relative to the object whose size
    // is defined by rect
    void MoveToGoodPosition(const wxRect& rect);

    // Set width
    void SetWidth(int width) { m_htmlWidth = width; }
    int GetWidth() const { return m_htmlWidth; }

    // Set margin between object and tip
    void SetMargin(int margin) { m_margin = margin; }
    int GetMargin() const { return m_margin; }

    // Set show duration in milliseconds
    void SetShowDuration(int duration) { m_showDuration = duration; }
    int GetShowDuration() const { return m_showDuration; }

    void OnTimeout(wxTimerEvent& event);

    wxHtmlWindow*   m_htmlWindow;
    wxPinboardCtrl* m_pinboardWindow;
    int             m_htmlWidth;
    int             m_margin;
    wxTimer         m_timer;
    int             m_showDuration;
};

/*
 * A specialized drag image class that draws the shapes when necessary
 */

class wxPinboardCtrlDragImage: public wxGenericDragImage
{
public:
    wxPinboardCtrlDragImage(wxPinboardCtrl* window);

    // Overridden functions
    bool DoDrawImage(wxDC& dc, const wxPoint& pt) const;
    wxRect GetImageRect(const wxPoint& pt) const;

protected:
    wxPinboardCtrl*       m_pinboardCtrl;
    wxBitmap        m_dragCache; // A bitmap to use to speed up draws
};

#endif
    // _PINBOARDCTRL_H_
