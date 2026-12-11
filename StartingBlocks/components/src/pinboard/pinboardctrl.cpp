/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardctrl.cpp
// Purpose:     Implements a pinboard control.
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardctrl.cpp,v 1.9 2007/12/07 07:31:49 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/config.h"
#include "wx/fileconf.h"
#include "wx/dir.h"
#if !wxCHECK_VERSION(2,9,0)
#include "wx/effects.h"
#endif
#include "wx/tokenzr.h"
#include "wx/dcbuffer.h"
#include "wx/fontdlg.h"
//#include "wx/colordlg.h"
#include "wx/display.h"
#include "wx/dnd.h"

#include <math.h>

#include "core/wxcompat.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "uiutils/colourswatch.h"
#include "uiutils/colordlgex.h"
#include "datautils/datautils.h"
#include "richtextutils/richtextcontainer.h"

#include "pinboard/pinboarddata.h"
#include "pinboard/pinboardctrl.h"
#include "pinboard/pinboardimage.h"

/*
 * wxPinboardCtrl implementation
 */

BEGIN_EVENT_TABLE(wxPinboardCtrl, wxScrolledWindow)
    EVT_MOUSE_EVENTS(wxPinboardCtrl::OnMouseEvent)
    EVT_SIZE(wxPinboardCtrl::OnSize)
    EVT_PAINT(wxPinboardCtrl::OnPaint)
    EVT_ERASE_BACKGROUND(wxPinboardCtrl::OnEraseBackground)

    EVT_CHAR(wxPinboardCtrl::OnChar)
    EVT_IDLE(wxPinboardCtrl::OnIdle)
    EVT_MOUSE_CAPTURE_CHANGED(wxPinboardCtrl::OnMouseCaptureChanged)
    EVT_CONTEXT_MENU(wxPinboardCtrl::OnContextMenu)
    EVT_TIMER(wxID_ANY, wxPinboardCtrl::OnTipTimer)

    EVT_MENU(wxID_PROPERTIES, wxPinboardCtrl::OnShapeProperties)
    EVT_UPDATE_UI(wxID_PROPERTIES, wxPinboardCtrl::OnUpdateShapeProperties)
    
    EVT_MENU(wxID_PINBOARD_IMAGE_SLIDESHOW, wxPinboardCtrl::OnImageSlideshow)
    EVT_UPDATE_UI(wxID_PINBOARD_IMAGE_SLIDESHOW, wxPinboardCtrl::OnUpdateImageSlideshow)
    
END_EVENT_TABLE()

wxString             wxPinboardCtrl::sm_objectNameSingular;
wxString             wxPinboardCtrl::sm_objectNamePlural;

wxPinboardCtrl::wxPinboardCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

wxPinboardCtrl::~wxPinboardCtrl()
{
    wxPinboardShape::DeleteContextMenu();

    // m_shapeContextMenu is an alternative to per-class menu
    if (m_shapeContextMenu)
        delete m_shapeContextMenu;
    if (m_backgroundContextMenu)
        delete m_backgroundContextMenu;

    if (m_pinboardToolTipWindow)
    {
        m_pinboardToolTipWindow->Destroy();
        m_pinboardToolTipWindow = NULL;
    }

    delete m_batchedCommand;

    if (m_timer.IsRunning())
    {
        m_timer.Stop();
    }
}

bool wxPinboardCtrl::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxScrolledWindow::Create(parent, id, pos, size, style);

    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
    ResetColours();
    SetCursor(m_normalCursor);

#if wxPINBOARD_USE_BUFFERED_PAINT
    RecreateBuffer(size);
#endif

    return true;
}

// Combine an object name with a command string, e.g. "Move" -> "Move Note"
wxString wxPinboardCtrl::GetCommandName(const wxString& cmd, bool plural, const wxString& fallback)
{
    // We compose the translated string from command and object name,
    // but if we couldn't translate the parts, but we could translate
    // the fallback string, use the fallback string.
    wxString fullString, objectName, objectNameTranslated;
    wxString cmdTranslated = wxGetTranslation(cmd);
    fullString += cmdTranslated;
    if (!cmdTranslated.IsEmpty() && cmdTranslated.Last() != wxT(' '))
        fullString += wxT(" ");

    if (plural)
        objectName = sm_objectNamePlural;
    else
        objectName = sm_objectNameSingular;

    objectNameTranslated = wxGetTranslation(objectName);
    fullString += objectNameTranslated;

    if (!fallback.IsEmpty() && (cmdTranslated == cmd || objectNameTranslated == objectName))
    {
        wxString fallbackTranslated = wxGetTranslation(fallback);
        if (fallbackTranslated != fallback)
            fullString = fallbackTranslated;
    }

    return fullString;
}

void wxPinboardCtrl::Init()
{
    if (sm_objectNameSingular.IsEmpty())
        sm_objectNameSingular = wxTRANSLATE("Note");
    if (sm_objectNamePlural.IsEmpty())
        sm_objectNamePlural = wxTRANSLATE("Notes");

    m_toolTipsEnabled = false;
    m_timer.SetOwner(this);
    m_toolTipShape = NULL;
    m_toolTipDelay = 1000;
    m_captionOn = true;
    m_scrollable = true;
    m_dragToScroll = false;
    m_dragMode = wxPINBOARD_DRAG_NONE;
    m_draggedShape = NULL;
    m_dragImage = NULL;
    m_editedShape = NULL;
    m_editInPlaceCtrl = NULL;
    m_lastFlashed = 0;
    m_lastAutoscrolled = 0;
    m_autoScrollState = wxPINBOARD_AUTOSCROLL_NONE;
    m_mouseCaptured = false;
    m_data = NULL;
    m_backgroundContextMenu = NULL;
    m_shapeContextMenu = NULL;
    m_clickedShape = NULL;
    m_originalFocusShape = NULL;
    m_captionEditCtrl = NULL;
    m_editingCaption = false;
    m_menuPosition = wxPoint(-1, -1);
    m_pinboardToolTipWindow = NULL;
    m_lastNotePosition = wxDefaultPosition;
    m_normalCursor = wxCursor(wxCURSOR_HAND);
    m_autoBringToFront = true;
    m_scaleFactor = 1.0;
    m_origin = wxPoint(0, 0);
    m_readonly = false;
    m_batchedCommandDepth = 0;
    m_batchedCommand = NULL;

    GetDefaultVisualProperties().SetBackgroundStyle(wxT("Colour"));
}

void wxPinboardCtrl::DoPrepareDC(wxDC& dc)
{
    wxScrolledWindow::DoPrepareDC(dc);
}

// Define the repainting behaviour
void wxPinboardCtrl::OnPaint(wxPaintEvent& event)
{
#if wxPINBOARD_USE_BUFFERED_PAINT
    RecreateBuffer();
    wxBufferedPaintDC dc(this, m_bufferBitmap /*, wxBUFFER_VIRTUAL_AREA */);
#else
    wxPaintDC dc(this);
#endif

    PrepareDC(dc);

    dc.SetUserScale(GetScaleFactor(), GetScaleFactor());

    wxRegion region = GetUpdateRegion();

    DrawBackground(dc, & region, true);

    // Refresh the backing bitmap, but only if we have to
    if (m_data)
    {
        DrawShapes(dc, & region);
    }

    DrawAfter(dc, & region, true);

    dc.SetUserScale(1.0, 1.0);
}

// Refreshes foreground, and background depending on buffer mode
void wxPinboardCtrl::RefreshCtrl()
{
#if wxPINBOARD_USE_BUFFERED_PAINT
    Refresh(false);
#else
    Refresh(true);
#endif
}

#if wxPINBOARD_USE_BUFFERED_PAINT
/// Recreate buffer bitmap if necessary
bool wxPinboardCtrl::RecreateBuffer(const wxSize& size)
{
    wxSize sz = size;
    if (sz == wxDefaultSize)
        sz = GetClientSize();
        
    if (sz.x < 1 || sz.y < 1)
        return false;
        
    if (!m_bufferBitmap.Ok() || HiDPI::GetScaledBitmapWidth(m_bufferBitmap) < sz.x || HiDPI::GetScaledBitmapHeight(m_bufferBitmap) < sz.y)
    {
        // As per http://trac.wxwidgets.org/ticket/14403, prevent very inefficient fix to alpha bits of
        // destination by making the backing bitmap 24-bit.
#if defined(__WXMSW__) && wxCHECK_VERSION(3,0,0)
        m_bufferBitmap = wxBitmap(sz.x, sz.y, 24);
#elif wxCHECK_VERSION(3,1,0)
        wxBitmap bitmap;
        bitmap.CreateScaled(sz.x, sz.y, -1, HiDPI::GetBitmapScale(this) > 1.0 ? 2.0 : 1.0);
        m_bufferBitmap = bitmap;
#else
        m_bufferBitmap = wxBitmap(sz.x, sz.y);
#endif
    }

    return m_bufferBitmap.Ok();
}
#endif


void wxPinboardCtrl::OnMouseEvent(wxMouseEvent& event)
{
#if 0
    // If we don't have this, we can end up processing a rogue left-up
    // event (afer opening a file) while the file is being opened, and
    // we get an assert when trying to access bitmaps etc.
    if (stMutex::Working())
        return;
#endif

    if (event.ButtonDown())
        wxWindow::SetFocus();

    wxPinboardData* data = GetData();
    if (!data)
    {
        event.Skip();
        return;
    }

    // For keyboard context menu press, Windows sends right-click before
    // context menu event is handled. Handle this in its rightful place.
    if (event.RightDown() && event.GetPosition() == wxDefaultPosition)
    {
        event.Skip();
        return;
    }

    wxPoint mousePos = event.GetPosition();
    wxRect rect;
    GetVirtualRect(rect);
    mousePos.x += rect.x;
    mousePos.y += rect.y;

    // Converted to shape coordinates
    mousePos.x -= GetOrigin().x;
    mousePos.y -= GetOrigin().y;

    m_lastPos = mousePos;

    wxPinboardShape* shape = FindShape(GetUnscaledPoint(m_lastPos));
    if (m_timer.IsRunning() && shape != m_toolTipShape)
    {
        m_timer.Stop();
        m_toolTipShape = NULL;
    }

    if (IsToolTipShowing() && shape != m_toolTipShape)
        HideTip();

    if (event.ButtonDown())
    {
        UIUtilities::EnsureParentAuiTabSelected(this);
        HideTip();
        wxWindow::SetFocus();
    }

    if (event.ButtonDClick())
    {
        FinishAllEditing();

        if (m_draggedShape)
        {
            StopDragging(mousePos, event);
        }

        OnDoubleClick(FindShape(GetUnscaledPoint(m_lastPos)), m_lastPos);
    }
    else if (event.LeftDown())
    {
        FinishAllEditing();

        if (shape)
        {
            // Only deselect other shape now if there's one, that has the focus, as per Windows desktop behaviour
            if (!event.ControlDown() && data->GetSelections().GetCount() == 1 && GetFirstShape(data->GetSelections()) != shape && GetShapeFocus() == GetFirstShape(data->GetSelections()))
            {
                // First clear existing shapes
                DeselectAll(NULL);
            }

            //data->SelectShape(shape, true);
            
            SetShapeFocus(shape);

            wxASSERT_MSG( (m_draggedShape == NULL), wxT("A shape was still being dragged!"));
            if (m_draggedShape)
            {
                StopDragging(mousePos, event);
                return;
            }

            if (data && event.ControlDown())
            {
                m_draggedShape = shape;
                m_dragStartPos = mousePos;
                return;
            }

            if (!IsReadOnly())
            {
                if (shape->CanResize() && shape->HitTest(GetUnscaledPoint(m_lastPos), data) == wxPINBOARD_HITTEST_RESIZE_CORNER)
                {
                    SetCursor(wxCursor(wxCURSOR_SIZENWSE));
                    m_dragStartPos = mousePos;
                    m_draggedShape = shape;
                    m_dragMode = wxPINBOARD_DRAG_SIZING_DRAGGING;
                    m_dragRect = GetScaledRect(shape->GetRect(m_data));
                    m_dragRect.x -= GetOrigin().x;
                    m_dragRect.y -= GetOrigin().y;
                    
                    CheckCaptureMouse();
                }
                else
                {
                    if (shape->CanMove())
                    {
                        m_dragMode = wxPINBOARD_DRAG_START;
                        
                        m_dragStartPos = mousePos;
                        m_draggedShape = shape; // The 'reference' piece being dragged
                        
                        data->CheckSelectionValid();
                        
                        m_draggedShapes.Clear();
                        data->GetAllSelectedShapes(m_draggedShape, m_draggedShapes); // All shapes being dragged
                        
#if wxPINBOARD_USE_PINBOARD_DRAG_IMAGE
                        m_dragImage = new wxPinboardCtrlDragImage(this);
                        // For efficiency, use the same bitmap for the drag backing store
                        // rather than keep creating it
                        //m_dragImage->SetBackingBitmap(& m_dragBackingBitmap);
#else
                        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
                        while (node)
                        {
                            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
                            
                            shape->SetSavedPosition(shape->GetPosition());
                            shape->SaveCurrentPositionInfo(); // save any related extra info
                            
                            node = node->GetNext();
                        }
#endif
                        m_dragRect = GetBoundingBox(m_draggedShapes);
                        
                        // Check that all the objects in the selection are also in the main list of shapes
                        data->CheckSelectionValid();
                    }
                }
            }
        }
        else
        {
            // No shape: could be dragging rubber band, or background
            if ((GetDragToScroll() && !event.ControlDown()) || (!GetDragToScroll() && event.ControlDown()))
            {
                m_dragMode = wxPINBOARD_DRAG_SCROLL_START;
                m_dragStartPos = event.GetPosition(); // use physical to ignore scroll position when calculating offset
                m_dragScrollStartPos = GetCurrentPixelScrollPosition();
                CalculateScrollbars(1);
            }
            else
                m_dragMode = wxPINBOARD_DRAG_RUBBERBAND_START;

            m_dragRect = wxRect(mousePos.x, mousePos.y, 0, 0);

            wxWindow::SetFocus();

            CheckCaptureMouse();
        }

    }
    else if (event.RightDown())
    {
        FinishAllEditing();

        CancelDragging(/* event.GetPosition(), event */);

        m_dragMode = wxPINBOARD_DRAG_NONE;
        CheckReleaseMouse();

        // Allow context menu to kick in
        event.Skip();
    }
    else if (event.LeftUp())
    {
        StopDragging(mousePos, event);

        if (event.AltDown() && shape && shape->CanEditProperties())
        {
            shape->EditProperties(this, wxGetTopLevelParent(this));
        }
        else
        {
            if (shape)
                shape->OnLeftClickTool(this);
        }
    }
    // Check for spurious double-click
    else if (event.ButtonDClick())
    {
        StopDragging(mousePos, event);
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_SIZING_DRAGGING))
    {
        if (m_draggedShape)
        {
            int minDim = HiDPI::Scale(5, this);

            wxRect rect = m_draggedShape->GetRect(m_data);
            int w = GetUnscaledPoint(mousePos).x - rect.x;
            if (w < minDim)
                w = minDim;

            int h = GetUnscaledPoint(mousePos).y - rect.y;
            if (h < minDim)
                h = minDim;

            m_draggedShape->SetSize(wxSize(w, h));
            m_draggedShape->OnSize(wxSize(w, h), true);

            RefreshCtrl();
        }
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_START))
    {
        if (!event.LeftIsDown())
        {
            //wxLogDebug("About to release mouse  - !event.LeftIsDown()");
            CheckReleaseMouse();
            m_dragMode = wxPINBOARD_DRAG_NONE;
        }

        int tolerance = HiDPI::Scale(2, this);
        int dx = mousePos.x - m_dragStartPos.x;
        int dy = mousePos.y - m_dragStartPos.y;
        if (IsReadOnly() || (abs(dx) <= tolerance && abs(dy) <= tolerance))
            return;

        // Start the drag.
        m_dragMode = wxPINBOARD_DRAG_DRAGGING;

        //SetCursor(wxGetApp().GetHandMoveCursor());

#if wxPINBOARD_USE_PINBOARD_DRAG_IMAGE
        // Calculate the 'hotspot' (offset) into the overall (multiple) image
        wxPoint offset = m_dragStartPos - m_dragRect.GetPosition();

        // BeginDrag captures the mouse, so release if captured
        CheckReleaseMouse();

        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            
            shape->Show(false);
            shape->Refresh(data, true);
            
            node = node->GetNext();
        }
        Update();
        
        m_dragImage->BeginDrag(offset, this);
        m_mouseCaptured = true;        
        m_dragImage->Move(m_dragStartPos - wxPoint(rect.x, rect.y));
        m_dragImage->Show();
#else
        CheckCaptureMouse();

        wxPoint offset =  mousePos - m_dragStartPos;
        wxPoint unscaledOffset = GetUnscaledPoint(offset);

        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

            if (GetAutoBringToFront() && m_draggedShapes.GetCount() == 1)
                BringToFront(shape, false);

            shape->SetPosition(wxPoint(shape->GetSavedPosition().x + unscaledOffset.x, shape->GetSavedPosition().y + unscaledOffset.y));
            shape->OnMove(shape->GetPosition(), false);

            node = node->GetNext();
        }
        RefreshCtrl();

#endif
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_DRAGGING))
    {
//        LimitDraggedPosition(newPos);
#if wxPINBOARD_USE_PINBOARD_DRAG_IMAGE
        wxPoint newPos = mousePos;
        m_dragImage->Move(newPos - wxPoint(rect.x, rect.y));
        StartStopAutoScrollIfNecessary(event.GetPosition());
        //DoAutoscrollStep(m_autoScrollState);
#else
        wxPoint offset = mousePos - m_dragStartPos;
        wxPoint unscaledOffset = GetUnscaledPoint(offset);

        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            
            shape->SetPosition(wxPoint(shape->GetSavedPosition().x + unscaledOffset.x, shape->GetSavedPosition().y + unscaledOffset.y));
            shape->OnMove(shape->GetPosition(), true);

            node = node->GetNext();
        }
        RefreshCtrl();
#endif
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_START))
    {
        int tolerance = HiDPI::Scale(2, this);
        int dx = mousePos.x - m_dragRect.x;
        int dy = mousePos.y - m_dragRect.y;
        if (abs(dx) <= tolerance && abs(dy) <= tolerance)
            return;
        
        // Start the drag.
        m_dragMode = wxPINBOARD_DRAG_RUBBERBAND_DRAGGING;
        m_dragRect.width = dx;
        m_dragRect.height = dy;

        // Draw the rectangle
        wxClientDC dc(this);
        PrepareDC(dc);
        wxPoint pt = dc.GetDeviceOrigin() + GetOrigin();
        dc.SetDeviceOrigin(pt.x, pt.y);

#if wxCHECK_VERSION(2,9,0)
        wxDCOverlay overlaydc( m_overlay, &dc );
        overlaydc.Clear();
        dc.SetLogicalFunction(wxCOPY);
#else
        dc.SetLogicalFunction(wxINVERT);
#endif

        dc.SetBrush(* wxTRANSPARENT_BRUSH);
        wxPen dottedPen(* wxBLACK, 1, data->GetVisualProperties().GetDragOutlineStyle());
        dc.SetPen(dottedPen);

        dc.DrawRectangle(m_dragRect);
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_DRAGGING))
    {
        int dx = mousePos.x - m_dragRect.x;
        int dy = mousePos.y - m_dragRect.y;

        // Erase old rectangle
        wxClientDC dc(this);
        PrepareDC(dc);
        wxPoint pt = dc.GetDeviceOrigin() + GetOrigin();
        dc.SetDeviceOrigin(pt.x, pt.y);
        dc.SetBrush(* wxTRANSPARENT_BRUSH);

#if wxCHECK_VERSION(2,9,0)
        wxDCOverlay overlaydc( m_overlay, &dc );
        overlaydc.Clear();
        dc.SetLogicalFunction(wxCOPY);
#else
        dc.SetLogicalFunction(wxINVERT);
        // Erase the old rectangle
        wxPen dottedPen(* wxBLACK, 1, data->GetVisualProperties().GetDragOutlineStyle());
        dc.SetPen(dottedPen);
        dc.DrawRectangle(m_dragRect);
#endif

        // Draw the new rectangle
        m_dragRect.width = dx;
        m_dragRect.height = dy;
        dc.DrawRectangle(m_dragRect);
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_SCROLL_START))
    {
        int tolerance = HiDPI::Scale(2, this);
        int dx = event.GetPosition().x - GetOrigin().x - m_dragStartPos.x;
        int dy = event.GetPosition().y - GetOrigin().y - m_dragStartPos.y;
        if (abs(dx) <= tolerance && abs(dy) <= tolerance)
            return;
        
        m_dragMode = wxPINBOARD_DRAG_SCROLL_DRAGGING;

        DoDragScroll(m_dragScrollStartPos + (m_dragStartPos - event.GetPosition() - GetOrigin()));
    }
    else if (event.Dragging() && (m_dragMode == wxPINBOARD_DRAG_SCROLL_DRAGGING))
    {
        DoDragScroll(m_dragScrollStartPos + (m_dragStartPos - event.GetPosition() - GetOrigin()));
    }
    else if (event.Moving() && m_draggedShape)
    {
        wxLogDebug(wxT("Thought we were still dragging but only moving the mouse: cancelling dragging."));
        CancelDragging();
    }
    else if (event.Leaving())
    {
    }
    else if (event.Entering())
    {
    }
    else
    {
        if (event.Moving() && !IsReadOnly())
        {
            wxPinboardShape* shape = FindShape(GetUnscaledPoint(mousePos));
            if (shape && shape->CanResize() && shape->HitTest(GetUnscaledPoint(mousePos), m_data) == wxPINBOARD_HITTEST_RESIZE_CORNER)
                SetCursor(wxCursor(wxCURSOR_SIZENWSE));
            else
                SetCursor(m_normalCursor);

            if (!IsEditing() && !IsEditingCaption() && !IsToolTipShowing() && shape && m_toolTipsEnabled && !m_timer.IsRunning())
            {
                m_toolTipShape = shape;
                m_timer.Start(m_toolTipDelay, true /* one shot */);
            }
        }

        // JACS - necessary?
        event.Skip();

        // Found spurious event, stop dragging
        if (m_draggedShape)
        {
            wxLogDebug(wxT("Unknown event, cancelling dragging."));
            CancelDragging();
        }
    }
}

// Called when we get a double-click
void wxPinboardCtrl::OnDoubleClick(wxPinboardShape* shape, const wxPoint& WXUNUSED(pos))
{
    if (shape)
    {
        shape->OnActivateTool(this);
    }
}


// The action to take when left up is received, or the drag must be finished
// for a different reason such as a time-out
void wxPinboardCtrl::StopDragging(const wxPoint& pos, wxMouseEvent& event)
{
    SetCursor(m_normalCursor);

    wxPinboardData* data = GetData();

    m_autoScrollState = wxPINBOARD_AUTOSCROLL_NONE;
    if (m_dragMode == wxPINBOARD_DRAG_SIZING_DRAGGING)
    {
        SetShapeFocus(m_draggedShape);
        m_dragMode = wxPINBOARD_DRAG_NONE;

        wxASSERT(m_draggedShape != NULL);

        if (m_draggedShape)
        {        
            wxPoint unscaledPos = GetUnscaledPoint(pos);
            wxRect rect = m_draggedShape->GetRect(m_data);

            int minDim = HiDPI::Scale(5, this);

            int w = unscaledPos.x - rect.x;
            if (w < minDim)
                w = minDim;

            int h = unscaledPos.y - rect.y;
            if (h < minDim)
                h = minDim;

            m_draggedShape->SetSize(wxSize(w, h));
            m_draggedShape->OnSize(wxSize(w, h), false);
            m_draggedShape->OnEndSize(wxSize(w, h));

            CheckReleaseMouse();

            RefreshCtrl();

            if (m_draggedShape)
            {
                wxString name = GetCommandName(wxTRANSLATE("Resize"), false, wxTRANSLATE("Resize Note"));
#if 1
                wxPinboardCommand* cmd = new wxPinboardCommand(name, data, NULL, true /* ignore first time */);
                // Passing old position for undoing
                cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_MOVE_SHAPE,
                    wxRect(GetUnscaledPoint(m_dragRect.GetPosition()), GetUnscaledSize(m_dragRect.GetSize())),
                    m_draggedShape));
#else
                wxPinboardCommand* cmd = new wxPinboardCommand(name, data, NULL, true /* ignore first time */);
                wxPinboardShape* oldShape = m_draggedShape->MinimalClone();
                oldShape->SetPosition(GetUnscaledPoint(m_dragRect.GetPosition()));
                oldShape->SetSize(GetUnscaledSize(m_dragRect.GetSize()));

                // oldShape is passed in where new shape would normally be, but it's OK because
                // we're ignoring the first Do().
                cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_MOVE_SHAPE, oldShape, m_draggedShape));
#endif

                data->GetCommandProcessor()->Submit(cmd);
                m_draggedShape = NULL;
            }
        }
        else
        {
            m_dragMode = wxPINBOARD_DRAG_NONE;
            m_draggedShapes.Clear();
            CheckReleaseMouse();
        }
    }
#if 0
    else if (m_dragMode == wxPINBOARD_DRAG_NONE || m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_START)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
        CheckReleaseMouse();

        bool needRefresh = m_data && m_data->GetSelections().GetCount() > 0;
        DeselectAll(NULL);

        if (needRefresh)
            RefreshCtrl();

        wxWindow::SetFocus();
    }
#endif
    else if (m_dragMode == wxPINBOARD_DRAG_NONE || m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_START || m_dragMode == wxPINBOARD_DRAG_START || m_dragMode == wxPINBOARD_DRAG_SCROLL_START)
    {
        int oldDragMode = m_dragMode;
        m_dragMode = wxPINBOARD_DRAG_NONE;

        if (GetScrollable())
        {
            if (m_dragMode == wxPINBOARD_DRAG_SCROLL_START)
                SetScrollRate(wxPINBOARD_SCROLL_INCREMENT, wxPINBOARD_SCROLL_INCREMENT);
        }

        // If the drag mode was just wxPINBOARD_DRAG_NONE, this may be a spurious side-effect
        // of a double-click, so don't deselect.
        if (!event.ControlDown() && oldDragMode != wxPINBOARD_DRAG_NONE)
            DeselectAll(m_draggedShape);
        
        CheckReleaseMouse();

        wxPinboardShape* previousFocus = m_originalFocusShape;

        // Again, there might have been a spurious left-up, so only do this if we're sure
        // we left-clicked.
        if (oldDragMode != wxPINBOARD_DRAG_NONE)
            SetShapeFocus(m_draggedShape);

        if (m_draggedShape)
        {
            bool hitTitle = (wxPINBOARD_HITTEST_SHAPE_TITLE == m_draggedShape->HitTest(m_dragStartPos, data));

            if (GetAutoBringToFront())
                BringToFront(m_draggedShape, true);
            
            if (event.ControlDown())
            {
                data->SelectShape(m_draggedShape, !m_draggedShape->IsSelected());
                m_draggedShape->Refresh(m_data);
            }
            else
            {            
                data->SelectShape(m_draggedShape, true);
                m_draggedShape->Refresh(m_data);

                if (hitTitle && previousFocus == m_draggedShape)
                {
                    StartEditingCaption(m_draggedShape);
                }
                else if (!hitTitle)
                {
                    // Now done in OnLeftClickTool
                    // StartEditing(m_draggedShape);
                }
            }
        }

#if wxPINBOARD_USE_PINBOARD_DRAG_IMAGE
        if (m_dragImage)
        {
            m_dragImage->EndDrag();
            delete m_dragImage;
            m_dragImage = NULL;
        }
#endif
        m_draggedShape = NULL;
        m_draggedShapes.Clear();
    }
    else if (m_dragMode == wxPINBOARD_DRAG_DRAGGING)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
#if wxPINBOARD_USE_PINBOARD_DRAG_IMAGE
        m_dragImage->Hide();
        m_dragImage->EndDrag();
        m_mouseCaptured = false;

        SetShapeFocus(m_draggedShape);
        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();           
            shape->Show(true);
            node = node->GetNext();
        }

        delete m_dragImage;
        m_dragImage = NULL;

        wxPoint offset1 = GetUnscaledPoint(m_dragStartPos) - m_draggedShape->GetPosition();

        // This is the top-left of the dragged shape
        wxPoint unscaledPos(GetUnscaledPoint(pos));
        wxPoint draggedShapePosition = wxPoint(unscaledPos.x - offset1.x, unscaledPos.y - offset1.y);

        wxPoint offset2 = draggedShapePosition - m_draggedShape->GetPosition();

        bool movedShape = false;

        // Submit move
        wxString name = GetCommandName(wxTRANSLATE("Move"), false, wxTRANSLATE("Move Note"));
        wxPinboardCommand* cmd = new wxPinboardCommand(name, data);
        node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

            // Don't allow it to be dragged off the window, top or left
            int margin = HiDPI::Scale(5, this);

#if 1
            wxRect rect(shape->GetPosition() + offset2, shape->GetSize());
            if (rect.GetBottom() < margin)
                rect.y = 0;
            if (rect.GetRight() < margin)
                rect.x = 0;

            cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_MOVE_SHAPE, rect, shape));
#else
            wxPinboardShape* newShape = shape->MinimalClone();
            newShape->SetPosition(newShape->GetPosition() + offset2);

            wxRect rect = newShape->GetRect(GetData());
            if (rect.GetBottom() < margin)
                newShape->SetPosition(wxPoint(newShape->GetPosition().x, 0));
            if (rect.GetRight() < margin)
                newShape->SetPosition(wxPoint(0, newShape->GetPosition().y));

            cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_MOVE_SHAPE, newShape, shape));
#endif
            node = node->GetNext();
        }
        data->GetCommandProcessor()->Submit(cmd);
#else

        if (m_draggedShape)
        {
            m_draggedShape->OnMove(m_draggedShape->GetPosition(), false);

            SetShapeFocus(m_draggedShape);
            data->SelectShape(m_draggedShape, true);
        }

        CheckReleaseMouse();

        DoEndDragShapes(m_draggedShapes, pos);

        CalculateScrollbars();
        RefreshCtrl();
#endif

        m_draggedShape = NULL;
        m_draggedShapes.Clear();

        data->SetModified(true);
    }
    else if (m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_DRAGGING)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
        CheckReleaseMouse();

        int dx = pos.x - m_dragRect.x;
        int dy = pos.y - m_dragRect.y;

        // Erase old rectangle
        wxClientDC dc(this);
        PrepareDC(dc);
        wxPoint pt = dc.GetDeviceOrigin() + GetOrigin();
        dc.SetDeviceOrigin(pt.x, pt.y);

#if wxCHECK_VERSION(2,9,0)
        {
            wxDCOverlay overlaydc( m_overlay, &dc );
            overlaydc.Clear();
        }
        m_overlay.Reset();
#else
        dc.SetLogicalFunction(wxINVERT);
        dc.SetBrush(* wxTRANSPARENT_BRUSH);
        wxPen dottedPen(* wxBLACK, 1, data->GetVisualProperties().GetDragOutlineStyle());
        dc.SetPen(dottedPen);
        dc.DrawRectangle(m_dragRect);

        dc.SetLogicalFunction(wxCOPY);
#endif

        m_dragRect.width = dx;
        m_dragRect.height = dy;

        // Switch the rectangle around in case it's gone negative
        if (m_dragRect.width < 0)
        {
            m_dragRect.x += m_dragRect.width;
            m_dragRect.width = - m_dragRect.width;
        }
        if (m_dragRect.height < 0)
        {
            m_dragRect.y += m_dragRect.height;
            m_dragRect.height = - m_dragRect.height;
        }

        // First clear existing pieces
        DeselectAll(NULL);

        // Select all within the rectangle
        wxList::compatibility_iterator node = data->GetShapes().GetShapes().GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            wxRect rect = GetScaledRect(shape->GetRect(data));
            if (shape->IsShown() && DataUtilities::WhollyContains(m_dragRect, rect))
            {
                data->SelectShape(shape, true);
            }
            node = node->GetNext();
        }

        RefreshCtrl();
    }
    else if (m_dragMode == wxPINBOARD_DRAG_SCROLL_DRAGGING)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
        CheckReleaseMouse();

        CalculateScrollbars(wxPINBOARD_SCROLL_INCREMENT);
    }
}

void wxPinboardCtrl::DoEndDragShapes(wxList& draggedShapes, const wxPoint& pos)
{
    // Submit move
    wxString name = GetCommandName(wxTRANSLATE("Move"), false, wxTRANSLATE("Move Note"));
    wxPinboardCommand* cmd = new wxPinboardCommand(name, GetData(), NULL, true /* don't do first time */);
    wxPoint offset = pos - m_dragStartPos;
    wxPoint unscaledOffset = GetUnscaledPoint(offset);
    
    wxList::compatibility_iterator node = draggedShapes.GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        
        // Don't allow it to be dragged off the window, top or left
        int margin = HiDPI::Scale(5, this);
        
        wxPoint newPos = wxPoint(shape->GetSavedPosition().x + unscaledOffset.x, shape->GetSavedPosition().y + unscaledOffset.y);

#if 1
        wxRect rect(newPos, shape->GetSize());
        if (rect.GetBottom() < margin)
            newPos.y = 0;
        if (rect.GetRight() < margin)
            newPos.x = 0;
        shape->SetPosition(newPos);
        shape->OnMove(newPos, false);
        shape->OnEndMove(newPos);

        wxRect newRect(shape->GetSavedPosition(), shape->GetSize());
        wxPinboardCommandState* state = CreateCommandState();
        state->Create(name, wxPINBOARD_CMD_MOVE_SHAPE, newRect, shape);
        // Copy any extra relevant info for restoring the position later
        shape->CopySavedPositionInfoTo(state);

        cmd->AddState(state);
#else
        shape->SetPosition(rect.GetPosition());
        
        wxRect rect = shape->GetRect(GetData());
        if (rect.GetBottom() < margin)
            shape->SetPosition(wxPoint(shape->GetPosition().x, 0));
        if (rect.GetRight() < margin)
            shape->SetPosition(wxPoint(0, shape->GetPosition().y));
        
        wxPinboardShape* newShape = shape->MinimalClone();
        newShape->SetPosition(shape->GetSavedPosition());
        
        cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_MOVE_SHAPE, newShape, shape));
#endif

        node = node->GetNext();
    }
    GetData()->GetCommandProcessor()->Submit(cmd);
}    

// Drag scroll helper
void wxPinboardCtrl::DoDragScroll(const wxPoint& pos)
{
    wxPoint p(pos);
    if (pos.x < 0)
        p.x = 0;
    if (pos.y < 0)
        p.y = 0;

    ScrollToPos(p);
}

// Abort drag operation because we lost the capture
void wxPinboardCtrl::CancelDragging()
{
    m_mouseCaptured = false;
    m_autoScrollState = wxPINBOARD_AUTOSCROLL_NONE;

    SetCursor(m_normalCursor);

    wxPinboardData* data = GetData();

    if (m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_START)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
    }
    else if (m_dragMode == wxPINBOARD_DRAG_START)
    {
        m_draggedShape->Show(true);

        m_draggedShape->Refresh(data);

        CheckReleaseMouse();

        m_dragMode = wxPINBOARD_DRAG_NONE;
        if (m_dragImage)
        {
            m_dragImage->EndDrag();
            delete m_dragImage;
            m_dragImage = NULL;
        }
        m_draggedShape = NULL;
        m_draggedShapes.Clear();
    }
    else if (m_dragMode == wxPINBOARD_DRAG_DRAGGING)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
        if (m_dragImage)
        {
            m_dragImage->Hide();
            m_dragImage->EndDrag();
            delete m_dragImage;
            m_dragImage = NULL;

            m_mouseCaptured = false;
        }

        wxList::compatibility_iterator node = m_draggedShapes.GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();           
            shape->Show(true);
            node = node->GetNext();
        }
        m_draggedShape = NULL;
        m_draggedShapes.Clear();

        data->SetModified(true);

        RefreshCtrl();
    }
    else if (m_dragMode == wxPINBOARD_DRAG_RUBBERBAND_DRAGGING)
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;
        CheckReleaseMouse();

        // Erase old rectangle
        wxClientDC dc(this);
        PrepareDC(dc);
        wxPoint pt = dc.GetDeviceOrigin() + GetOrigin();
        dc.SetDeviceOrigin(pt.x, pt.y);

#if wxCHECK_VERSION(2,9,0)
        {
            wxDCOverlay overlaydc( m_overlay, &dc );
            overlaydc.Clear();
        }
        m_overlay.Reset();
#else
        dc.SetLogicalFunction(wxINVERT);
        dc.SetBrush(* wxTRANSPARENT_BRUSH);
        wxPen dottedPen(* wxBLACK, 1, data->GetVisualProperties().GetDragOutlineStyle());
        dc.SetPen(dottedPen);
        dc.DrawRectangle(m_dragRect);

        dc.SetLogicalFunction(wxCOPY);
#endif
    }
    else
    {
        m_dragMode = wxPINBOARD_DRAG_NONE;

        // In case we were dragging the background
        CalculateScrollbars();
    }
}

wxPinboardShape* wxPinboardCtrl::FindShape(const wxPoint& pos)
{
    if (!GetData())
        return NULL;

    wxPinboardData* data = GetData();
    wxPinboardShape* foundShape = NULL;

    wxList::compatibility_iterator node = data->GetShapes().GetShapes().GetLast();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        
        if (shape->IsShown() && shape->HitTest(pos, data))
        {
            foundShape = shape;
            break;
        }
        
        node = node->GetPrevious();
    }

    // Draw the selected shape again, last, in case it would be obscured by another shape.
    if (!GetAutoBringToFront() && GetEditedOrDraggedShape() && GetEditedOrDraggedShape()->IsShown())
    {
        wxPinboardShape* shape = GetEditedOrDraggedShape();
        if (shape->HitTest(pos, data))
            foundShape = shape;
    }

    return foundShape;
}

// Returns the total bounding box of all shapes which may be dragged.
wxRect wxPinboardCtrl::GetBoundingBox(wxList& list) const
{
    wxPinboardData* data = GetData();

    wxList::compatibility_iterator node = list.GetFirst();
    wxRect rect(0, 0, 0, 0);
    bool uninitialised = true;

    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        
        wxRect rectShape = shape->GetRect(data);
        
        if (uninitialised)
        {
            rect = rectShape;
            uninitialised = false;
        }
        
        if (rectShape.GetLeft() < rect.GetLeft())
        {
            rect.width += (rect.x - rectShape.x);
            rect.x = rectShape.x;
        }
        if (rectShape.GetTop() < rect.GetTop())
        {
            rect.height += (rect.y - rectShape.y);
            rect.y = rectShape.y;
        }
        if (rectShape.GetRight() > rect.GetRight())
        {
            rect.width += (rectShape.GetRight() - rect.GetRight());
        }
        if (rectShape.GetBottom() > rect.GetBottom())
        {
            rect.height += (rectShape.GetBottom() - rect.GetBottom());
        }
        
        node = node->GetNext();
    }
    return rect;
}

// Do initial layout for each shape
bool wxPinboardCtrl::DoInitialLayout()
{
    if (GetData())
    {
        for (wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            shape->InitialLayout(this);
        }
    }

    return true;
}


// Wrappers for capture/end capture mouse, with checking
void wxPinboardCtrl::CheckCaptureMouse()
{
    if (m_mouseCaptured)
        return;
    CaptureMouse();
    // wxLogDebug(wxT("Captured mouse"));
    m_mouseCaptured = true;
}

void wxPinboardCtrl::CheckReleaseMouse()
{
    if (!m_mouseCaptured || (GetCapture() != this))
        return;
    ReleaseMouse();
    // wxLogDebug(wxT("Released mouse"));
    m_mouseCaptured = false;
}

void wxPinboardCtrl::OnMouseCaptureChanged(wxMouseCaptureChangedEvent& event)
{
    if (m_dragMode != wxPINBOARD_DRAG_NONE)
    {
        wxLogDebug(wxT("Aborted drag"));
        CancelDragging();
    }
}

void wxPinboardCtrl::OnEraseBackground(wxEraseEvent& event)
{
}

// Draws the background
void wxPinboardCtrl::DrawBackground(wxDC& dc, wxRegion* updateRegion, bool transformed)
{
    wxRect rect2;
    GetVirtualRect(rect2);
    wxRect rect;
    wxSize sz = GetClientSize();
    rect = wxRect(0, 0, sz.x / GetScaleFactor(), sz.y / GetScaleFactor());

    wxPinboardData* data = GetData();
    wxPoint oldOrigin = dc.GetDeviceOrigin();

    int mode = wxColourSwatch::SwatchNameToMode(data ? data->GetVisualProperties().GetBackgroundStyle() : GetDefaultVisualProperties().m_backgroundStyle);

    if (mode != wxSWATCH_MODE_COLOUR)
    {
        // If drawing a bitmap, have to start from zero
        // in order to keep alignment correct.
        // So just make the rect size bigger to allow
        // for where we're scrolled to.
        if (!transformed)
            //dc.SetDeviceOrigin( - rect2.x / GetScaleFactor(), -rect2.y / GetScaleFactor());
            dc.SetDeviceOrigin( - rect2.x , -rect2.y );
        
        rect.width += rect2.x / GetScaleFactor();
        rect.height += rect2.y/ GetScaleFactor();
    }
    if (mode == wxSWATCH_MODE_COLOUR)
    {
        if (!transformed)
            dc.SetDeviceOrigin( - rect2.x / GetScaleFactor(), -rect2.y / GetScaleFactor() );

        rect.x += rect2.x / GetScaleFactor();
        rect.y += rect2.y / GetScaleFactor();
    }

    switch (mode)
    {
    case wxSWATCH_MODE_COLOUR:
        {
            wxColour col(data ? data->GetVisualProperties().GetBackgroundColour() : GetDefaultVisualProperties().m_backgroundColour);
            wxBrush fillBrush(col, wxBRUSHSTYLE_SOLID);
            //wxPen fillPen(col, 1, wxSOLID);
            dc.SetBrush(fillBrush);
            dc.SetPen(* wxTRANSPARENT_PEN /* fillPen */);
            rect.x -= 1;
            rect.y -= 1;
            rect.width += 2;
            rect.height += 2;
            dc.DrawRectangle(rect);
            dc.SetBrush(wxNullBrush);
            dc.SetPen(wxNullPen);
            break;
        }    
    case wxSWATCH_MODE_BITMAP:
        {
            wxColour col(data ? data->GetVisualProperties().GetBackgroundColour() : GetDefaultVisualProperties().m_backgroundColour);
            wxBrush fillBrush(col, wxBRUSHSTYLE_SOLID);
            //wxPen fillPen(col, 1, wxSOLID);
            dc.SetBrush(fillBrush);
            dc.SetPen(* wxTRANSPARENT_PEN /* fillPen */);
            rect.x -= 1;
            rect.y -= 1;
            rect.width += 2;
            rect.height += 2;
            dc.DrawRectangle(rect);
            dc.SetBrush(wxNullBrush);
            dc.SetPen(wxNullPen);

            if (data->GetVisualProperties().GetBackgroundSize() != wxDefaultSize && data->GetVisualProperties().GetPageColour().IsOk())
            {
                wxPoint pt;
                // Have to unscale the origin since we're now scaling
                pt.x = GetOrigin().x / GetScaleFactor();
                pt.y = GetOrigin().y / GetScaleFactor();
                dc.SetPen(data->GetVisualProperties().GetPageColour());
                dc.SetBrush(wxBrush(data->GetVisualProperties().GetPageColour(), wxBRUSHSTYLE_SOLID));
                wxRect r(pt, data->GetVisualProperties().GetBackgroundSize());
                dc.DrawRectangle(r);
            }

            wxBitmap bitmap(data ? data->GetVisualProperties().GetBackgroundBitmap() : GetDefaultVisualProperties().GetBackgroundBitmap() );
            if (bitmap.Ok())
            {
                if (data->GetVisualProperties().GetTileBackground())
                {
                    wxEffects effects;
                    effects.TileBitmap(rect, dc, bitmap);
                }
                else
                {
                    dc.DrawBitmap(bitmap, (int) (GetOrigin().x / GetScaleFactor()), (int) (GetOrigin().y / GetScaleFactor()));
                }
            }
            break;
        }
    }

    if (!transformed)
    {
        dc.SetDeviceOrigin(oldOrigin.x, oldOrigin.y);
    }

    wxBitmap logoBitmap(data ? data->GetVisualProperties().GetLogoBitmap() : GetDefaultVisualProperties().GetLogoBitmap() );
    if (logoBitmap.Ok())
    {
        wxSize virtualClientSize;
        GetVirtualSize(& virtualClientSize.x, & virtualClientSize.y);
        wxPoint pt = wxPoint(wxMax(0, (virtualClientSize.x - HiDPI::GetScaledBitmapWidth(logoBitmap))/2), wxMax(0, (virtualClientSize.y - HiDPI::GetScaledBitmapHeight(logoBitmap))/2));
        // pt = pt - GetCurrentPixelScrollPosition();

        dc.DrawBitmap(logoBitmap, pt, true);
    }

}

// Draw the resizing corner
void wxPinboardCtrl::DrawResizeCorner(wxPinboardShape* shape, wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    wxRect rect = shape->GetRect(data, pt);

    int cornerSize = 6;

    wxPoint pos = shape->GetPosition();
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
}

void wxPinboardCtrl::OnIdle(wxIdleEvent& event)
{
    if (GetData())
    {
        wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().GetFirst();
        while (node)
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            if (shape->IsShown())
                shape->OnIdle();
            
            node = node->GetNext();
        }
    }
}

void wxPinboardCtrl::OnSize(wxSizeEvent& event)
{
    if (!GetData())
        return;

#if wxPINBOARD_USE_BUFFERED_PAINT
    RecreateBuffer();
#endif

    // On Mac, always adjust scrollbars so that the
    // scrollbars always show.
#ifdef __WXMAC__
    CalculateScrollbars();
#endif
}

void wxPinboardCtrl::OnChar(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_SPACE)
    {
        event.Skip();
    }
    else if (event.GetKeyCode() == WXK_ESCAPE)
    {
        event.Skip();
    }
    else if (event.GetKeyCode() == WXK_TAB)
    {
        DeselectAll();
        if (!GetShapeFocus() && GetData()->GetShapes().GetShapes().GetCount() > 0)
        {
            SetShapeFocus((wxPinboardShape*) GetData()->GetShapes().GetShapes()[0]);
        }
        else if (GetShapeFocus())
        {
            wxPinboardShape* nextShape = NULL;
            if (GetData()->GetShapes().GetShapes().GetCount() > 1)
            {
                wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().Find(GetShapeFocus());
                if (node)
                {
                    if (event.ShiftDown())
                    {
                        if (node->GetPrevious())
                            nextShape = (wxPinboardShape*) node->GetPrevious()->GetData();
                        else
                            nextShape = (wxPinboardShape*) GetData()->GetShapes().GetShapes()[GetData()->GetShapes().GetShapes().GetCount()-1];
                    }
                    else
                    {
                        if (node->GetNext())
                            nextShape = (wxPinboardShape*) node->GetNext()->GetData();
                        else
                            nextShape = (wxPinboardShape*) GetData()->GetShapes().GetShapes()[0];
                    }
                }
            }

            if (nextShape)
                SetShapeFocus(nextShape);
        }
    }
    else if (event.GetKeyCode() == WXK_RETURN)
    {
        if (event.ShiftDown() && GetShapeFocus() && GetShapeFocus()->CanEditProperties())
        {
            GetShapeFocus()->EditProperties(this, wxGetTopLevelParent(this));
        }
        else if (!event.ShiftDown() && GetShapeFocus())
            StartEditing(GetShapeFocus());
    }
    else if (event.GetKeyCode() == WXK_DELETE)
    {
        if (!IsReadOnly())
        {
            wxList shapes;
            GetActiveShapes(shapes);
            
            if (GetData() && shapes.GetCount() > 0)
            {
                wxString cmdName;
                if (shapes.GetCount() == 1)
                    cmdName = GetCommandName(wxTRANSLATE("Delete"), false, wxTRANSLATE("Delete Note"));
                else
                    cmdName = GetCommandName(wxTRANSLATE("Delete"), true, wxTRANSLATE("Delete Notes"));
                
                wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, GetData());
                for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
                {
                    wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
                    
                    cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_CUT_SHAPE, NULL, shape));
                }
                
                GetData()->GetCommandProcessor()->Submit(cmd);
            }
        }
    }
    else
        event.Skip();
}

void wxPinboardCtrl::DrawShapes(wxDC& dc, wxRegion* updateRegion)
{
    wxPoint currentDeviceOrigin = dc.GetDeviceOrigin();
    //wxPoint pt = currentDeviceOrigin + wxPoint(int(GetOrigin().x / GetScaleFactor()), int(GetOrigin().y / GetScaleFactor()));
    wxPoint pt = currentDeviceOrigin + GetOrigin();
    dc.SetDeviceOrigin(pt.x, pt.y);

    wxPinboardData* data = GetData();
    
    wxPinboardShape* lastShape = NULL;
    wxList::compatibility_iterator node = data->GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

        int flags = 0;

        if (shape == data->GetShapeFocus())
            flags |= wxPINBOARD_DRAW_FOCUSED;
        if (shape->IsSelected())
            flags |= wxPINBOARD_DRAW_SELECTED;

        if (shape->IsShown())
        {
            shape->Draw(dc, data, flags);        
            lastShape = shape;
        }
        node = node->GetNext();
    }

    // Draw the selected shape again, last, in case it would be obscured by another shape.
    if (!GetAutoBringToFront() && GetEditedOrDraggedShape() && GetEditedOrDraggedShape() != lastShape && GetEditedOrDraggedShape()->CanOverlayWhenDragging())
    {
        wxPinboardShape* shape = GetEditedOrDraggedShape();
        int flags = 0;
        if (shape == data->GetShapeFocus())
            flags |= wxPINBOARD_DRAW_FOCUSED;
        if (shape->IsSelected())
            flags |= wxPINBOARD_DRAW_SELECTED;

        if (shape->IsShown())
        {
            shape->Draw(dc, data, flags);        
        }
    }

    dc.SetDeviceOrigin(currentDeviceOrigin.x, currentDeviceOrigin.y);
}

// Get the current view in virtual coordinates
void wxPinboardCtrl::GetVirtualRect(wxRect& rect)
{
    int viewStartX, viewStartY;
    int unitSizeX, unitSizeY;
    GetViewStart(& viewStartX, & viewStartY);
    GetScrollPixelsPerUnit(& unitSizeX, & unitSizeY);

    wxSize sz = GetClientSize();

    if (unitSizeX > 0)
        viewStartX *= unitSizeX;
    if (unitSizeY > 0)
        viewStartY *= unitSizeY;

    rect.x = viewStartX;
    rect.y = viewStartY;
    rect.width = sz.x;
    rect.height = sz.y;
}

void wxPinboardCtrl::ResetColours()
{
    wxPinboardData* data = GetData();
    const wxPinboardVisualProperties& prop = data ? data->GetVisualProperties() : GetDefaultVisualProperties();
    
    wxColour col(prop.m_backgroundColour);
#ifdef __WXGTK__
    if (!prop.GetBackgroundStyle().IsEmpty() &&
        prop.GetBackgroundBitmap().Ok())
        SetBackgroundColour(wxColour());
    else
#endif
        SetBackgroundColour(col);
}

// Find the largest area demanded by the content
wxRect wxPinboardCtrl::FindContentRect()
{
    wxRect rect;

    if (!GetData())
        return rect;

    wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

        if (shape->IsShown())
        {        
            wxRect shapeRect = shape->GetRect(GetData());
            rect = rect.Union(shapeRect);
        }
        
        node = node->GetNext();
    }

    if (IsEditing())
    {
        // We have to unscale the in-place editor rectangle because
        // we edit using the unscaled size
        wxRect r = GetUnscaledRect(GetEditInPlaceCtrl()->GetRect());
        rect = rect.Union(r);
    }

    int margin = 4;

    rect.width += margin;
    rect.height += margin;

    return rect;
}

// Reset the scrollbars according to the window
// contents
void wxPinboardCtrl::CalculateScrollbars(int pixelsPerUnit)
{
    if (!GetScrollable())
        return;

    wxPinboardData* data = GetData();

    EnableScrolling(true, true);
    if (!data)
    {
        SetScrollbars(0, 0, 0, 0);
        return;
    }

    wxPoint currentPixelPos = GetCurrentPixelScrollPosition();

    wxRect rect = FindContentRect();

    int pixelsH = GetScaleFactor() * rect.GetRight();
    int pixelsV = GetScaleFactor() * rect.GetBottom();

#if 0
    // On the Mac, we need to always have scrollbars,
    // to allow space for the gripper.
#ifdef __WXMAC__
    wxSize sz = GetSize();
    if (pixelsV < sz.y)
        pixelsV = sz.y;
    if (pixelsH < sz.x)
        pixelsH = sz.x;
#endif
#endif

    int unitsH = (int) ((pixelsH / (float) pixelsPerUnit) + 0.5);
    int unitsV = (int) ((pixelsV / (float) pixelsPerUnit) + 0.5);

    int existingH, existingV;
    GetVirtualSize(& existingH, & existingV);
    if (existingH != unitsH || existingV != unitsV)
    {
        int posX = currentPixelPos.x/pixelsPerUnit;
        int posY = currentPixelPos.y/pixelsPerUnit;

        SetScrollbars(pixelsPerUnit, pixelsPerUnit,
            unitsH, unitsV,
            posX, posY);
    }
}

// Ensure this shape is visible, by scrolling if necessary
void wxPinboardCtrl::EnsureVisible(wxPinboardShape* shape)
{
    if (!GetScrollable())
        return;

    wxPinboardData* data = GetData();
    if (!data)
        return;

    int pixelsPerUnitX, pixelsPerUnitY;
    GetScrollPixelsPerUnit(& pixelsPerUnitX, & pixelsPerUnitY);

    int posX, posY;
    int vSizeX, vSizeY;
    GetViewStart(& posX, & posY);
    GetVirtualSize(& vSizeX, & vSizeY);
    wxSize clientSize = GetClientSize();
    if (clientSize.x == vSizeX && clientSize.y == vSizeY)
        return; // No scrollbars

    if (pixelsPerUnitX > 0)
    {
        posX *= pixelsPerUnitX;
        // vSizeX *= pixelsPerUnitX;
    }
    if (pixelsPerUnitY > 0)
    {
        posY *= pixelsPerUnitY;
        // vSizeY *= pixelsPerUnitY; // wrong!
    }

    wxRect transformedClientRect(wxPoint(posX, posY), clientSize);

    wxRect shapeRect = GetScaledRect(shape->GetRect(data));

    // Adjust for origin if we're e.g. centering a page on the window
    shapeRect.x += GetOrigin().x;
    shapeRect.y += GetOrigin().y;

    bool needHorizScroll = false;
    bool needVertScroll = false;
    int newStartPixelX = posX;
    int newStartPixelY = posY;

    // Need to determine which orientation(s)
    // need scrolling
    if (shapeRect.x < transformedClientRect.x || shapeRect.GetRight() > transformedClientRect.GetRight())
        needHorizScroll = true;
    if (shapeRect.y < transformedClientRect.y || shapeRect.GetBottom() > transformedClientRect.GetBottom())
        needVertScroll = true;

    if (needHorizScroll)
    {
        newStartPixelX = wxMin((vSizeX - clientSize.x), shapeRect.x);
    }
    if (needVertScroll)
    {
        newStartPixelY = wxMin((vSizeY - clientSize.y), shapeRect.y);
    }
    if (needHorizScroll || needVertScroll)
    {
        SetScrollbars(pixelsPerUnitX, pixelsPerUnitY,
            vSizeX/pixelsPerUnitX, vSizeY/pixelsPerUnitY,
            (int) ((newStartPixelX / (float) pixelsPerUnitX) + 0.5),
            (int) ((newStartPixelY / (float) pixelsPerUnitY) + 0.5));
    }
}

// Goto the required pixel position
void wxPinboardCtrl::ScrollToPos(const wxPoint& pos)
{
    int pixelsPerUnitX, pixelsPerUnitY;
    GetScrollPixelsPerUnit(& pixelsPerUnitX, & pixelsPerUnitY);

    int posX, posY;
    int vSizeX, vSizeY;
    GetViewStart(& posX, & posY);
    GetVirtualSize(& vSizeX, & vSizeY);

    wxPoint scrollToUnits;

    if (pixelsPerUnitX > 0)
        scrollToUnits.x = pos.x/pixelsPerUnitX;
    else
        scrollToUnits.x = 0;

    if (pixelsPerUnitY > 0)
        scrollToUnits.y = pos.y/pixelsPerUnitY;
    else
        scrollToUnits.y = 0;

    Scroll(scrollToUnits.x, scrollToUnits.y);
}

// Deselect currently-selected shapes, redrawing if
// dc is non-NULL
void wxPinboardCtrl::DeselectAll(wxPinboardShape* exceptThis)
{
    wxPinboardData* data = GetData();
    if (data)
        data->CheckSelectionValid();

    wxList::compatibility_iterator node = data->GetSelections().GetFirst();
    while (node)
    {
        wxList::compatibility_iterator next = node->GetNext();
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        if (shape != exceptThis)
        {
            data->SelectShape(shape, false);
            shape->Refresh(GetData());
        }

        node = next;
    }

    // RefreshCtrl();
}

void wxPinboardCtrl::SelectAll()
{
    if (!m_data)
        return;

    wxList::compatibility_iterator node = m_data->GetShapes().GetShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        
        if (shape->IsShown())
            m_data->SelectShape(shape, true);

        node = node->GetNext();
    }

    RefreshCtrl();
}


// Send a shape to the back
bool wxPinboardCtrl::SendToBack(wxPinboardShape* shape, bool refresh)
{
    wxList::compatibility_iterator node = m_data->GetShapes().GetShapes().Find(shape);
    if (node)
    {
        if (node->GetPrevious() != NULL)
        {
            m_data->GetShapes().GetShapes().DeleteNode(node);
            m_data->GetShapes().GetShapes().Insert(shape);
            
            if (refresh)
                shape->Refresh(m_data);
        }
    }

    return true;
}

// Bring a shape to the front
bool wxPinboardCtrl::BringToFront(wxPinboardShape* shape, bool refresh)
{
    wxList::compatibility_iterator node = m_data->GetShapes().GetShapes().Find(shape);
    if (node)
    {
        if (node->GetNext() != NULL)
        {
            m_data->GetShapes().GetShapes().DeleteNode(node);
            m_data->GetShapes().GetShapes().Append(shape);
            
            if (refresh)
                shape->Refresh(m_data);
        }
    }

    return true;
}

// Start editing in place
bool wxPinboardCtrl::StartEditing(wxPinboardShape* shape)
{
    HideTip();
    FinishAllEditing();

    if (GetAutoBringToFront())
        BringToFront(shape);
    SetShapeFocus(shape);
    // Don't know why we selected the shape during editing.
    //m_data->SelectShape(shape, true);

    bool success = shape->StartEditing(this, m_data);
    CalculateScrollbars();
    return success;
}

// Finish editing in place
bool wxPinboardCtrl::FinishEditing(wxPinboardShape* shape, bool cancelEdit)
{
    bool success = shape->FinishEditing(this, m_data, cancelEdit);
    m_originalFocusShape = NULL;
    CalculateScrollbars();
    return success;
}

// Save edits during edit-in-place, if we're editing.
bool wxPinboardCtrl::SaveDuringEditing()
{
    if (GetEditedShape())
        GetEditedShape()->SaveDuringEditing(this, m_data);
    return true;
}

// Start editing caption
bool wxPinboardCtrl::StartEditingCaption(wxPinboardShape* shape)
{
    HideTip();

    if (IsReadOnly())
        return false;

    m_editingCaption = true;

    return shape->StartEditingCaption(this, m_data);
}

// Finish editing caption
bool wxPinboardCtrl::FinishEditingCaption(wxPinboardShape* shape, bool cancelEdit)
{
    if (m_editingCaption)
    {
        shape->FinishEditingCaption(this, m_data, cancelEdit);

        m_editingCaption = false;
    }
    return true;
}


// Finish any editing in place
bool wxPinboardCtrl::FinishAllEditing()
{
    if (IsEditingCaption() && m_captionEditCtrl->GetShape())
        FinishEditingCaption(m_captionEditCtrl->GetShape(), false);

    if (IsEditing() && GetEditedShape())
        return FinishEditing(GetEditedShape());
    else
        return false;
}

// Set the new focus
void wxPinboardCtrl::SetShapeFocus(wxPinboardShape* shape)
{
    if (!GetData())
        return;

    wxPinboardData* data = GetData();
    wxPinboardShape* oldFocus = data->GetShapeFocus();

    m_originalFocusShape = oldFocus;

    if (oldFocus == shape)
        return;

    data->SetShapeFocus(shape);
    data->SetFlashState(false);

#ifdef __WXDEBUG__
    if (oldFocus)
    {
        wxASSERT(data->GetShapes().GetShapes().Member(oldFocus));
    }
#endif

    if (oldFocus)
    {
        // Check that this is actually a member of the shapes, to avoid
        // a crash
        if (data->GetShapes().GetShapes().Member(oldFocus))
            oldFocus->Refresh(GetData());
    }
    if (shape)
        shape->Refresh(GetData());
}

// Navigate via keyboard
void wxPinboardCtrl::KeyboardNavigate(int direction)
{
    if (!GetData())
        return;
}

// Go to the start or end of the view
void wxPinboardCtrl::GoHomeOrEnd(bool goHome)
{
    if (!GetScrollable())
        return;

    int pixelsPerUnitX, pixelsPerUnitY;
    GetScrollPixelsPerUnit(& pixelsPerUnitX, & pixelsPerUnitY);

    int posX, posY;
    int vSizeX, vSizeY;
    GetViewStart(& posX, & posY);
    GetVirtualSize(& vSizeX, & vSizeY);

    if (pixelsPerUnitX > 0)
    {
        posX *= pixelsPerUnitX;
        vSizeX *= pixelsPerUnitX;
    }
    if (pixelsPerUnitY > 0)
    {
        posY *= pixelsPerUnitY;
        vSizeY *= pixelsPerUnitY;
    }

    wxSize clientSize = GetClientSize();

    int newStartPixelX = 0;
    int newStartPixelY = 0;

    if (!goHome)
    {
        newStartPixelX = (vSizeX - clientSize.x);
    }

    SetScrollbars(pixelsPerUnitX, pixelsPerUnitY,
            vSizeX/pixelsPerUnitX, vSizeY/pixelsPerUnitY,
            (int) ((newStartPixelX / (float) pixelsPerUnitX) + 0.5),
            (int) ((newStartPixelY / (float) pixelsPerUnitY) + 0.5));
}

// Autoscroll
void wxPinboardCtrl::StartStopAutoScrollIfNecessary(const wxPoint& mousePos)
{
    if (!GetScrollable())
        return;

    int oldScrollState = m_autoScrollState;
    // Sets the state implicitly
    if (NeedsAutoScroll(m_autoScrollState, mousePos))
    {
        if (oldScrollState != m_autoScrollState)
            m_lastAutoscrolled = wxGetLocalTimeMillis();
    }
}

bool wxPinboardCtrl::NeedsAutoScroll(int& direction, const wxPoint& mousePos)
{
    wxSize sz = GetClientSize();
    if (mousePos.x > sz.x)
    {
        direction = wxPINBOARD_AUTOSCROLL_RIGHT;
        return true;
    }
    else if (mousePos.x < 0)
    {
        direction = wxPINBOARD_AUTOSCROLL_LEFT;
        return true;
    }
    else if (mousePos.y < 0)
    {
        direction = wxPINBOARD_AUTOSCROLL_UP;
        return true;
    }
    else if (mousePos.y > sz.y)
    {
        direction = wxPINBOARD_AUTOSCROLL_DOWN;
        return true;
    }
    
    direction = wxPINBOARD_AUTOSCROLL_NONE;
    return false;
}

void wxPinboardCtrl::DoAutoscrollStep(int direction)
{
    if (direction == wxPINBOARD_AUTOSCROLL_NONE)
        return;

    // TODO: make settable
    int msInterval = 100;
    wxLongLong now = wxGetLocalTimeMillis();
    wxLongLong future = m_lastAutoscrolled + msInterval;
    if (future > now)
        return;

    m_lastAutoscrolled = now;

    // TODO: make settable
    int pixelsToScroll = 40;

    int pixelsPerUnitX, pixelsPerUnitY;
    GetScrollPixelsPerUnit(& pixelsPerUnitX, & pixelsPerUnitY);

    int posX, posY;
    int vSizeX, vSizeY;
    GetViewStart(& posX, & posY);
    GetVirtualSize(& vSizeX, & vSizeY);

    if (pixelsPerUnitX > 0)
    {
        posX *= pixelsPerUnitX;
        vSizeX *= pixelsPerUnitX;
    }
    if (pixelsPerUnitY > 0)
    {
        posY *= pixelsPerUnitY;
        vSizeY *= pixelsPerUnitY;
    }

    wxSize clientSize = GetClientSize();

    int newStartPixelX = posX;
    int newStartPixelY = posY;

    if (direction == wxPINBOARD_AUTOSCROLL_LEFT)
        newStartPixelX = wxMax(0, wxMin((vSizeX - clientSize.x), posX - pixelsToScroll));
    else if (direction == wxPINBOARD_AUTOSCROLL_RIGHT)
        newStartPixelX = wxMin((vSizeX - clientSize.x), posX + pixelsToScroll);
    else if (direction == wxPINBOARD_AUTOSCROLL_UP)
        newStartPixelY = wxMax(0, wxMin((vSizeY - clientSize.y), posY - pixelsToScroll));
    else if (direction == wxPINBOARD_AUTOSCROLL_DOWN)
        newStartPixelY = wxMin((vSizeY - clientSize.y), posY + pixelsToScroll);

    if (newStartPixelX == posX && newStartPixelY == posY)
        return;

    if (m_dragImage)
        m_dragImage->Hide();

    Scroll(newStartPixelX * pixelsPerUnitX, newStartPixelY * pixelsPerUnitY);
    Update();

    if (m_dragImage)
        m_dragImage->Show();
}

// Returns the current scroll position
wxPoint wxPinboardCtrl::GetCurrentPixelScrollPosition() const
{
    int pixelsPerUnitX, pixelsPerUnitY;
    GetScrollPixelsPerUnit(& pixelsPerUnitX, & pixelsPerUnitY);
    
    int posX, posY;
    GetViewStart(& posX, & posY);

    wxPoint pt(pixelsPerUnitX*posX, pixelsPerUnitY*posY);
    return pt;
}

void wxPinboardCtrl::SetBackgroundContextMenu(wxMenu* menu)
{
    if (m_backgroundContextMenu)
        delete m_backgroundContextMenu;
    m_backgroundContextMenu = menu;
}

void wxPinboardCtrl::SetShapeContextMenu(wxMenu* menu)
{
    if (m_shapeContextMenu)
        delete m_shapeContextMenu;
    m_shapeContextMenu = menu;
}

void wxPinboardCtrl::OnContextMenu(wxContextMenuEvent& event)
{
    wxPoint pt = event.GetPosition();
    if (pt == wxDefaultPosition)
        pt = wxGetMousePosition();

    pt = pt - GetOrigin();

    wxPoint pos = ScreenToClient(pt);
    wxPoint viewStart = GetCurrentPixelScrollPosition();
    wxPoint logicalPos = pos + viewStart;

    if (GetScaleFactor() != 1.0)
    {
        logicalPos.x = (int) (double(logicalPos.x) / GetScaleFactor());
        logicalPos.y = (int) (double(logicalPos.y) / GetScaleFactor());
    }

    m_clickedShape = FindShape(logicalPos);

    if (m_clickedShape)
    {
        // Try custom menu
        if (m_clickedShape->ShowContextMenu(event, pos, this))
        {
            m_clickedShape = NULL;
            return;
        }

        if (m_shapeContextMenu)
        {
            SetMenuPosition(pos);
            
            PopupMenu(m_shapeContextMenu);
            m_clickedShape = NULL;
            
            SetMenuPosition(wxPoint(-1, -1));

            return;
        }
    }
    else
    {
        if (m_backgroundContextMenu)
        {
            SetMenuPosition(pos);
            
            PopupMenu(m_backgroundContextMenu);
            m_clickedShape = NULL;
            
            SetMenuPosition(wxPoint(-1, -1));

            return;
        }
    }

    event.Skip();
}

// Get a suitable position for a new note
wxPoint wxPinboardCtrl::GetNewNotePosition()
{
    wxPoint viewStart = GetCurrentPixelScrollPosition() - GetOrigin();
    wxPoint pos;
    
    if (GetMenuPosition() != wxPoint(-1, -1))
    {
        pos = GetMenuPosition() + viewStart;
    }
    else
    {
        wxSize sz = GetSize();
        
        if (m_lastNotePosition == wxDefaultPosition)
            m_lastNotePosition = wxPoint(100, 100);
        else
        {
            m_lastNotePosition += wxPoint(100, 10);
            if (m_lastNotePosition.x >= (sz.x - 100))
            {
                m_lastNotePosition.x = 100;
                m_lastNotePosition.y += 100;
            }
            if (m_lastNotePosition.y >= (sz.y - 100))
            {
                m_lastNotePosition.x = 100;
                m_lastNotePosition.y = 100;
            }
            
        }
        pos = m_lastNotePosition + viewStart;
    }
    return pos;
}

// Get the first shape in the list
wxPinboardShape* wxPinboardCtrl::GetFirstShape(const wxList& shapes) const
{
    if (shapes.GetCount() > 0)
        return (wxPinboardShape*) shapes.GetFirst()->GetData();
    else
        return NULL;
}

// Get the edited or dragged shape
wxPinboardShape* wxPinboardCtrl::GetEditedOrDraggedShape() const
{
    if (GetEditedShape())
        return GetEditedShape();
    else
        return GetDraggedShape();
}

// Get a list of shapes that we should process, depending on available selections, clicked shape, and current focus
bool wxPinboardCtrl::GetActiveShapes(wxList& shapes) const
{
    if (!GetData())
        return false;

    shapes.Clear();

    if (GetData()->GetSelections().GetCount() > 0)
    {
        for (wxList::compatibility_iterator node = GetData()->GetSelections().GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            if (!shapes.Member(shape))
                shapes.Append(shape);
        }
    }

    if (GetClickedShape() != NULL && !shapes.Member(GetClickedShape()))
        shapes.Append(GetClickedShape());
    else if (GetShapeFocus() != NULL && !shapes.Member(GetShapeFocus()))
        shapes.Append(GetShapeFocus());
    
    return shapes.GetCount() > 0;
}

void wxPinboardCtrl::ToggleCaption()
{
    if (!GetData())
        return;

    wxList shapes;
    GetActiveShapes(shapes);

    bool toggleGlobal = false;
    if (!GetClickedShape() && !GetShapeFocus() && GetData()->GetSelections().GetCount() != 1)
    {
        SetCaptionState(!GetCaptionState());
        toggleGlobal = true;
    }
    
    for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
        bool newState = !shape->IsCaptionShown();
        if (toggleGlobal)
            newState = GetCaptionState();
        shape->ShowCaption(newState, GetData());
        shape->OnCaptionChanged(this);
    }
    
    if (shapes.GetCount() > 0)
    {
        RefreshCtrl();
    }
}

//  Return true if the caption is toggled on
bool wxPinboardCtrl::UpdateToggleCaption()
{
    if (GetClickedShape())
    {
        return GetClickedShape()->IsCaptionShown();
    }
    else if (GetShapeFocus())
    {
        return GetShapeFocus()->IsCaptionShown();
    }
    else if (GetData() && GetData()->GetSelections().GetCount() == 1)
    {
        wxPinboardShape* shape = (wxPinboardShape*) GetData()->GetSelections().GetFirst()->GetData();
        return shape->IsCaptionShown();
    }
    else
        return GetCaptionState();
}

// NOTE: not currently used, since we instead generally want to change the basic
// font and not just the current set of shapes. See joPinboardView::OnShapeFont.
bool wxPinboardCtrl::ChangeFont()
{
    if (!GetData())
        return false;

    bool setDocumentFont = false;
    
    wxList shapes;
    GetActiveShapes(shapes);
    
    bool changeShapes = shapes.GetCount() > 0;
    
    wxFont font;
    if (shapes.GetCount() == 1)
        font = GetFirstShape(shapes)->GetFont();
    else
    {
        font = GetData()->GetVisualProperties().GetShapeFont();
        setDocumentFont = true;
    }
    
    wxFontData fontData;
    fontData.SetInitialFont(font);
    
    wxFontDialog dialog(wxGetTopLevelParent(this), fontData);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString name =_("Change Font");
        wxPinboardCommand* cmd = NULL;
        if (changeShapes)
            cmd = new wxPinboardCommand(name, GetData());
        
        font = dialog.GetFontData().GetChosenFont();
        
        if (setDocumentFont)
            GetData()->GetVisualProperties().SetShapeFont(font);
        
        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            wxPinboardShape* newShape = shape->MinimalClone();
            newShape->SetFont(font);
            
            cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_CHANGE_PROPERTIES, newShape, shape));
        }
        
        if (cmd)
            GetData()->GetCommandProcessor()->Submit(cmd);

        return true;
    }
    else
        return false;
}

// Change the background colour
bool wxPinboardCtrl::ChangeBackgroundColour()
{
    if (!GetData())
        return false;

    bool setDocumentColour = false;
    
    wxList shapes;
    GetActiveShapes(shapes);
    
    bool changeShapes = shapes.GetCount() > 0;

    wxColour colour;
    if (shapes.GetCount() == 1)
    {
        colour = GetFirstShape(shapes)->GetBackgroundColour();
    }
    else
    {
        colour = GetData()->GetVisualProperties().GetShapeBackgroundColour();
        setDocumentColour = true;
    }
    
    wxColourData colourData;
    colourData.SetColour(colour);
    colourData.SetChooseFull(true);
    
    wxColourDialogEx dialog(wxGetTopLevelParent(this), & colourData);
    
#ifndef __WXMAC__                
    dialog.SetTitle(_("Background Colour"));
#endif
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString name = _("Change Background Colour");
        wxPinboardCommand* cmd = NULL;
        if (changeShapes)
            cmd = new wxPinboardCommand(name, GetData());
        
        colour = dialog.GetColourData().GetColour();
        
        if (setDocumentColour)
            GetData()->GetVisualProperties().SetShapeBackgroundColour(colour);
        
        for (wxList::compatibility_iterator node = shapes.GetFirst(); node; node = node->GetNext())
        {
            wxPinboardShape* shape = (wxPinboardShape*) node->GetData();
            wxPinboardShape* newShape = shape->MinimalClone();
            newShape->SetBackgroundColour(colour);
            
            cmd->AddState(new wxPinboardCommandState(name, wxPINBOARD_CMD_CHANGE_PROPERTIES, newShape, shape));
        }
        
        if (cmd)
            GetData()->GetCommandProcessor()->Submit(cmd);

        return true;
    }
    else
        return false;
}

// Show the tip frame
void wxPinboardCtrl::ShowTip(wxPinboardShape* shape)
{
    wxString toolTip = shape->GetToolTip();
    if (!toolTip.IsEmpty())
    {
        wxPoint pt = shape->GetPosition();
        
        wxRect vrect;
        GetVirtualRect(vrect);
        pt.x -= vrect.x;
        pt.y += vrect.y;
        
        pt = ClientToScreen(pt);
        
        wxRect rect(pt, shape->GetSize());
        
        ShowTip(toolTip, rect);
    }
}

// Show the tip frame
void wxPinboardCtrl::ShowTip(const wxString& tip, const wxRect& rect)
{
    wxWindow* lastFocus = FindFocus();

    if (!m_pinboardToolTipWindow)
    {
        m_pinboardToolTipWindow = new wxPinboardToolTip(this);
    }

    wxString value = MakeTipHTML(tip);

    m_pinboardToolTipWindow->SetTip(value);
    m_pinboardToolTipWindow->MoveToGoodPosition(rect);
    // m_pinboardToolTipWindow->SetSize(rect);
    m_pinboardToolTipWindow->StartShowing();

    if (lastFocus)
        lastFocus->wxWindow::SetFocus();
}

// Hide the tip frame
void wxPinboardCtrl::HideTip()
{
    if (m_timer.IsRunning())
        m_timer.Stop();

    if (m_pinboardToolTipWindow && m_pinboardToolTipWindow->IsShown())
        m_pinboardToolTipWindow->Show(false);
}

// Make tip HTML
wxString wxPinboardCtrl::MakeTipHTML(const wxString& text)
{
    wxString html;
    if (text.Lower().Find(wxT("<body>")) != wxNOT_FOUND)
    {
        wxString value = text;
        DataUtilities::ConvertTextToHTML(value);
        value.Replace(wxT("\n"), wxT("<P>\n"));
        
        html << wxT("<html><body><font size=-1>");
        html << value;
        html << wxT("</font></body></html>");
    }
    else
        html = text;

    return html;
}

/// Is tooltip showing?
bool wxPinboardCtrl::IsToolTipShowing() const
{
    return (m_pinboardToolTipWindow != NULL && m_pinboardToolTipWindow->IsShown());
}

void wxPinboardCtrl::OnTipTimer(wxTimerEvent& event)
{
    wxPinboardShape* shape = FindShape(m_lastPos);
    if (shape && (shape == m_toolTipShape))
    {
        ShowTip(shape);
    }
}

void wxPinboardCtrl::OnSetFocus(wxFocusEvent& event)
{
    event.Skip();
}

void wxPinboardCtrl::OnKillFocus(wxFocusEvent& event)
{
    HideTip();

    event.Skip();
}

// Properties
void wxPinboardCtrl::OnShapeProperties(wxCommandEvent& event)
{
    wxPinboardShape* shape = GetClickedShape();
    if (!shape && GetData() && GetData()->GetShapeFocus())
        shape = GetData()->GetShapeFocus();

    if (shape && shape->CanEditProperties())
        shape->EditProperties(this, wxGetTopLevelParent(this));
}

void wxPinboardCtrl::OnUpdateShapeProperties(wxUpdateUIEvent& event)
{
    wxPinboardShape* shape = GetClickedShape();
    if (!shape && GetData() && GetData()->GetShapeFocus())
        shape = GetData()->GetShapeFocus();

    event.Enable(shape != NULL && shape->CanEditProperties());
}

/// Slideshow controls
void wxPinboardCtrl::OnImageSlideshow(wxCommandEvent& event)
{
    wxImagePinboardShape* shape = wxDynamicCast(GetClickedShape(), wxImagePinboardShape);
    if (!shape && GetData() && GetData()->GetShapeFocus())
        shape = wxDynamicCast(GetData()->GetShapeFocus(), wxImagePinboardShape);

    if (shape)
    {
        if (!shape->GetSlideshowActive())
            shape->StartSlideshow();
        else
            shape->EndSlideshow();
    }
}

void wxPinboardCtrl::OnUpdateImageSlideshow(wxUpdateUIEvent& event)
{
    wxImagePinboardShape* shape = wxDynamicCast(GetClickedShape(), wxImagePinboardShape);
    if (!shape && GetData() && GetData()->GetShapeFocus())
        shape = wxDynamicCast(GetData()->GetShapeFocus(), wxImagePinboardShape);

    event.Enable(shape && (shape->GetBrowseMode() & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER));
    event.Check(shape->GetSlideshowActive());
}

/// Deactivate any timers etc.
void wxPinboardCtrl::DeactivateObjects()
{
    if (!GetData())
        return;

    for (wxList::compatibility_iterator node = GetData()->GetShapes().GetShapes().GetFirst(); node; node = node->GetNext())
    {
        wxPinboardShape* shape = wxDynamicCast(node->GetData(), wxPinboardShape);
        if (shape)
        {
            shape->MakeActive(false, this);
        }
    }
}

/*
 * Drop target so we can drop files on the shortcut.
 */

class wxPinboardFileDropTarget: public wxFileDropTarget
{
public:
    wxPinboardFileDropTarget(wxPinboardCtrl* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    wxPinboardCtrl*m_pOwner;
};

bool wxPinboardFileDropTarget::OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames)
{
    return m_pOwner->OnDropFiles(x, y, filenames);
}

// Install file drop target
void wxPinboardCtrl::InstallFileDropTarget()
{
    SetDropTarget(new wxPinboardFileDropTarget(this));
}

// Respond to file dropping
bool wxPinboardCtrl::OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames)
{
    //wxSize clientSize(GetClientSize());
    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxString filename = filenames[i];

        wxString ext = FileUtilities::GetExtension(filename);

#ifdef __WXMSW__
        if (ext.Lower() == wxT("lnk"))
        {
            filename = FileUtilities::GetShortcutTarget(filename);
        }
#endif
        if (!filename.IsEmpty() && wxFileExists(filename))
        {
            int offset = HiDPI::Scale(50, this);
            if ((x + offset) > GetClientSize().x)
                x = offset;
            if ((y + offset) > GetClientSize().y)
                y = offset;
            if (wxImageBlock::DetermineImageType(filename) != -1)
            {
                // Image
                SetMenuPosition(wxPoint(x, y));
                wxImagePinboardShape* imageShape = new wxImagePinboardShape;
                if (!wxImagePinboardShape::InsertPicture(imageShape, filename, GetData(), this))
                    delete imageShape;
            }
#if 0
            else
            {
                // Shortcut
                wxString fullPath = filename;
                wxString filenameOnly = wxFileNameFromPath(fullPath);
                
                joTool tool;
                tool.m_location = fullPath;
                tool.m_title = filenameOnly;
                
                wxIconPinboardShape* shape = wxGetApp().GetToolsDB().CreateShapeForTool(tool);
                shape->SetPosition(wxPoint(x,y));
                shape->SetAlignment(wxPINBOARD_ALIGN_NONE);
                
                wxPinboardCommand* cmd = new wxPinboardCommand(_("New Shortcut"), GetData());
                cmd->AddState(new wxPinboardCommandState(wxPINBOARD_CMD_NEW_SHAPE, shape, NULL));
                GetData()->GetCommandProcessor()->Submit(cmd);
                
                shape->InitialLayout(this);
                shape->Refresh(GetData());
            }
#endif

            x += offset;
            y += offset;
        }
    }
    return true;
}

// Get an unscaled point
wxPoint wxPinboardCtrl::GetUnscaledPoint(const wxPoint& pt) const
{
    if (GetScaleFactor() == 1.0)
        return pt;
    else
        return wxPoint((int) (0.5 + double(pt.x) / GetScaleFactor()), (int) (0.5 + double(pt.y) / GetScaleFactor()));
}

// Get a scaled point
wxPoint wxPinboardCtrl::GetScaledPoint(const wxPoint& pt) const
{
    if (GetScaleFactor() == 1.0)
        return pt;
    else
        return wxPoint((int) (0.5 + double(pt.x) * GetScaleFactor()), (int) (0.5 + double(pt.y) * GetScaleFactor()));
}

// Get an unscaled size
wxSize wxPinboardCtrl::GetUnscaledSize(const wxSize& sz) const
{
    if (GetScaleFactor() == 1.0)
        return sz;
    else
        return wxSize((int) (0.5 + double(sz.x) / GetScaleFactor()), (int) (0.5 + double(sz.y) / GetScaleFactor()));
}

// Get a scaled size
wxSize wxPinboardCtrl::GetScaledSize(const wxSize& sz) const
{
    if (GetScaleFactor() == 1.0)
        return sz;
    else
        return wxSize((int) (0.5 + double(sz.x) * GetScaleFactor()), (int) (0.5 + double(sz.y) * GetScaleFactor()));
}

// Get an unscaled rect
wxRect wxPinboardCtrl::GetUnscaledRect(const wxRect& rect) const
{
    if (GetScaleFactor() == 1.0)
        return rect;
    else
        return wxRect((int) (0.5 + double(rect.x) / GetScaleFactor()), (int) (0.5 + double(rect.y) / GetScaleFactor()),
                      (int) (0.5 + double(rect.width) / GetScaleFactor()), (int) (0.5 + double(rect.height) / GetScaleFactor()));
}

// Get a scaled rect
wxRect wxPinboardCtrl::GetScaledRect(const wxRect& rect) const
{
    if (GetScaleFactor() == 1.0)
        return rect;
    else
        return wxRect((int) (0.5 + double(rect.x) * GetScaleFactor()), (int) (0.5 + double(rect.y) * GetScaleFactor()),
                      (int) (0.5 + double(rect.width) * GetScaleFactor()), (int) (0.5 + double(rect.height) * GetScaleFactor()));
}

/// Collapse undo/redo commands
bool wxPinboardCtrl::BeginBatchUndo(const wxString& cmdName)
{
    if (m_batchedCommandDepth == 0)
    {
        wxASSERT(m_batchedCommand == NULL);
        if (m_batchedCommand)
        {
            GetData()->GetCommandProcessor()->Store(m_batchedCommand);
        }
        m_batchedCommand = new wxPinboardCommand(cmdName, GetData());
    }

    m_batchedCommandDepth ++;

    return true;
}

/// Collapse undo/redo commands
bool wxPinboardCtrl::EndBatchUndo()
{
    m_batchedCommandDepth --;

    wxASSERT(m_batchedCommandDepth >= 0);
    wxASSERT(m_batchedCommand != NULL);

    if (m_batchedCommandDepth == 0)
    {
        GetData()->GetCommandProcessor()->Store(m_batchedCommand);
        m_batchedCommand = NULL;
    }

    return true;
}

// Create a command state object
wxPinboardCommandState* wxPinboardCtrl::CreateCommandState() const
{
    return new wxPinboardCommandState;
}

/// Submit immediately, or delay according to whether collapsing is on
bool wxPinboardCtrl::SubmitAction(wxPinboardCommandState* action)
{
    if (BatchingUndo() && m_batchedCommand)
    {
        wxPinboardCommand* cmd = new wxPinboardCommand(action->GetName(), GetData());
        cmd->AddState(action);
        cmd->Do();
        cmd->GetStates().Clear();
        delete cmd;

        m_batchedCommand->AddState(action);
    }
    else
    {
        wxPinboardCommand* cmd = new wxPinboardCommand(action->GetName(), GetData());
        cmd->AddState(action);

        // Only store it if we're not suppressing undo.
        return GetData()->GetCommandProcessor()->Submit(cmd);
    }

    return true;
}

/*!
 * Floating 'tooltip' window
 */

#if wxUSE_POPUPWIN
IMPLEMENT_CLASS(wxPinboardToolTip, wxPopupWindow)
#else
IMPLEMENT_CLASS(wxPinboardToolTip, wxFrame)
#endif

#if wxUSE_POPUPWIN
BEGIN_EVENT_TABLE(wxPinboardToolTip, wxPopupWindow)
#else
BEGIN_EVENT_TABLE(wxPinboardToolTip, wxFrame)
#endif
    EVT_CLOSE(wxPinboardToolTip::OnCloseWindow)
    EVT_TIMER(wxID_ANY, wxPinboardToolTip::OnTimeout)
END_EVENT_TABLE()

wxPinboardToolTip::wxPinboardToolTip(wxPinboardCtrl* window)
{
    m_htmlWindow = NULL;
    m_pinboardWindow = window;
    m_htmlWidth = HiDPI::Scale(150, window);
    m_margin = HiDPI::Scale(10, window);
    m_showDuration = 5000; // 5 seconds
    m_timer.SetOwner(this);

    // Must be stay on top of frame, because we set the focus back to the old window
    // and that would hide the tip window.
    // Check that wxFRAME_FLOAT_ON_PARENT works on other platforms.

#if wxUSE_POPUPWIN
    Create(wxGetTopLevelParent(m_pinboardWindow), wxSIMPLE_BORDER);
#else
    // long windowStyle = wxFRAME_NO_TASKBAR|wxSTAY_ON_TOP;
    long windowStyle = wxFRAME_NO_TASKBAR|wxFRAME_FLOAT_ON_PARENT;
#if defined(__WXMAC__)
    windowStyle |= wxFRAME_TOOL_WINDOW;
#endif
    Create(wxGetTopLevelParent(m_pinboardWindow), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, windowStyle);
#endif

    m_htmlWindow = new wxHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(m_htmlWidth, HiDPI::Scale(100, window)), wxHW_SCROLLBAR_NEVER|wxNO_BORDER);
    m_htmlWindow->SetBorders(HiDPI::Scale(4, window));

#if defined(__WXGTK20__)
    int fontSize = 11;
    m_htmlWindow->SetStandardFonts(fontSize);
#endif
}

wxPinboardToolTip::~wxPinboardToolTip()
{
    if (m_pinboardWindow)
        m_pinboardWindow->SetToolTipWindow(NULL);
    if (m_timer.IsRunning())
        m_timer.Stop();
}

void wxPinboardToolTip::OnTimeout(wxTimerEvent& event)
{
    if (IsShown())
    {
        Hide();
    }
}

// Use this to start showing the tip
void wxPinboardToolTip::StartShowing()
{
    if (m_timer.IsRunning())
        m_timer.Stop();
    m_timer.Start(m_showDuration, true /* oneShot */);
    Show(true);
}

void wxPinboardToolTip::OnCloseWindow(wxCloseEvent& event)
{
    m_pinboardWindow->SetToolTipWindow(NULL);
    Destroy();
}

void wxPinboardToolTip::SetTip(const wxString& tip)
{
    m_htmlWindow->SetPage(tip);

    m_htmlWindow->SetSize(m_htmlWidth, HiDPI::Scale(100, m_htmlWindow));

    wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());

    if (actualSize.x <= m_htmlWidth)
        actualSize.x = m_htmlWindow->GetSize().x;
    actualSize.y += HiDPI::Scale(5, m_htmlWindow);

    m_htmlWindow->SetSize(actualSize);
    m_htmlWindow->SetInitialSize(actualSize);
    SetClientSize(m_htmlWindow->GetSize());
}

// Move the tip to a suitable position relative to the object whose size
// is defined by rect
void wxPinboardToolTip::MoveToGoodPosition(const wxRect& rect)
{
    // Make sure the window doesn't go off the bottom or right of the screen
    // int displayIdx = wxDisplay::GetFromWindow(m_pinboardWindow);

    wxRect currentRect = GetRect();

    wxPoint windowPosition(m_pinboardWindow->GetParent()->ClientToScreen(m_pinboardWindow->GetPosition()));

    wxRect clientArea(windowPosition, m_pinboardWindow->GetSize());

#if 0    
    if (displayIdx != wxNOT_FOUND)
    {
        wxDisplay display(displayIdx);
        clientArea = display.GetClientArea();
    }
    else
    {
        clientArea = wxRect(wxPoint(0, 0), wxGetDisplaySize());
    }
#endif

    if ((rect.GetRight() + currentRect.GetWidth() + m_margin) > clientArea.GetRight())
    {
        // Show to the left of the object
        currentRect.SetPosition(wxPoint(rect.GetX() - currentRect.GetWidth() - m_margin, rect.GetY()));
    }
    else
    {
        // Show to the right of the object
        currentRect.SetPosition(wxPoint(rect.GetRight() + m_margin, rect.GetY()));
    }

    // Now make sure it doesn't go off the display

    if (currentRect.GetBottom() > clientArea.GetBottom())
        currentRect.SetTop(clientArea.GetBottom() - currentRect.GetHeight());
    if (currentRect.GetRight() > clientArea.GetRight())
        currentRect.SetLeft(clientArea.GetRight() - currentRect.GetWidth());
    
    SetPosition(currentRect.GetPosition());
}

/*
 * A specialized drag image class that draws the pieces when necessary
 */

wxPinboardCtrlDragImage::wxPinboardCtrlDragImage(wxPinboardCtrl* window):
    wxGenericDragImage()
{
    m_pinboardCtrl = window;
}

// Overridden functions
bool wxPinboardCtrlDragImage::DoDrawImage(wxDC& dc, const wxPoint& pt) const
{
    wxPinboardData* data = m_pinboardCtrl->GetData();
    int dx = - m_pinboardCtrl->GetDragRect().x + pt.x;
    int dy = - m_pinboardCtrl->GetDragRect().y + pt.y;

    wxList::compatibility_iterator node = m_pinboardCtrl->GetDraggedShapes().GetFirst();
    while (node)
    {
        wxPinboardShape* shape = (wxPinboardShape*) node->GetData();

        bool shown = shape->IsShown();
        shape->Show(true);

        wxPoint newPos = shape->GetPosition() + wxPoint(dx, dy) ;

        int flags = 0;
        if (shape == data->GetShapeFocus())
            flags |= wxPINBOARD_DRAW_FOCUSED;
        if (shape->IsSelected())
            flags |= wxPINBOARD_DRAW_SELECTED;

        shape->Draw(dc, data, flags, & newPos);
        shape->Show(shown);

        node = node->GetNext();
    }

    return true;
}

wxRect wxPinboardCtrlDragImage::GetImageRect(const wxPoint& pt) const
{
    return wxRect(pt.x, pt.y,
        m_pinboardCtrl->GetDragRect().GetWidth(), m_pinboardCtrl->GetDragRect().GetHeight());
}
