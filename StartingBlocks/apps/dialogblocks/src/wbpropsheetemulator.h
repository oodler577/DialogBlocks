///////////////////////////////////////////////////////////////////////////////
// Name:        wbpropsheetemulator.h
// Purpose:     Emulation of wxPropertySheetDialog for the purposes of DialogBlocks
// Author:      Julian Smart
// Created:     2006-02-22
// RCS-ID:      $Id: wbpropsheetemulator.h,v 1.3 2007/10/09 14:03:44 anthemion Exp $
// Copyright:   (c) Julian Smart, 2006
// Licence:
///////////////////////////////////////////////////////////////////////////////

#ifndef __WBPROPSHEETEMULATOR_H_
#define __WBPROPSHEETEMULATOR_H_

// For wbDialogPanel
#include "wx/bookctrl.h"

#include "wbdocview.h"

/*
 * wbPropertySheetEmulator emulates a wxPropertySheetDialog
 */

#if wbUSE_NONSCROLLING_PANEL
class wbPropertySheetEmulator : public wbNonscrollingDialogPanel
#else
class wbPropertySheetEmulator : public wbDialogPanel
#endif
{
public:
    wbPropertySheetEmulator() { Init(); }

    wbPropertySheetEmulator(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0, long sheetStyle = 0);

    bool Create(wxWindow* parent, wxWindowID id = -1, const wxString& title = wxEmptyString,
                const wxPoint& pt = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                long style = 0);

    /// Resizes the elements of the frame.
    void OnSize(wxSizeEvent& event);

    /// Does the resize
    void DoResize();

//// Accessors

    // Set and get the notebook
    void SetBookCtrl(wxBookCtrlBase* book) { m_bookCtrl = book; }
    wxBookCtrlBase* GetBookCtrl() const { return m_bookCtrl; }

    // Set and get the inner sizer
    void SetInnerSize(wxSizer* sizer) { m_innerSizer = sizer; }
    wxSizer* GetInnerSizer() const { return m_innerSizer ; }

    // Sheet style
    void SetSheetStyle(int style) { m_sheetStyle = style; }
    int GetSheetStyle() const { return m_sheetStyle; }

/// Operations

    // Creates the buttons (none on PocketPC)
    virtual void CreateButtons(int flags = wxOK|wxCANCEL);

    // Lay out the dialog, to be called after pages have been created
    virtual void LayoutDialog();

/// Implementation

    // Creates the book control. If you want to use a different kind of
    // control, override.
    virtual wxBookCtrlBase* CreateBookCtrl();

    // Adds the book control to the inner sizer.
    virtual void AddBookCtrl(wxSizer* sizer);

    // Adds standard dialogs (from wxDialogBase)
    wxStdDialogButtonSizer *CreateStdDialogButtonSizer( long flags );

private:
    void Init();

protected:
    wxBookCtrlBase* m_bookCtrl;
    wxSizer*        m_innerSizer; // sizer for extra space
    int             m_sheetStyle;

private:
    DECLARE_CLASS(wbPropertySheetEmulator)
    DECLARE_EVENT_TABLE()
};

#endif
    // __WBPROPSHEETEMULATOR_H_
