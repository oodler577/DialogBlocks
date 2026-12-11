/////////////////////////////////////////////////////////////////////////////
// Name:        desktop_clock.h
// Purpose:     Desktop clock implementation
// Author:      Julian Smart
// Modified by:
// Created:     2008-05-25
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DESKTOP_CLOCK_H_
#define _DESKTOP_CLOCK_H_

#include "wx/html/htmlwin.h"
#include "wx/docview.h"
#include "wx/timer.h"

#include "desktop/desktopctrl.h"

/*!
 * A clock with background image
 */

class wxClockShape: public wxImagePinboardShape
{
DECLARE_DYNAMIC_CLASS(wxClockShape)
DECLARE_EVENT_TABLE()
 public:

    wxClockShape();
    wxClockShape(const wxClockShape& shape) { Init(); Copy(shape); }
    ~wxClockShape();

// Operations

    void Init();

    virtual wxPinboardShape* Clone() { return new wxClockShape(*this); }

    /// Copy the shape
    void Copy(const wxClockShape& shape);

    /// Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxClockShape&) shape); }

    /// Draw the background
    virtual void DrawBackground(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt = NULL);

    /// Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    /// Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    /// Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    /// Finish editing caption
    virtual bool FinishEditingCaption(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    /// Called when the object is resized.
    virtual void OnSize(const wxSize& sz, bool duringSize);

    /// Recreate bitmap cache
    virtual bool RecreateBitmapCache(bool highQuality = true);

    /// Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Perform initial layout tasks when first displayed
    virtual void InitialLayout(wxPinboardCtrl* ctrl);

    /// Override to make the shape active or inactive, for example when
    /// the shape has a timer and is saved, where it should be dormant
    virtual void MakeActive(bool active, wxPinboardCtrl* ctrl);

    /// Show/edit properties
    virtual bool EditProperties(wxPinboardCtrl* ctrl, wxWindow* parent);

    /// Can we edit properties?
    virtual bool CanEditProperties() { return false; }

    /// Can we move this shape?
    virtual bool CanMove() { return true; }

    /// Can we resize this shape?
    virtual bool CanResize() { return false; }

    /// Get the tooltip
    virtual wxString GetToolTip() const;

    /// Called after properties have been been changed
    virtual void OnPropertiesChanged(wxPinboardCtrl* ctrl);

    /// Create context menu
    virtual wxMenu* CreateContextMenu(wxPinboardCtrl* ctrl);

    /// Draw time
    void OnTimeout(wxTimerEvent& event);

    /// Set size from font
    bool SetSizeFromFont(wxPinboardData* data);

// Event handlers

// Accessors

    const wxSize& GetMaxIconSize() const { return m_maxIconSize; }
    void SetMaxIconSize(const wxSize& size) { m_maxIconSize = size; }

    const wxSize& GetContentSize() const { return m_contentSize; }
    void SetContentSize(const wxSize& size) { m_contentSize = size; }

    /// Get the content string that should be drawn
    wxString GetDisplayString() const;

protected:

    wxTimer     m_timer;
    wxString    m_lastTime;

    wxSize      m_maxIconSize;
    wxSize      m_contentSize;
    wxSize      m_internalMargins;
    wxDateTime::Month m_lastMonth;
};

#endif
    /// _DESKTOP_CLOCK_H_

