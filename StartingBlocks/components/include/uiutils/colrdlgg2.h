/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/colrdlgg2.h
// Purpose:     wxGenericColourDialog2: enhanced generic colour dialog
// Author:      Julian Smart
// Created:     2023-01-05
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_COLORDLGG2_H_
#define _WX_COLORDLGG2_H_

#include "wx/gdicmn.h"
#include "wx/dialog.h"

#include "uiutils/uicustomization.h"

#if wxUSE_SLIDER
    class WXDLLIMPEXP_FWD_CORE wxSlider;
#endif // wxUSE_SLIDER

// Preview with opacity is possible only if wxGCDC and wxStaticBitmap are
// available and currently it only works in wxOSX and wxMSW as it uses wxBitmap
// UseAlpha() and HasAlpha() methods which only these ports provide.
#if ((wxUSE_GRAPHICS_CONTEXT && wxUSE_STATBMP) && \
     (defined(__WXMSW__) || defined(__WXOSX__)))
    #define wxCLRDLGG_USE_PREVIEW_WITH_ALPHA 1
#else
    #define wxCLRDLGG_USE_PREVIEW_WITH_ALPHA 0
#endif

#ifdef __WXMSW__
#define wxCLRDLGG_FLICKER_REDUCTION 1
#else
#define wxCLRDLGG_FLICKER_REDUCTION 0
#endif

#define wxCLRDLGG_HEX_CONTROL 1

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
class wxStaticBitmap;
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

class WXDLLIMPEXP_CORE wxGenericColourDialog2 : public wxDialog
{
public:
    wxGenericColourDialog2();
    wxGenericColourDialog2(wxWindow *parent,
                          const wxColourData *data = NULL);
    virtual ~wxGenericColourDialog2();

    bool Create(wxWindow *parent, const wxColourData *data = NULL);

    wxColourData &GetColourData() { return m_colourData; }

    virtual int ShowModal();

    // Internal functions
    void OnMouseEvent(wxMouseEvent& event);
    void OnPaint(wxPaintEvent& event);
#if wxCHECK_VERSION(3,0,0)
    void OnDPIChanged(wxDPIChangedEvent& event);
#endif
#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    void OnCustomColourMouseClick(wxMouseEvent& event);
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

    virtual void CalculateMeasurements();
    virtual void CreateWidgets();
    virtual void InitializeColours();

    virtual void PaintBasicColours(wxDC& dc);
#if !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    virtual void PaintCustomColours(wxDC& dc, int clrIndex = -1);
#endif // !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    virtual void PaintCustomColour(wxDC& dc);
    virtual void PaintHighlight(wxDC& dc, bool draw);
    virtual void PaintHighlight(wxDC& dc, bool draw, int sel, int whichKind);
    virtual void EraseHighlight();
    virtual void EraseHighlight(wxDC& dc, int sel, int whichKind);

    virtual void OnBasicColourClick(int which);
    virtual void OnCustomColourClick(int which);

    virtual void RefreshDialog(int which = Draw_Grid|Draw_Custom|Draw_Selection);

    void OnAddCustom(wxCommandEvent& event);

#if wxUSE_SLIDER
    void OnRedSlider(wxCommandEvent& event);
    void OnGreenSlider(wxCommandEvent& event);
    void OnBlueSlider(wxCommandEvent& event);
    void OnAlphaSlider(wxCommandEvent& event);
#endif // wxUSE_SLIDER

    void OnRedSliderValue(wxCommandEvent& event);
    void OnGreenSliderValue(wxCommandEvent& event);
    void OnBlueSliderValue(wxCommandEvent& event);
    void OnAlphaSliderValue(wxCommandEvent& event);

#if wxCLRDLGG_HEX_CONTROL
    void OnHexValue(wxCommandEvent& event);
#endif

    void OnCloseWindow(wxCloseEvent& event);

    void OnHelpClick( wxCommandEvent& event );
    void OnHelpUpdate( wxUpdateUIEvent& event );

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    virtual void CreateCustomBitmaps();
    void DoPreviewBitmap(wxBitmap& bmp, const wxColour& colour);
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

#if !wxCHECK_VERSION(3,0,0)
    wxSize FromDIP(const wxSize& sz);
    int FromDIP(int sz);
#endif

    // Set the content of the slider's value text control
    void SetSliderValue(int value, wxTextCtrl* ctrl);

    // Set all slider values
    void SetSliderValues();

    // Set the hex value
    void SetHexValue();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    enum { Draw_Grid = 0x01, Draw_Custom = 0x02, Draw_Selection = 0x04 };

protected:
    wxColourData m_colourData;

    // Area reserved for grids of colours
    wxRect m_standardColoursRect;
    wxRect m_customColoursRect;
    wxRect m_singleCustomColourRect;

    // Size of each colour rectangle
    wxSize m_smallRectangleSize;

    // Grid spacing (between rectangles)
    int m_gridSpacing;

    // Section spacing (between left and right halves of dialog box)
    int m_sectionSpacing;

    // 48 'standard' colours
    wxColour m_standardColours[48];

    // 16 'custom' colours
    wxColour m_customColours[16];

    // Which colour is selected? An index into one of the two areas.
    int m_colourSelection;
    int m_lastCustomColourSelection; // JACS
    int m_whichKind; // 1 for standard colours, 2 for custom colours,

    bool m_ignoreUpdates;

#if wxUSE_SLIDER
    wxSlider *m_redSlider;
    wxSlider *m_greenSlider;
    wxSlider *m_blueSlider;
    wxSlider *m_alphaSlider;
    wxTextCtrl* m_redSliderValue;
    wxTextCtrl* m_greenSliderValue;
    wxTextCtrl* m_blueSliderValue;
    wxTextCtrl* m_alphaSliderValue;
#endif // wxUSE_SLIDER
#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    // Bitmap to preview selected colour (with alpha channel)
    wxStaticBitmap *m_customColourBmp;
    // Bitmaps to preview custom colours (with alpha channel)
    wxStaticBitmap *m_customColoursBmp[16];
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
#if wxCLRDLGG_HEX_CONTROL
    wxTextCtrl* m_hexCtrl;
#endif

    //  static bool colourDialogCancelled;

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;

    DECLARE_EVENT_TABLE();
    DECLARE_DYNAMIC_CLASS(wxGenericColourDialog2);
};

#endif // _WX_COLORDLGG2_H_
