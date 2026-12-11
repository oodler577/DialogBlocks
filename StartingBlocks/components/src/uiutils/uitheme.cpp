/////////////////////////////////////////////////////////////////////////////
// Name:        uitheme.h
// Purpose:     wxUITheme class for tweaking the UI appearance
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/notebook.h"
#include "wx/aui/aui.h"

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#include "wx/msw/private.h"
#endif

#if wxCHECK_VERSION(3,0,0)
#include "wx/renderer.h"
#endif

#ifdef __WXMAC__
#if wxCHECK_VERSION(3,0,0)
#include "wx/osx/private.h"
#else
#include "wx/mac/carbon/private.h"
#endif
#endif

// Can't include in application
#if 0
#ifdef __WXGTK__
#include <gtk/gtk.h>
#include "wx/gtk/win_gtk.h"
#endif
#endif

#include "uiutils/uitheme.h"
#include "uiutils/uiutils.h"
#include "imageutils/imageutils.h"

#if wxCHECK_VERSION(3,2,0)
#define GetBitmapFromBundle(bundle, win) bundle.GetBitmapFor(win)
#else
#define GetBitmapFromBundle(bundle, win) bundle
#endif

#if wxCHECK_VERSION(2,9,0)
static wxColor wxAuiStepColour(const wxColor& c, int percent)
{
    return c.ChangeLightness(percent);
}

static wxColor wxAuiLightContrastColour(const wxColour& c)
{
    int amount = 120;

    // if the color is especially dark, then
    // make the contrast even lighter
    if (c.Red() < 128 && c.Green() < 128 && c.Blue() < 128)
        amount = 160;

    return c.ChangeLightness(amount);
}

#else
extern wxColor wxAuiStepColour(const wxColor& c, int percent);
extern wxColor wxAuiLightContrastColour(const wxColour& c);
#endif

WX_DEFINE_EXPORTED_OBJARRAY(wxColourArray)

void wxUITheme::Init()
{
    m_enabled = true;
}

void wxUITheme::Copy(const wxUITheme& theme)
{
    m_ids = theme.m_ids;
    m_colours = theme.m_colours;
    m_enabled = theme.m_enabled;
}

wxColour wxUITheme::GetColour(int idx) const
{
    int index = FindColour(idx);
    if (index == -1  || !IsEnabled())
    {
        if (idx < wxSYS_COLOUR_MAX)
            return wxSystemSettings::GetColour((wxSystemColour) idx);
        return wxColour();
    }
    else
        return m_colours[index];
}

void wxUITheme::SetColour(int idx, const wxColour& colour)
{
    int index = FindColour(idx);
    if (index == -1)
    {
        m_ids.Add(idx);
        m_colours.Add(colour);
    }
    else
    {
        m_colours[index] = colour;
    }
#if 0
    if (idx == wxSYS_COLOUR_3DFACE)
    {
       wxColour captionColour = wxAuiStepColour(colour, 85);
       SetColour(wxSYS_COLOUR_INACTIVECAPTION, captionColour);
    }
#endif
}

bool wxUITheme::SetPanelBackground(wxWindow* win)
{
    if (IsEnabled() && FindColour((int) wxSYS_COLOUR_3DFACE) != wxNOT_FOUND)
    {
        wxColour col = GetColour(wxSYS_COLOUR_3DFACE);
        win->SetBackgroundColour(col);
        return true;
    }
    else
        return false;
}

#if wxCHECK_VERSION(2,9,0)
#define m_base_colour m_baseColour
#define m_base_colour_pen m_baseColourPen
#define m_base_colour_brush m_baseColourBrush
#define m_normal_font m_normalFont
#define m_selected_font m_selectedFont
#define m_measuring_font m_measuringFont
#define m_active_caption_colour m_activeCaptionColour
#define m_active_caption_gradient_colour m_activeCaptionGradientColour
#define m_active_caption_text_colour m_activeCaptionTextColour
#define m_inactive_caption_colour m_inactiveCaptionColour
#define m_inactive_caption_gradient_colour m_inactiveCaptionGradientColour
#define m_inactive_caption_text_colour m_inactiveCaptionTextColour
#define m_sash_brush m_sashBrush
#define m_background_brush m_backgroundBrush
#define m_gripper_brush m_gripperBrush
#define m_border_pen m_borderPen
#define m_gripper_pen1 m_gripperPen1
#define m_gripper_pen2 m_gripperPen2
#define m_gripper_pen3 m_gripperPen3
#define m_gripper_size m_gripperSize
#define m_caption_size m_captionSize
#define m_button_size m_buttonSize
#define m_sash_size m_sashSize
#define m_tab_ctrl_height m_tabCtrlHeight
#define m_active_close_bmp m_activeCloseBmp
#define m_disabled_close_bmp m_disabledCloseBmp
#endif

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), NULL)

#if wxCHECK_VERSION(3,1,0)

#define AUI_ACTIVE_CLOSE_BITMAP m_activeCloseBitmap
#define AUI_INACTIVE_CLOSE_BITMAP m_inactiveCloseBitmap

#define AUI_ACTIVE_RESTORE_BITMAP m_activeRestoreBitmap
#define AUI_INACTIVE_RESTORE_BITMAP m_inactiveRestoreBitmap

#define AUI_ACTIVE_MAXIMIZE_BITMAP m_activeMaximizeBitmap
#define AUI_INACTIVE_MAXIMIZE_BITMAP m_inactiveMaximizeBitmap

#define AUI_ACTIVE_PIN_BITMAP m_activePinBitmap
#define AUI_INACTIVE_PIN_BITMAP m_inactivePinBitmap

#define AUI_ACTIVE_CAPTION_COLOUR m_activeCaptionColour
#define AUI_INACTIVE_CAPTION_COLOUR m_inactiveCaptionColour

// Tab art

#define AUI_TAB_ACTIVE_CLOSE_BITMAP m_activeCloseBmp
#define AUI_TAB_DISABLED_CLOSE_BITMAP m_disabledCloseBmp

#define AUI_TAB_ACTIVE_LEFT_BITMAP m_activeLeftBmp
#define AUI_TAB_DISABLED_LEFT_BITMAP m_disabledLeftBmp

#define AUI_TAB_ACTIVE_RIGHT_BITMAP m_activeRightBmp
#define AUI_TAB_DISABLED_RIGHT_BITMAP m_disabledRightBmp

#define AUI_TAB_ACTIVE_WINDOWLIST_BITMAP m_activeWindowListBmp
#define AUI_TAB_DISABLED_WINDOWLIST_BITMAP m_disabledWindowListBmp

#else

extern wxColour wxAuiStepColour(const wxColour& c, int ialpha);

#define AUI_ACTIVE_CLOSE_BITMAP m_active_close_bitmap
#define AUI_INACTIVE_CLOSE_BITMAP m_inactive_close_bitmap

#define AUI_ACTIVE_RESTORE_BITMAP m_active_restore_bitmap
#define AUI_INACTIVE_RESTORE_BITMAP m_inactive_restore_bitmap

#define AUI_ACTIVE_MAXIMIZE_BITMAP m_active_maximize_bitmap
#define AUI_INACTIVE_MAXIMIZE_BITMAP m_inactive_maximize_bitmap

#define AUI_ACTIVE_PIN_BITMAP m_active_pin_bitmap
#define AUI_INACTIVE_PIN_BITMAP m_inactive_pin_bitmap

#define AUI_ACTIVE_CAPTION_COLOUR m_active_caption_colour
#define AUI_INACTIVE_CAPTION_COLOUR m_inactive_caption_colour

// Tab art

#define AUI_TAB_ACTIVE_CLOSE_BITMAP m_active_close_bmp
#define AUI_TAB_DISABLED_CLOSE_BITMAP m_disabled_close_bmp

#define AUI_TAB_ACTIVE_LEFT_BITMAP m_active_left_bmp
#define AUI_TAB_DISABLED_LEFT_BITMAP m_disabled_left_bmp

#define AUI_TAB_ACTIVE_RIGHT_BITMAP m_active_right_bmp
#define AUI_TAB_DISABLED_RIGHT_BITMAP m_disabled_right_bmp

#define AUI_TAB_ACTIVE_WINDOWLIST_BITMAP m_active_windowlist_bmp
#define AUI_TAB_DISABLED_WINDOWLIST_BITMAP m_disabled_windowlist_bmp

#endif

class wxUIThemeAuiDockArt: public wxAuiDefaultDockArt
{

public:

    wxUIThemeAuiDockArt(const wxColour& baseColour1)
    {
        if (UIUtilities::UsingDarkTheme())
        {
            m_base_colour = *wxBLACK;
            m_active_caption_colour = GetColour(wxSYS_COLOUR_HIGHLIGHT);
            m_active_caption_gradient_colour = GetColour(wxSYS_COLOUR_HIGHLIGHT);
            m_active_caption_text_colour = GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);
            m_inactive_caption_colour = *wxBLACK;
            m_inactive_caption_gradient_colour = *wxBLACK;
            m_inactive_caption_text_colour = *wxWHITE;

#ifndef __WXMAC__
            m_sash_brush = wxBrush(m_base_colour);
            m_background_brush = wxBrush(m_base_colour);
            m_gripper_brush = wxBrush(m_base_colour);
#endif
            m_border_pen = wxPen(m_base_colour);
            m_gripper_pen1 = wxPen(m_base_colour);
            m_gripper_pen2 = wxPen(m_base_colour);
            m_gripper_pen3 = *wxWHITE_PEN;
        }
        else if (baseColour1.Ok())
        {
            wxColour baseColour(baseColour1);
            wxColor darker1_colour = wxAuiStepColour(baseColour, 85);
            wxColor darker2_colour = wxAuiStepColour(baseColour, 75);
            wxColor darker3_colour = wxAuiStepColour(baseColour, 60);
            wxColor darker4_colour = wxAuiStepColour(baseColour, 50);
            wxColor darker5_colour = wxAuiStepColour(baseColour, 40);

            m_base_colour = baseColour;
            m_active_caption_colour = GetColour(wxSYS_COLOUR_HIGHLIGHT);
            m_active_caption_gradient_colour = wxAuiLightContrastColour(GetColour(wxSYS_COLOUR_HIGHLIGHT));
            m_active_caption_text_colour = GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);
            m_inactive_caption_colour = darker1_colour;
            m_inactive_caption_gradient_colour = wxAuiStepColour(baseColour, 97);
            m_inactive_caption_text_colour = *wxBLACK;

#ifndef __WXMAC__
            m_sash_brush = wxBrush(baseColour);
            m_background_brush = wxBrush(baseColour);
            m_gripper_brush = wxBrush(baseColour);
#endif
            m_border_pen = wxPen(darker2_colour);
            m_gripper_pen1 = wxPen(darker5_colour);
            m_gripper_pen2 = wxPen(darker3_colour);
            m_gripper_pen3 = *wxWHITE_PEN;
        }

        {
            wxLogNull log;

            wxBitmap closeBitmap = ART_BITMAP(wxART_AUI_CLOSE_INACTIVE);
            wxBitmap restoreBitmap = ART_BITMAP(wxART_AUI_RESTORE_INACTIVE);
            wxBitmap maximiseBitmap = ART_BITMAP(wxART_AUI_MAXIMISE_INACTIVE);
            wxBitmap pinBitmap = ART_BITMAP(wxART_AUI_PIN_INACTIVE);

            if (closeBitmap.IsOk())
            {
                AUI_INACTIVE_CLOSE_BITMAP = closeBitmap;
                AUI_ACTIVE_CLOSE_BITMAP = closeBitmap;
            }
            if (restoreBitmap.IsOk())
            {
                AUI_INACTIVE_RESTORE_BITMAP = restoreBitmap;
                AUI_ACTIVE_RESTORE_BITMAP = restoreBitmap;
            }
            if (maximiseBitmap.IsOk())
            {
                AUI_INACTIVE_MAXIMIZE_BITMAP = maximiseBitmap;
                AUI_ACTIVE_MAXIMIZE_BITMAP = maximiseBitmap;
            }
            if (pinBitmap.IsOk())
            {
                AUI_INACTIVE_PIN_BITMAP = pinBitmap;
                AUI_ACTIVE_PIN_BITMAP = pinBitmap;
            }
        }

        // TODO: set caption height at least as big as icons

#if defined(__WXMSW__) || defined(__WXGTK__)
        m_sash_size = HiDPI::Scale(m_sash_size, NULL);
#endif

        m_caption_size = HiDPI::Scale(m_caption_size, NULL);
        m_gripper_size = HiDPI::Scale(m_gripper_size, NULL);

        // Original size is 14x14. So let's assume we just take 2 pixels off.
#if wxCHECK_VERSION(3,2,0)
        wxDialog dialog(NULL, -1, wxT("Dummy"));
        m_button_size = HiDPI::GetScaledBitmapWidth(AUI_ACTIVE_CLOSE_BITMAP.GetBitmapFor(& dialog)) - 2;
#else
        m_button_size = HiDPI::GetScaledBitmapWidth(AUI_ACTIVE_CLOSE_BITMAP) - 2;
#endif

    }

    void DrawPaneButton(wxDC& dc, wxWindow *window,
        int button,
        int button_state,
        const wxRect& _rect,
        wxAuiPaneInfo& pane)
    {
        wxBitmap bmp;
        switch (button)
        {
        default:
        case wxAUI_BUTTON_CLOSE:
            if (pane.state & wxAuiPaneInfo::optionActive)
                bmp = GetBitmapFromBundle(AUI_ACTIVE_CLOSE_BITMAP, window);
            else
                bmp = GetBitmapFromBundle(AUI_INACTIVE_CLOSE_BITMAP, window);
            break;
        case wxAUI_BUTTON_PIN:
            if (pane.state & wxAuiPaneInfo::optionActive)
                bmp = GetBitmapFromBundle(AUI_ACTIVE_PIN_BITMAP, window);
            else
                bmp = GetBitmapFromBundle(AUI_INACTIVE_PIN_BITMAP, window);
            break;
        case wxAUI_BUTTON_MAXIMIZE_RESTORE:
            if (pane.IsMaximized())
            {
                if (pane.state & wxAuiPaneInfo::optionActive)
                    bmp = GetBitmapFromBundle(AUI_ACTIVE_RESTORE_BITMAP, window);
                else
                    bmp = GetBitmapFromBundle(AUI_INACTIVE_RESTORE_BITMAP, window);
            }
            else
            {
                if (pane.state & wxAuiPaneInfo::optionActive)
                    bmp = GetBitmapFromBundle(AUI_ACTIVE_MAXIMIZE_BITMAP, window);
                else
                    bmp = GetBitmapFromBundle(AUI_INACTIVE_MAXIMIZE_BITMAP, window);
            }
            break;
        }


        wxRect rect = _rect;

        int old_y = rect.y;
        rect.y = rect.y + (rect.height/2) - (HiDPI::GetScaledBitmapHeight(bmp)/2);
        rect.height = old_y + rect.height - rect.y - 1;


        if (button_state == wxAUI_BUTTON_STATE_PRESSED)
        {
            rect.x++;
            rect.y++;
        }

        if (button_state == wxAUI_BUTTON_STATE_HOVER ||
            button_state == wxAUI_BUTTON_STATE_PRESSED)
        {
            if (pane.state & wxAuiPaneInfo::optionActive)
            {
                dc.SetBrush(wxBrush(wxAuiStepColour(AUI_ACTIVE_CAPTION_COLOUR, 120)));
                dc.SetPen(wxPen(wxAuiStepColour(AUI_ACTIVE_CAPTION_COLOUR, 70)));
            }
            else
            {
                dc.SetBrush(wxBrush(wxAuiStepColour(AUI_INACTIVE_CAPTION_COLOUR, 120)));
                dc.SetPen(wxPen(wxAuiStepColour(AUI_INACTIVE_CAPTION_COLOUR, 70)));
            }

            // draw the background behind the button
            int w = HiDPI::GetScaledBitmapWidth(GetBitmapFromBundle(AUI_ACTIVE_CLOSE_BITMAP, window));
            dc.DrawRectangle(rect.x, rect.y, w-1, w-1);

            // dc.DrawRectangle(rect.x, rect.y, 15, 15);
        }

        // draw the button itself
        dc.DrawBitmap(bmp, rect.x, rect.y, true);
    }

};


// Returns dockart with the appropriate colours set, if wxSYS_COLOUR_AUI_BASE_COLOUR was set
wxAuiDockArt* wxUITheme::GetAuiDockArt() const
{
    wxColour baseColour = GetColour(wxSYS_COLOUR_AUI_BASE_COLOUR);

    if (IsEnabled() /* && baseColour.IsOk() */)
    {
        wxUIThemeAuiDockArt* art = new wxUIThemeAuiDockArt(baseColour);
        return art;
    }
    else
    {
        wxAuiDefaultDockArt* art = new wxAuiDefaultDockArt;
        return art;
    }
}

#if wxCHECK_VERSION(3,0,0)
class wxUIThemeAuiTabArt: public wxAuiGenericTabArt
#else
class wxUIThemeAuiTabArt: public wxAuiDefaultTabArt
#endif
{

public:
    wxUIThemeAuiTabArt(const wxColour& baseColour)
    {
        if (UIUtilities::UsingDarkTheme())
        {
            //m_base_colour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
            m_base_colour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE);
            wxColor border_colour = *wxWHITE;

            m_border_pen = wxPen(border_colour);
            m_base_colour_pen = wxPen(m_base_colour);
            m_base_colour_brush = wxBrush(m_base_colour);
        }
        else if (baseColour.Ok())
        {
            wxColor base_colour = baseColour;
            m_base_colour = base_colour;
            wxColor border_colour = wxAuiStepColour(base_colour, 75);

            m_border_pen = wxPen(border_colour);
            m_base_colour_pen = wxPen(m_base_colour);
            m_base_colour_brush = wxBrush(m_base_colour);
        }

        {
#ifndef __WXDEBUG__
            wxLogNull log;
#endif
            wxBitmap closeBitmap = ART_BITMAP(wxART_TAB_AUI_CLOSE_ACTIVE);
            wxBitmap leftArrowBitmap = ART_BITMAP(wxART_TAB_AUI_LEFTARROW_ACTIVE);
            wxBitmap rightArrowBitmap = ART_BITMAP(wxART_TAB_AUI_RIGHTARROW_ACTIVE);
            wxBitmap windowListBitmap = ART_BITMAP(wxART_TAB_AUI_WINDOWLIST_ACTIVE);

            if (closeBitmap.IsOk())
            {
                AUI_TAB_ACTIVE_CLOSE_BITMAP = closeBitmap;
                AUI_TAB_DISABLED_CLOSE_BITMAP = ImageUtilities::ConvertToDisabled(closeBitmap);
            }

            if (leftArrowBitmap.IsOk())
            {
                AUI_TAB_ACTIVE_LEFT_BITMAP = leftArrowBitmap;
                AUI_TAB_DISABLED_LEFT_BITMAP = ImageUtilities::ConvertToDisabled(leftArrowBitmap);
            }

            if (rightArrowBitmap.IsOk())
            {
                AUI_TAB_ACTIVE_RIGHT_BITMAP = rightArrowBitmap;
                AUI_TAB_DISABLED_RIGHT_BITMAP = ImageUtilities::ConvertToDisabled(rightArrowBitmap);
            }

            if (windowListBitmap.IsOk())
            {
                AUI_TAB_ACTIVE_WINDOWLIST_BITMAP = windowListBitmap;
                AUI_TAB_DISABLED_WINDOWLIST_BITMAP = ImageUtilities::ConvertToDisabled(windowListBitmap);
            }
        }
    }

    wxAuiTabArt* Clone()
    {
        wxUIThemeAuiTabArt* art = new wxUIThemeAuiTabArt(m_base_colour);
        art->SetNormalFont(m_normal_font);
        art->SetSelectedFont(m_selected_font);
        art->SetMeasuringFont(m_measuring_font);
        return art;
    }

    void DrawTab(wxDC& dc,
                                 wxWindow* wnd,
                                 const wxAuiNotebookPage& page,
                                 const wxRect& in_rect,
                                 int close_button_state,
                                 wxRect* out_tab_rect,
                                 wxRect* out_button_rect,
                                 int* x_extent);
};

extern wxString wxAuiChopText(wxDC& dc, const wxString& text, int max_size);

static void IndentPressedBitmap(wxRect* rect, int button_state)
{
    if (button_state == wxAUI_BUTTON_STATE_PRESSED)
    {
        rect->x++;
        rect->y++;
    }
}

static void DrawFocusRect(wxWindow* win, wxDC& dc, const wxRect& rect, int flags)
{
#ifdef __WXMSW__
    wxUnusedVar(win);
    wxUnusedVar(flags);

    RECT rc;
    wxCopyRectToRECT(rect, rc);

    ::DrawFocusRect(GetHdcOf(dc), &rc);

#elif defined(__WXGTK20__)

    // Ignore for now because we can't include gtk/gtk.h in application file
#if 0
    GdkWindow* gdk_window = dc.GetGDKWindow();
    wxASSERT_MSG( gdk_window,
                  wxT("cannot draw focus rectangle on wxDC of this type") );

    GtkStateType state;
    //if (flags & wxCONTROL_SELECTED)
    //    state = GTK_STATE_SELECTED;
    //else
        state = GTK_STATE_NORMAL;

    gtk_paint_focus( win->m_widget->style,
                     gdk_window,
                     state,
                     NULL,
                     win->m_wxwindow,
                     NULL,
                     dc.LogicalToDeviceX(rect.x),
                     dc.LogicalToDeviceY(rect.y),
                     rect.width,
                     rect.height );
#endif

#elif (defined(__WXMAC__))

#if wxMAC_USE_CORE_GRAPHICS
    {
        CGRect cgrect = CGRectMake( rect.x , rect.y , rect.width, rect.height ) ;

#if 0
        Rect bounds ;
        win->GetPeer()->GetRect( &bounds ) ;

        wxLogDebug(wxT("Focus rect %d, %d, %d, %d"), rect.x, rect.y, rect.width, rect.height);
        wxLogDebug(wxT("Peer rect %d, %d, %d, %d"), bounds.left, bounds.top, bounds.right - bounds.left, bounds.bottom - bounds.top);
#endif

        HIThemeFrameDrawInfo info ;
        memset( &info, 0 , sizeof(info) ) ;

        info.version = 0 ;
        info.kind = 0 ;
        info.state = kThemeStateActive;
        info.isFocused = true ;

        CGContextRef cgContext = (CGContextRef) win->MacGetCGContextRef() ;
        wxASSERT( cgContext ) ;

        HIThemeDrawFocusRect( &cgrect , true , cgContext , kHIThemeOrientationNormal ) ;
    }
 #else
    {
        // TODO make work for 3.0+
#if !wxCHECK_VERSION(3,0,0)
        Rect r;
        r.left = rect.x; r.top = rect.y; r.right = rect.GetRight(); r.bottom = rect.GetBottom();
        wxTopLevelWindowMac* top = win->MacGetTopLevelWindow();
        if ( top )
        {
            wxPoint pt(0, 0) ;
            wxMacControl::Convert( &pt , win->GetPeer() , top->GetPeer() ) ;
            OffsetRect( &r , pt.x , pt.y ) ;
        }

        DrawThemeFocusRect( &r , true ) ;
#endif
    }
#endif
#else
    wxUnusedVar(win);
    wxUnusedVar(flags);

    // draw the pixels manually because the "dots" in wxPen with wxDOT style
    // may be short traits and not really dots
    //
    // note that to behave in the same manner as DrawRect(), we must exclude
    // the bottom and right borders from the rectangle
    wxCoord x1 = rect.GetLeft(),
            y1 = rect.GetTop(),
            x2 = rect.GetRight(),
            y2 = rect.GetBottom();

    dc.SetPen(*wxBLACK_PEN);

#ifdef __WXMAC__
    dc.SetLogicalFunction(wxCOPY);
#else
    // this seems to be closer than what Windows does than wxINVERT although
    // I'm still not sure if it's correct
    dc.SetLogicalFunction(wxAND_REVERSE);
#endif

    wxCoord z;
    for ( z = x1 + 1; z < x2; z += 2 )
        dc.DrawPoint(z, rect.GetTop());

    wxCoord shift = z == x2 ? 0 : 1;
    for ( z = y1 + shift; z < y2; z += 2 )
        dc.DrawPoint(x2, z);

    shift = z == y2 ? 0 : 1;
    for ( z = x2 - shift; z > x1; z -= 2 )
        dc.DrawPoint(z, y2);

    shift = z == x1 ? 0 : 1;
    for ( z = y2 - shift; z > y1; z -= 2 )
        dc.DrawPoint(x1, z);

    dc.SetLogicalFunction(wxCOPY);
#endif
}

void wxUIThemeAuiTabArt::DrawTab(wxDC& dc,
                                 wxWindow* wnd,
                                 const wxAuiNotebookPage& page,
                                 const wxRect& in_rect,
                                 int close_button_state,
                                 wxRect* out_tab_rect,
                                 wxRect* out_button_rect,
                                 int* x_extent)
{
    // On Mac, don't use our own drawing code for dark mode as it doesn't work
    // and it's fine with wxWidgets 3.x+ code.
#ifndef __WXMAC__
    // Try using this if nothing else works
//#if !(defined(__WXMAC__) && !defined(__x86_64__))

    if (!UIUtilities::UsingDarkTheme())
#endif
    {
#if wxCHECK_VERSION(3,0,0)
        wxAuiGenericTabArt::DrawTab(dc, wnd, page, in_rect, close_button_state, out_tab_rect, out_button_rect, x_extent);
#else
        wxAuiDefaultTabArt::DrawTab(dc, wnd, page, in_rect, close_button_state, out_tab_rect, out_button_rect, x_extent);
#endif
        return;
    }

    // For dark theme
    dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));

    wxCoord normal_textx, normal_texty;
    wxCoord selected_textx, selected_texty;
    wxCoord texty;

    // if the caption is empty, measure some temporary text
    wxString caption = page.caption;
    if (caption.empty())
        caption = wxT("Xj");

    dc.SetFont(m_selected_font);
    dc.GetTextExtent(caption, &selected_textx, &selected_texty);

    dc.SetFont(m_normal_font);
    dc.GetTextExtent(caption, &normal_textx, &normal_texty);

    // figure out the size of the tab
    wxSize tab_size = GetTabSize(dc,
                                 wnd,
                                 page.caption,
                                 page.bitmap,
                                 page.active,
                                 close_button_state,
                                 x_extent);

    wxCoord tab_height = m_tab_ctrl_height - 3;
    wxCoord tab_width = tab_size.x;
    wxCoord tab_x = in_rect.x;
    wxCoord tab_y = in_rect.y + in_rect.height - tab_height;


    caption = page.caption;


    // select pen, brush and font for the tab to be drawn

    if (page.active)
    {
        dc.SetFont(m_selected_font);
        texty = selected_texty;
    }
     else
    {
        dc.SetFont(m_normal_font);
        texty = normal_texty;
    }


    // create points that will make the tab outline

    int clip_width = tab_width;
    if (tab_x + clip_width > in_rect.x + in_rect.width)
        clip_width = (in_rect.x + in_rect.width) - tab_x;

/*
    wxPoint clip_points[6];
    clip_points[0] = wxPoint(tab_x,              tab_y+tab_height-3);
    clip_points[1] = wxPoint(tab_x,              tab_y+2);
    clip_points[2] = wxPoint(tab_x+2,            tab_y);
    clip_points[3] = wxPoint(tab_x+clip_width-1, tab_y);
    clip_points[4] = wxPoint(tab_x+clip_width+1, tab_y+2);
    clip_points[5] = wxPoint(tab_x+clip_width+1, tab_y+tab_height-3);

    // FIXME: these ports don't provide wxRegion ctor from array of points
#if !defined(__WXDFB__) && !defined(__WXCOCOA__)
    // set the clipping region for the tab --
    wxRegion clipping_region(WXSIZEOF(clip_points), clip_points);
    dc.SetClippingRegion(clipping_region);
#endif // !wxDFB && !wxCocoa
*/
    // since the above code above doesn't play well with WXDFB or WXCOCOA,
    // we'll just use a rectangle for the clipping region for now --
    dc.SetClippingRegion(tab_x, tab_y, clip_width+1, tab_height-3);


    wxPoint border_points[6];
    if (m_flags &wxAUI_NB_BOTTOM)
    {
       border_points[0] = wxPoint(tab_x,             tab_y);
       border_points[1] = wxPoint(tab_x,             tab_y+tab_height-6);
       border_points[2] = wxPoint(tab_x+2,           tab_y+tab_height-4);
       border_points[3] = wxPoint(tab_x+tab_width-2, tab_y+tab_height-4);
       border_points[4] = wxPoint(tab_x+tab_width,   tab_y+tab_height-6);
       border_points[5] = wxPoint(tab_x+tab_width,   tab_y);
    }
    else //if (m_flags & wxAUI_NB_TOP) {}
    {
       border_points[0] = wxPoint(tab_x,             tab_y+tab_height-4);
       border_points[1] = wxPoint(tab_x,             tab_y+2);
       border_points[2] = wxPoint(tab_x+2,           tab_y);
       border_points[3] = wxPoint(tab_x+tab_width-2, tab_y);
       border_points[4] = wxPoint(tab_x+tab_width,   tab_y+2);
       border_points[5] = wxPoint(tab_x+tab_width,   tab_y+tab_height-4);
    }
    // TODO: else if (m_flags &wxAUI_NB_LEFT) {}
    // TODO: else if (m_flags &wxAUI_NB_RIGHT) {}

    int drawn_tab_yoff = border_points[1].y;
    int drawn_tab_height = border_points[0].y - border_points[1].y;


    if (page.active)
    {
        // draw active tab

        // draw base background color
        wxRect r(tab_x, tab_y, tab_width, tab_height);
        dc.SetPen(m_base_colour_pen);
        dc.SetBrush(m_base_colour_brush);
        dc.DrawRectangle(r.x+1, r.y+1, r.width-1, r.height-4);

#if 0
        // OMIT IN DARK THEME
        // this white helps fill out the gradient at the top of the tab
        dc.SetPen(*wxWHITE_PEN);
        dc.SetBrush(*wxWHITE_BRUSH);
        dc.DrawRectangle(r.x+2, r.y+1, r.width-3, r.height-4);
#endif

        // these two points help the rounded corners appear more antialiased
        dc.SetPen(m_base_colour_pen);
        dc.DrawPoint(r.x+2, r.y+1);
        dc.DrawPoint(r.x+r.width-2, r.y+1);

        // set rectangle down a bit for gradient drawing
        r.SetHeight(r.GetHeight()/2);
        r.x += 2;
        r.width -= 2;
        r.y += r.height;
        r.y -= 2;

        // draw gradient background
        // wxColor top_color = *wxWHITE;
        // CHANGED
        wxColor top_color = m_base_colour;
        wxColor bottom_color = m_base_colour;
        dc.GradientFillLinear(r, bottom_color, top_color, wxNORTH);
    }
     else
    {
        // draw inactive tab
        // In dark theme, don't try to make it look different
#if 1
        wxRect r(tab_x, tab_y, tab_width, tab_height);
#else
        wxRect r(tab_x, tab_y+1, tab_width, tab_height-3);

        // start the gradent up a bit and leave the inside border inset
        // by a pixel for a 3D look.  Only the top half of the inactive
        // tab will have a slight gradient
        r.x += 3;
        r.y++;
        r.width -= 4;
        r.height /= 2;
        r.height--;
#endif

        // -- draw top gradient fill for glossy look
        wxColor top_color = m_base_colour;
        //wxColor bottom_color = wxAuiStepColour(top_color, 160);
        // CHANGED
        wxColor bottom_color = top_color;

        dc.GradientFillLinear(r, bottom_color, top_color, wxNORTH);

        r.y += r.height;
        r.y--;

        // -- draw bottom fill for glossy look
        top_color = m_base_colour;
        bottom_color = m_base_colour;
        dc.GradientFillLinear(r, top_color, bottom_color, wxSOUTH);
    }

    // draw tab outline
    dc.SetPen(m_border_pen);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawPolygon(WXSIZEOF(border_points), border_points);

    // there are two horizontal grey lines at the bottom of the tab control,
    // this gets rid of the top one of those lines in the tab control
    if (page.active)
    {
       if (m_flags &wxAUI_NB_BOTTOM)
           dc.SetPen(wxPen(wxColour(wxAuiStepColour(m_base_colour, 170))));
       // TODO: else if (m_flags &wxAUI_NB_LEFT) {}
       // TODO: else if (m_flags &wxAUI_NB_RIGHT) {}
       else //for wxAUI_NB_TOP
           dc.SetPen(m_base_colour_pen);
        dc.DrawLine(border_points[0].x+1,
                    border_points[0].y,
                    border_points[5].x,
                    border_points[5].y);
    }


    int text_offset = tab_x + 8;
    int close_button_width = 0;
    if (close_button_state != wxAUI_BUTTON_STATE_HIDDEN)
    {
        close_button_width = GetBitmapFromBundle(m_active_close_bmp, wnd).GetWidth();
    }


    int bitmap_offset = 0;
    if (page.bitmap.IsOk())
    {
        bitmap_offset = tab_x + 8;

#if wxCHECK_VERSION(3,2,0)
        wxBitmap bmp(GetBitmapFromBundle(page.bitmap, wnd));
#else
        const wxBitmap& bmp(page.bitmap);
#endif

        // draw bitmap
        dc.DrawBitmap(bmp,
                      bitmap_offset,
                      drawn_tab_yoff + (drawn_tab_height/2) - bmp.GetHeight()/2,
                      true);

        text_offset = bitmap_offset + bmp.GetWidth();
        text_offset += 3; // bitmap padding
    }
     else
    {
        text_offset = tab_x + 8;
    }


    wxString draw_text = wxAuiChopText(dc,
                          caption,
                          tab_width - (text_offset-tab_x) - close_button_width);

    // draw tab text
    dc.DrawText(draw_text,
                text_offset,
                drawn_tab_yoff + (drawn_tab_height)/2 - (texty/2) - 1);

    // draw close button if necessary
    if (close_button_state != wxAUI_BUTTON_STATE_HIDDEN)
    {
        wxBitmap bmp = GetBitmapFromBundle(m_disabled_close_bmp, wnd);

        if (close_button_state == wxAUI_BUTTON_STATE_HOVER ||
            close_button_state == wxAUI_BUTTON_STATE_PRESSED)
        {
            bmp = GetBitmapFromBundle(m_active_close_bmp, wnd);
        }

        int offsetY = tab_y-1;
        if (m_flags & wxAUI_NB_BOTTOM)
            offsetY = 1;

        wxRect rect(tab_x + tab_width - close_button_width - 1,
                    offsetY + (tab_height/2) - (bmp.GetHeight()/2),
                    close_button_width,
                    tab_height);
                    
        IndentPressedBitmap(&rect, close_button_state);
        dc.DrawBitmap(bmp, rect.x, rect.y, true);

        *out_button_rect = rect;
    }

    *out_tab_rect = wxRect(tab_x, tab_y, tab_width, tab_height);

#ifndef __WXMAC__
    // draw focus rectangle
    if (page.active && (wnd->FindFocus() == wnd))
    {
        wxRect focusRectText(text_offset, (drawn_tab_yoff + (drawn_tab_height)/2 - (texty/2) - 1),
            selected_textx, selected_texty);

        wxRect focusRect;
        wxRect focusRectBitmap;

        if (page.bitmap.IsOk())
            focusRectBitmap = wxRect(bitmap_offset, drawn_tab_yoff + (drawn_tab_height/2) - (GetBitmapFromBundle(page.bitmap, wnd).GetHeight()/2),
                                            GetBitmapFromBundle(page.bitmap, wnd).GetWidth(), GetBitmapFromBundle(page.bitmap, wnd).GetHeight());

        if (page.bitmap.IsOk() && draw_text.IsEmpty())
            focusRect = focusRectBitmap;
        else if (!page.bitmap.IsOk() && !draw_text.IsEmpty())
            focusRect = focusRectText;
        else if (page.bitmap.IsOk() && !draw_text.IsEmpty())
            focusRect = focusRectText.Union(focusRectBitmap);

        focusRect.Inflate(2, 2);

#if wxCHECK_VERSION(3,0,0)
        wxRendererNative::Get().DrawFocusRect(wnd, dc, focusRect, 0);
#else
        DrawFocusRect(wnd, dc, focusRect, 0);
#endif
    }
#endif

    dc.DestroyClippingRegion();
}

// Returns AUI tab art with appropriate colours set, if wxSYS_COLOUR_AUI_BASE_COLOUR was set
wxAuiTabArt* wxUITheme::GetAuiTabArt() const
{
    wxColour baseColour = GetColour(wxSYS_COLOUR_AUI_BASE_COLOUR);

    if (IsEnabled() /* && baseColour.IsOk() */)
    {
        wxUIThemeAuiTabArt* art = new wxUIThemeAuiTabArt(baseColour);
        return art;
    }
    else
    {
#if wxCHECK_VERSION(3,0,0)
        wxAuiGenericTabArt* art = new wxAuiGenericTabArt;
#else
        wxAuiDefaultTabArt* art = new wxAuiDefaultTabArt;
#endif
        return art;
    }
}

bool wxUITheme::IsThemeEngineActive() const
{
#ifdef __WXMSW__
#if wxCHECK_VERSION(3,0,0)
    return wxUxThemeIsActive();
#else
    return (wxUxThemeEngine::GetIfActive() != NULL);
#endif
#else
    return false;
#endif
}
