/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/colrdlgg2.cpp
// Purpose:     wxGenericColourDialog2: enhanced generic colour dialog
// Author:      Julian Smart
// Created:     2023-01-05
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx.h".
#include "pch/pch.h"

#ifndef WX_PRECOMP
    #include "wx/settings.h"
    #include "wx/intl.h"
    #include "wx/dialog.h"
    #include "wx/listbox.h"
    #include "wx/button.h"
    #include "wx/stattext.h"
    #include "wx/layout.h"
    #include "wx/dcclient.h"
    #include "wx/sizer.h"
    #include "wx/slider.h"
#endif

#if wxUSE_STATLINE
    #include "wx/statline.h"
#endif

#if wxCHECK_VERSION(3,0,0)
#include "wx/colourdata.h"
#endif

#include "uiutils/uiutils.h"

#include "uiutils/colrdlgg2.h"

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
#include "wx/statbmp.h"
#include "wx/dcmemory.h"
#include "wx/dcgraph.h"
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

#define wxID_ADD_CUSTOM     3000
#if wxUSE_SLIDER
    #define wxID_RED_SLIDER     3001
    #define wxID_GREEN_SLIDER   3002
    #define wxID_BLUE_SLIDER    3003
    #define wxID_RED_SLIDER_TEXT    3004
    #define wxID_GREEN_SLIDER_TEXT  3005
    #define wxID_BLUE_SLIDER_TEXT   3006
    #define wxID_ALPHA_SLIDER_TEXT  3007
#endif // wxUSE_SLIDER
#if wxCLRDLGG_HEX_CONTROL
    #define wxID_HEX_TEXT 3008
#endif

IMPLEMENT_DYNAMIC_CLASS(wxGenericColourDialog2, wxDialog);

BEGIN_EVENT_TABLE(wxGenericColourDialog2, wxDialog)
    EVT_BUTTON(wxID_ADD_CUSTOM, wxGenericColourDialog2::OnAddCustom)
#if wxUSE_SLIDER
    EVT_SLIDER(wxID_RED_SLIDER, wxGenericColourDialog2::OnRedSlider)
    EVT_SLIDER(wxID_GREEN_SLIDER, wxGenericColourDialog2::OnGreenSlider)
    EVT_SLIDER(wxID_BLUE_SLIDER, wxGenericColourDialog2::OnBlueSlider)
#endif
    EVT_TEXT(wxID_RED_SLIDER_TEXT, wxGenericColourDialog2::OnRedSliderValue)
    EVT_TEXT(wxID_GREEN_SLIDER_TEXT, wxGenericColourDialog2::OnGreenSliderValue)
    EVT_TEXT(wxID_BLUE_SLIDER_TEXT, wxGenericColourDialog2::OnBlueSliderValue)
    EVT_TEXT(wxID_ALPHA_SLIDER_TEXT, wxGenericColourDialog2::OnAlphaSliderValue)
#if wxCLRDLGG_HEX_CONTROL
    EVT_TEXT(wxID_HEX_TEXT, wxGenericColourDialog2::OnHexValue)
#endif
#if wxCHECK_VERSION(3,0,0)
    EVT_DPI_CHANGED(wxGenericColourDialog2::OnDPIChanged)
#endif
    EVT_PAINT(wxGenericColourDialog2::OnPaint)
    EVT_MOUSE_EVENTS(wxGenericColourDialog2::OnMouseEvent)
    EVT_CLOSE(wxGenericColourDialog2::OnCloseWindow)
    EVT_BUTTON( wxID_HELP, wxGenericColourDialog2::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxGenericColourDialog2::OnHelpUpdate )
END_EVENT_TABLE()

wxUICustomization* wxGenericColourDialog2::sm_uiCustomization = NULL;
long               wxGenericColourDialog2::sm_helpId = -1;

/*
 * Generic wxColourDialog
 */

// don't change the number of elements (48) in this array, the code below is
// hardcoded to use it
static const wxChar *const wxColourDialogNames[] =
{
    wxT("ORANGE"),
    wxT("GOLDENROD"),
    wxT("WHEAT"),
    wxT("SPRING GREEN"),
    wxT("SKY BLUE"),
    wxT("SLATE BLUE"),
    wxT("MEDIUM VIOLET RED"),
    wxT("PURPLE"),

    wxT("RED"),
    wxT("YELLOW"),
    wxT("MEDIUM SPRING GREEN"),
    wxT("PALE GREEN"),
    wxT("CYAN"),
    wxT("LIGHT STEEL BLUE"),
    wxT("ORCHID"),
    wxT("LIGHT MAGENTA"),

    wxT("BROWN"),
    wxT("YELLOW"),
    wxT("GREEN"),
    wxT("CADET BLUE"),
    wxT("MEDIUM BLUE"),
    wxT("MAGENTA"),
    wxT("MAROON"),
    wxT("ORANGE RED"),

    wxT("FIREBRICK"),
    wxT("CORAL"),
    wxT("FOREST GREEN"),
    wxT("AQUAMARINE"),
    wxT("BLUE"),
    wxT("NAVY"),
    wxT("THISTLE"),
    wxT("MEDIUM VIOLET RED"),

    wxT("INDIAN RED"),
    wxT("GOLD"),
    wxT("MEDIUM SEA GREEN"),
    wxT("MEDIUM BLUE"),
    wxT("MIDNIGHT BLUE"),
    wxT("GREY"),
    wxT("PURPLE"),
    wxT("KHAKI"),

    wxT("BLACK"),
    wxT("MEDIUM FOREST GREEN"),
    wxT("KHAKI"),
    wxT("DARK GREY"),
    wxT("SEA GREEN"),
    wxT("LIGHT GREY"),
    wxT("MEDIUM SLATE BLUE"),
    wxT("WHITE")
};

wxGenericColourDialog2::wxGenericColourDialog2()
{
    m_whichKind = 1;
    m_colourSelection = -1;
    m_lastCustomColourSelection = -1;
    m_ignoreUpdates = false;
}

wxGenericColourDialog2::wxGenericColourDialog2(wxWindow *parent,
                                             const wxColourData *data)
{
    m_whichKind = 1;
    m_colourSelection = -1;
    m_lastCustomColourSelection = -1;
    m_ignoreUpdates = false;

    Create(parent, data);
}

wxGenericColourDialog2::~wxGenericColourDialog2()
{
}

void wxGenericColourDialog2::OnCloseWindow(wxCloseEvent& WXUNUSED(event))
{
    EndModal(wxID_CANCEL);
}

bool wxGenericColourDialog2::Create(wxWindow *parent, const wxColourData *data)
{
    if ( !wxDialog::Create(wxGetTopLevelParent(parent), wxID_ANY,
                           _("Choose colour")) )
        return false;

    if (data)
        m_colourData = *data;

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    m_customColourBmp = NULL;
    for ( unsigned i = 0; i < WXSIZEOF(m_customColoursBmp); i++ )
        m_customColoursBmp[i] = NULL;
#endif

    m_ignoreUpdates = true;

    InitializeColours();
    CalculateMeasurements();
    CreateWidgets();

    m_ignoreUpdates = false;

    return true;
}

int wxGenericColourDialog2::ShowModal()
{
    return wxDialog::ShowModal();
}


// Internal functions
void wxGenericColourDialog2::OnMouseEvent(wxMouseEvent& event)
{
  if (event.ButtonDown(wxMOUSE_BTN_LEFT))
  {
    int x = (int)event.GetX();
    int y = (int)event.GetY();

    if ((x >= m_standardColoursRect.x && x <= (m_standardColoursRect.x + m_standardColoursRect.width)) &&
        (y >= m_standardColoursRect.y && y <= (m_standardColoursRect.y + m_standardColoursRect.height)))
    {
      int selX = (int)(x - m_standardColoursRect.x)/(m_smallRectangleSize.x + m_gridSpacing);
      int selY = (int)(y - m_standardColoursRect.y)/(m_smallRectangleSize.y + m_gridSpacing);
      int ptr = (int)(selX + selY*8);
      OnBasicColourClick(ptr);
    }
    // wxStaticBitmap (used to ARGB preview) events are handled in the dedicated handler.
#if !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    else if ((x >= m_customColoursRect.x && x <= (m_customColoursRect.x + m_customColoursRect.width)) &&
        (y >= m_customColoursRect.y && y <= (m_customColoursRect.y + m_customColoursRect.height)))
    {
      int selX = (int)(x - m_customColoursRect.x)/(m_smallRectangleSize.x + m_gridSpacing);
      int selY = (int)(y - m_customColoursRect.y)/(m_smallRectangleSize.y + m_gridSpacing);
      int ptr = (int)(selX + selY*8);
      OnCustomColourClick(ptr);
    }
#endif
    else
        event.Skip();
  }
  else
      event.Skip();
}

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
void wxGenericColourDialog2::OnCustomColourMouseClick(wxMouseEvent& event)
{
    // Find index of custom colour
    // and call the handler.
    for (unsigned i = 0; i < WXSIZEOF(m_customColoursBmp); i++)
    {
        if ( m_customColoursBmp[i]->GetId() == event.GetId() )
        {
              OnCustomColourClick(i);
              return;
        }
    }

    event.Skip();
}

void wxGenericColourDialog2::CreateCustomBitmaps()
{
    // Bitmap to preview selected colour (with alpha channel)
    wxBitmap customColourBmp(m_singleCustomColourRect.GetSize(), 32);
    customColourBmp.UseAlpha();
    DoPreviewBitmap(customColourBmp, m_colourData.GetColour());

    if ( !m_customColourBmp )
    {
        m_customColourBmp = new wxStaticBitmap(this, wxID_ANY, customColourBmp);
    }
    m_customColourBmp->SetSize(m_singleCustomColourRect);
    m_customColourBmp->SetBitmap(customColourBmp);

    // 16 bitmaps to preview custom colours (with alpha channel)
    for ( unsigned i = 0; i < WXSIZEOF(m_customColoursBmp); i++ )
    {
        int x = ((i % 8) * (m_smallRectangleSize.x + m_gridSpacing)) + m_customColoursRect.x;
        int y = ((i / 8) * (m_smallRectangleSize.y + m_gridSpacing)) + m_customColoursRect.y;

        wxBitmap bmp(m_smallRectangleSize, 32);
        bmp.UseAlpha();
        DoPreviewBitmap(bmp, m_customColours[i]);

        if ( !m_customColoursBmp[i] )
        {
            m_customColoursBmp[i] = new wxStaticBitmap(this, wxID_ANY, bmp);
            m_customColoursBmp[i]->Bind(wxEVT_LEFT_DOWN,
                                        &wxGenericColourDialog2::OnCustomColourMouseClick, this);
        }
        m_customColoursBmp[i]->SetSize(x, y, m_smallRectangleSize.x, m_smallRectangleSize.y);
        m_customColoursBmp[i]->SetBitmap(bmp);
    }
}
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

void wxGenericColourDialog2::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    PaintBasicColours(dc);
    // wxStaticBitmap controls are updated on their own.
#if !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    PaintCustomColours(dc, -1);
    PaintCustomColour(dc);
#endif // !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    PaintHighlight(dc, true);
}

void wxGenericColourDialog2::RefreshDialog(int which)
{
#if wxCLRDLGG_FLICKER_REDUCTION || wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    wxClientDC dc(this);
    if (which & Draw_Grid)
    {
        PaintBasicColours(dc);
    }
#if !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    if (which & Draw_Custom)
    {
        PaintCustomColours(dc, -1);
    }
#endif
    if (which & Draw_Selection)
    {
        PaintCustomColour(dc);
    }

    PaintHighlight(dc, true);
#else
    if (which & Draw_Grid)
    {
        wxRect r(m_standardColoursRect);
        r.Inflate(2, 2);
        Refresh(false, & r);
    }
    if (which & Draw_Custom)
    {
        wxRect r(m_customColoursRect);
        r.Inflate(2, 2);
        Refresh(false, & r);
    }
    if (which & Draw_Selection)
    {
        Refresh(false, & m_singleCustomColourRect);
    }
#endif

    // Refresh();
}

#if wxCHECK_VERSION(3,0,0)
void wxGenericColourDialog2::OnDPIChanged(wxDPIChangedEvent& event)
{
    CalculateMeasurements();

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    CreateCustomBitmaps();
#endif

    event.Skip();
}
#endif

void wxGenericColourDialog2::CalculateMeasurements()
{
    // For single customizable colour
    const wxSize customRectangleSize = FromDIP(wxSize(40, 40));

    m_smallRectangleSize = FromDIP(wxSize(18, 14));

    m_gridSpacing = FromDIP(6);
    m_sectionSpacing = FromDIP(15);

    m_standardColoursRect.x = FromDIP(10);
    m_standardColoursRect.y = FromDIP(15);
    m_standardColoursRect.width = (8*m_smallRectangleSize.x) + (7*m_gridSpacing);
    m_standardColoursRect.height = (6*m_smallRectangleSize.y) + (5*m_gridSpacing);

    m_customColoursRect.x = m_standardColoursRect.x;
    m_customColoursRect.y = m_standardColoursRect.y + m_standardColoursRect.height  + FromDIP(20);
    m_customColoursRect.width = (8*m_smallRectangleSize.x) + (7*m_gridSpacing);
    m_customColoursRect.height = (2*m_smallRectangleSize.y) + (1*m_gridSpacing);

    m_singleCustomColourRect.x = m_customColoursRect.width + m_customColoursRect.x + m_sectionSpacing;
    m_singleCustomColourRect.y = FromDIP(80);
    m_singleCustomColourRect.SetSize(customRectangleSize);
}

void wxGenericColourDialog2::CreateWidgets()
{
    UIUtilities::SetStandardWindowVariant(this);

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    CreateCustomBitmaps();
#endif

    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );

    const int sliderHeight = FromDIP(160);

    const int valueWidth = FromDIP(40);
    const int hexValueWidth = FromDIP(60);

    // first sliders
#if wxUSE_SLIDER
    const int sliderX = m_singleCustomColourRect.x + m_singleCustomColourRect.width + m_sectionSpacing;

    wxColour c = m_colourData.GetColour();
    m_redSlider = new wxSlider(this, wxID_RED_SLIDER, c.Red(), 0, 255,
        wxDefaultPosition, wxSize(wxDefaultCoord, sliderHeight), wxSL_VERTICAL|wxSL_INVERSE);
    m_greenSlider = new wxSlider(this, wxID_GREEN_SLIDER, c.Green(), 0, 255,
        wxDefaultPosition, wxSize(wxDefaultCoord, sliderHeight), wxSL_VERTICAL|wxSL_INVERSE);
    m_blueSlider = new wxSlider(this, wxID_BLUE_SLIDER, c.Blue(), 0, 255,
        wxDefaultPosition, wxSize(wxDefaultCoord, sliderHeight), wxSL_VERTICAL|wxSL_INVERSE);
    m_redSliderValue = new wxTextCtrl(this, wxID_RED_SLIDER_TEXT, wxEmptyString, wxDefaultPosition, wxSize(valueWidth, -1), wxTE_CENTRE);
    m_greenSliderValue = new wxTextCtrl(this, wxID_GREEN_SLIDER_TEXT, wxEmptyString, wxDefaultPosition, wxSize(valueWidth, -1), wxTE_CENTRE);
    m_blueSliderValue = new wxTextCtrl(this, wxID_BLUE_SLIDER_TEXT, wxEmptyString, wxDefaultPosition, wxSize(valueWidth, -1), wxTE_CENTRE);

#if wxCLRDLGG_HEX_CONTROL
    m_hexCtrl = new wxTextCtrl(this, wxID_HEX_TEXT, wxEmptyString, wxDefaultPosition, wxSize(hexValueWidth, -1), wxTE_CENTRE);
#endif

#if wxCHECK_VERSION(3,0,0)
    if ( m_colourData.GetChooseAlpha() )
    {
        m_alphaSlider = new wxSlider(this, wxID_ANY, c.Alpha(), 0, 255,
            wxDefaultPosition, wxSize(wxDefaultCoord, sliderHeight), wxSL_VERTICAL|wxSL_INVERSE);
#if wxCHECK_VERSION(3,0,0)
        m_alphaSlider->Bind(wxEVT_SLIDER, &wxGenericColourDialog2::OnAlphaSlider, this);
#else
        m_alphaSlider->Connect(wxEVT_COMMAND_SLIDER_UPDATED, &wxGenericColourDialog2::OnAlphaSlider, this);
#endif
        m_alphaSliderValue = new wxTextCtrl(this, wxID_ALPHA_SLIDER_TEXT, wxEmptyString, wxDefaultPosition, wxSize(valueWidth, -1), wxTE_CENTRE);
    }
    else
#endif
    {
        m_alphaSlider = NULL;
    }

    wxBoxSizer *sliderSizer = new wxBoxSizer( wxHORIZONTAL );

    sliderSizer->Add(sliderX, sliderHeight );

#if 0
    const wxSizerFlags sliderLabelFlags = wxSizerFlags().Right().Border();
    const wxSizerFlags onesliderFlags = wxSizerFlags().CenterHorizontal();
    const wxSizerFlags sliderFlags =
        wxSizerFlags().CentreVertical().DoubleBorder();
#endif

    int sliderLabelFlags = wxALIGN_CENTRE_HORIZONTAL|wxALL;
    int sliderLabelBorder = FromDIP(5);

    int onesliderFlags = wxALIGN_CENTRE_HORIZONTAL;
    int onesliderBorder = 0;

    int sliderFlags = wxALIGN_CENTRE_VERTICAL|wxALL;
    int sliderBorder = wxRound(2.0 * FromDIP(5));

    wxBoxSizer *redSliderSizer = new wxBoxSizer(wxVERTICAL);
    redSliderSizer->Add(new wxStaticText(this, wxID_ANY, _("Red")), 0, sliderLabelFlags, sliderLabelBorder);
    redSliderSizer->Add(m_redSlider, 0, onesliderFlags, onesliderBorder);
    redSliderSizer->Add(m_redSliderValue, 0, onesliderFlags, onesliderBorder);

    wxBoxSizer *greenSliderSizer = new wxBoxSizer(wxVERTICAL);
    greenSliderSizer->Add(new wxStaticText(this, wxID_ANY, _("Green")), 0, sliderLabelFlags, sliderLabelBorder);
    greenSliderSizer->Add(m_greenSlider, 0, onesliderFlags, onesliderBorder);
    greenSliderSizer->Add(m_greenSliderValue, 0, onesliderFlags, onesliderBorder);

    wxBoxSizer *blueSliderSizer = new wxBoxSizer(wxVERTICAL);
    blueSliderSizer->Add(new wxStaticText(this, wxID_ANY, _("Blue")), 0, sliderLabelFlags, sliderLabelBorder);
    blueSliderSizer->Add(m_blueSlider, 0, onesliderFlags, onesliderBorder);
    blueSliderSizer->Add(m_blueSliderValue, 0, onesliderFlags, onesliderBorder);

    sliderSizer->Add(redSliderSizer, 0, sliderFlags, sliderBorder);
    sliderSizer->Add(greenSliderSizer, 0, sliderFlags, sliderBorder);
    sliderSizer->Add(blueSliderSizer, 0, sliderFlags, sliderBorder);
#if wxCHECK_VERSION(3,0,0)
    if ( m_colourData.GetChooseAlpha() )
    {
        wxBoxSizer *alphaSliderSizer = new wxBoxSizer(wxVERTICAL);
        alphaSliderSizer->Add(new wxStaticText(this, wxID_ANY, _("Opacity")), 0, sliderLabelFlags, sliderLabelBorder);
        alphaSliderSizer->Add(m_alphaSlider, 0, onesliderFlags, onesliderBorder);
        alphaSliderSizer->Add(m_alphaSliderValue, 0, onesliderFlags, onesliderBorder);

        sliderSizer->Add(alphaSliderSizer, 0, sliderFlags, sliderBorder);
    }
#endif

    topSizer->Add(sliderSizer, wxSizerFlags().Centre().DoubleBorder());
#else
    topSizer->Add(1, sliderHeight, wxSizerFlags(1).Centre().TripleBorder());
#endif // wxUSE_SLIDER

    // then the custom button
#if wxCLRDLGG_HEX_CONTROL
    wxBoxSizer *horizSizer = new wxBoxSizer(wxHORIZONTAL);
    topSizer->Add(horizSizer, 0, wxEXPAND|wxALIGN_CENTER_VERTICAL, 0);
    horizSizer->Add(new wxButton(this, wxID_ADD_CUSTOM,
                                  _("Add to custom colours") ),
                     wxSizerFlags().DoubleHorzBorder().Align(wxALIGN_CENTER_VERTICAL));
    horizSizer->Add(1, 1, 1, wxEXPAND, 0); // Expand to fill space
    horizSizer->Add(new wxStaticText(this, wxID_STATIC, wxT("#")), wxSizerFlags().HorzBorder().Align(wxALIGN_CENTER_VERTICAL));
    horizSizer->Add(m_hexCtrl, wxSizerFlags().Border(wxRIGHT, 2*wxSizerFlags::GetDefaultBorder()).Align(wxALIGN_CENTER_VERTICAL));
#else
    topSizer->Add(new wxButton(this, wxID_ADD_CUSTOM,
                                  _("Add to custom colours") ),
                     wxSizerFlags().DoubleHorzBorder().Align(wxALIGN_CENTER_VERTICAL));
#endif

    // then the standard buttons
    wxSizer *buttonsizer = CreateSeparatedButtonSizer(wxOK | wxCANCEL | wxHELP);
    if ( buttonsizer )
    {
        topSizer->Add(buttonsizer, wxSizerFlags().Expand().DoubleBorder());
    }

    SetSizer( topSizer );

    topSizer->SetSizeHints( this );

    Centre( wxBOTH );

    SetSliderValues();
    SetHexValue();
}

void wxGenericColourDialog2::InitializeColours(void)
{
    size_t i;

    for (i = 0; i < WXSIZEOF(wxColourDialogNames); i++)
    {
        wxColour col = wxTheColourDatabase->Find(wxColourDialogNames[i]);
        if (col.IsOk())
            m_standardColours[i].Set(col.Red(), col.Green(), col.Blue());
        else
            m_standardColours[i].Set(0, 0, 0);
    }

    for (i = 0; i < WXSIZEOF(m_customColours); i++)
    {
        wxColour c = m_colourData.GetCustomColour(i);
        if (c.IsOk())
            m_customColours[i] = m_colourData.GetCustomColour(i);
        else
            m_customColours[i] = wxColour(255, 255, 255);
    }

    wxColour curr = m_colourData.GetColour();
    if ( curr.IsOk() )
    {
        bool m_initColourFound = false;

        for (i = 0; i < WXSIZEOF(wxColourDialogNames); i++)
        {
            if ( m_standardColours[i] == curr && !m_initColourFound )
            {
                m_whichKind = 1;
                m_colourSelection = i;
                m_initColourFound = true;
                break;
            }
        }
        if ( !m_initColourFound )
        {
            for ( i = 0; i < WXSIZEOF(m_customColours); i++ )
            {
                if ( m_customColours[i] == curr )
                {
                    m_whichKind = 2;
                    m_colourSelection = i;
                    m_lastCustomColourSelection = i;
                    break;
                }
            }
        }
        m_colourData.SetColour(curr);
    }
    else
    {
        m_whichKind = 1;
        m_colourSelection = 0;
        m_colourData.SetColour(wxColour(0, 0, 0));
    }
}

void wxGenericColourDialog2::PaintBasicColours(wxDC& dc)
{
    int i;
    for (i = 0; i < 6; i++)
    {
        int j;
        for (j = 0; j < 8; j++)
        {
            int ptr = i*8 + j;

#if !wxCLRDLGG_FLICKER_REDUCTION
            EraseHighlight(dc, ptr, 1);
#endif

            int x = (j*(m_smallRectangleSize.x+m_gridSpacing) + m_standardColoursRect.x);
            int y = (i*(m_smallRectangleSize.y+m_gridSpacing) + m_standardColoursRect.y);

            dc.SetPen(*wxBLACK_PEN);
            wxBrush brush(m_standardColours[ptr]);
            dc.SetBrush(brush);

            dc.DrawRectangle( x, y, m_smallRectangleSize.x, m_smallRectangleSize.y);
        }
    }
}

#if !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
void wxGenericColourDialog2::PaintCustomColours(wxDC& dc, int clrIndex)
{
#if !wxCLRDLGG_FLICKER_REDUCTION
    // If relying on OnPaint only, make sure we erase all possible highlight positions
    clrIndex = -1;
#endif

    int idxStart;
    int idxEnd;
    // For clrIndex == -1 redraw all custom colours
    if ( clrIndex < 0 || static_cast<unsigned>(clrIndex) >= WXSIZEOF(m_customColours) )
    {
        idxStart = 0;
        idxEnd = WXSIZEOF(m_customColours) - 1;
    }
    else
    {
        idxStart = clrIndex;
        idxEnd = clrIndex;
    }

    for (int i = idxStart; i <= idxEnd; i++)
    {
        int x = ((i % 8)*(m_smallRectangleSize.x+m_gridSpacing)) + m_customColoursRect.x;
        int y = ((i / 8)*(m_smallRectangleSize.y+m_gridSpacing)) + m_customColoursRect.y;

#if !wxCLRDLGG_FLICKER_REDUCTION
        EraseHighlight(dc, i, 2);
#endif

        dc.SetPen(*wxBLACK_PEN);

        wxBrush brush(m_customColours[i]);
        dc.SetBrush(brush);

        dc.DrawRectangle(x, y, m_smallRectangleSize.x, m_smallRectangleSize.y);
    }
}
#endif // !wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

void wxGenericColourDialog2::PaintHighlight(wxDC& dc, bool draw, int sel, int whichKind)
{
    if ( sel < 0 )
        return;

    wxRect r(m_smallRectangleSize);
    if (whichKind == 1)
    {
        // Standard colours
        r.Offset(m_standardColoursRect.GetLeftTop());
    }
    else
    {
        // User-defined colours
        r.Offset(m_customColoursRect.GetLeftTop());
    }

    const int x = (sel % 8) * (m_smallRectangleSize.x + m_gridSpacing);
    const int y = (sel / 8) * (m_smallRectangleSize.y + m_gridSpacing);
    r.Offset(x, y);
    // Highlight is drawn with rectangle bigger than the item rectangle.
    r.Inflate(2, 2);

    // Highlighting frame is drawn with black colour.
    // Highlighting frame is removed by drawing using dialog background colour.
    wxPen pen(draw ? *wxBLACK_PEN : wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE)));

    dc.SetPen(pen);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(r);
}

void wxGenericColourDialog2::PaintHighlight(wxDC& dc, bool draw)
{
    PaintHighlight(dc, draw, m_colourSelection, m_whichKind);
}

void wxGenericColourDialog2::EraseHighlight()
{
    wxClientDC dc(this);
    PaintHighlight(dc, false);
}

void wxGenericColourDialog2::EraseHighlight(wxDC& dc, int sel, int whichKind)
{
    PaintHighlight(dc, false, sel, whichKind);
}

void wxGenericColourDialog2::PaintCustomColour(wxDC& dc)
{
#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    wxUnusedVar(dc);

    wxBitmap bmp(m_singleCustomColourRect.GetSize(), 32);
    bmp.UseAlpha();
#if 0
    wxString msg(wxString::Format(wxT("Colour: %d, %d, %d"), m_colourData.GetColour().GetRed(), m_colourData.GetColour().GetGreen(), m_colourData.GetColour().GetBlue()));
    wxMessageBox(msg);
#endif
    DoPreviewBitmap(bmp, m_colourData.GetColour());
    m_customColourBmp->SetBitmap(bmp);
#else
    dc.SetPen(*wxBLACK_PEN);

    wxBrush *brush = new wxBrush(m_colourData.GetColour());
    dc.SetBrush(*brush);

    dc.DrawRectangle(m_singleCustomColourRect);

    dc.SetBrush(wxNullBrush);
    delete brush;
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA/!wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
}

void wxGenericColourDialog2::OnBasicColourClick(int which)
{
#if wxCLRDLGG_FLICKER_REDUCTION
    EraseHighlight();
#endif

    m_whichKind = 1;
    m_colourSelection = which;

#if wxUSE_SLIDER
    m_redSlider->SetValue( m_standardColours[m_colourSelection].Red() );
    m_greenSlider->SetValue( m_standardColours[m_colourSelection].Green() );
    m_blueSlider->SetValue( m_standardColours[m_colourSelection].Blue() );
#if wxCHECK_VERSION(3,0,0)
    if ( m_colourData.GetChooseAlpha() )
    {
        m_alphaSlider->SetValue( m_standardColours[m_colourSelection].Alpha() );
    }
#endif
#endif // wxUSE_SLIDER

    m_colourData.SetColour(m_standardColours[m_colourSelection]);

    SetSliderValues();
    SetHexValue();

    RefreshDialog(Draw_Grid|Draw_Custom|Draw_Selection);
}

void wxGenericColourDialog2::OnCustomColourClick(int which)
{
#if wxCLRDLGG_FLICKER_REDUCTION
    EraseHighlight();
#endif

    m_whichKind = 2;
    m_colourSelection = which;
    m_lastCustomColourSelection = which;

#if wxUSE_SLIDER
    m_redSlider->SetValue( m_customColours[m_colourSelection].Red() );
    m_greenSlider->SetValue( m_customColours[m_colourSelection].Green() );
    m_blueSlider->SetValue( m_customColours[m_colourSelection].Blue() );
#if wxCHECK_VERSION(3,0,0)
    if ( m_colourData.GetChooseAlpha() )
    {
        m_alphaSlider->SetValue( m_customColours[m_colourSelection].Alpha() );
    }
#endif
#endif // wxUSE_SLIDER

    m_colourData.SetColour(m_customColours[m_colourSelection]);

    SetSliderValues();
    SetHexValue();

    RefreshDialog(Draw_Grid|Draw_Custom|Draw_Selection);
}

/*
void wxGenericColourDialog2::OnOk(void)
{
  Show(false);
}

void wxGenericColourDialog2::OnCancel(void)
{
  colourDialogCancelled = true;
  Show(false);
}
*/

void wxGenericColourDialog2::OnAddCustom(wxCommandEvent& WXUNUSED(event))
{
#if wxCLRDLGG_FLICKER_REDUCTION
    EraseHighlight();
#endif

    int selCustomColour = 0;

    if (m_lastCustomColourSelection == -1)
        m_lastCustomColourSelection = 0;

    if (m_whichKind != 2)
    {
        //PaintHighlight(dc, false);

        m_whichKind = 2;

        m_colourSelection = m_lastCustomColourSelection;

        selCustomColour = m_lastCustomColourSelection;

        m_lastCustomColourSelection ++;
    }
    else
    {
        m_colourSelection = m_lastCustomColourSelection;
        selCustomColour = m_colourSelection;
        m_lastCustomColourSelection ++;
    }

    if (m_lastCustomColourSelection > 15)
        m_lastCustomColourSelection = 0;

    m_customColours[selCustomColour] = m_colourData.GetColour();

    m_colourData.SetCustomColour(selCustomColour, m_customColours[selCustomColour]);

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
    wxBitmap bmp(m_smallRectangleSize, 32);
    bmp.UseAlpha();
    DoPreviewBitmap(bmp, m_customColours[selCustomColour]);
    m_customColoursBmp[selCustomColour]->SetBitmap(bmp);
#else
    // PaintCustomColours(dc, selCustomColour);
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA/!wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

    RefreshDialog(Draw_Grid|Draw_Custom);
}

#if wxUSE_SLIDER

void wxGenericColourDialog2::OnRedSlider(wxCommandEvent& WXUNUSED(event))
{
    if (m_ignoreUpdates)
        return;

    if (!m_redSlider)
        return;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour((unsigned char)m_redSlider->GetValue(), c.Green(), c.Blue(), c.Alpha()));

    SetSliderValue((int) m_redSlider->GetValue(), m_redSliderValue);
    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnGreenSlider(wxCommandEvent& WXUNUSED(event))
{
    if (m_ignoreUpdates)
        return;

    if (!m_greenSlider)
        return;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), (unsigned char)m_greenSlider->GetValue(), c.Blue(), c.Alpha()));

    SetSliderValue((int) m_greenSlider->GetValue(), m_greenSliderValue);
    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnBlueSlider(wxCommandEvent& WXUNUSED(event))
{
    if (m_ignoreUpdates)
        return;

    if (!m_blueSlider)
        return;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), c.Green(), (unsigned char)m_blueSlider->GetValue(), c.Alpha()));

    SetSliderValue((int) m_blueSlider->GetValue(), m_blueSliderValue);
    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnAlphaSlider(wxCommandEvent& WXUNUSED(event))
{
    if (m_ignoreUpdates)
        return;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), c.Green(), c.Blue(), (unsigned char)m_alphaSlider->GetValue()));

    SetSliderValue((int) m_alphaSlider->GetValue(), m_alphaSliderValue);
    RefreshDialog(Draw_Selection);
}

#endif // wxUSE_SLIDER

void wxGenericColourDialog2::OnRedSliderValue(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    int value = wxAtoi(m_redSliderValue->GetValue());
    if (value < 0)
        value = 0;
    if (value > 255)
        value = 255;

    bool ignore = m_ignoreUpdates;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(value, c.Green(), c.Blue(), c.Alpha()));

    m_ignoreUpdates = true;
    m_redSlider->SetValue(value);
    m_ignoreUpdates = ignore;

    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnGreenSliderValue(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    int value = wxAtoi(m_greenSliderValue->GetValue());
    if (value < 0)
        value = 0;
    if (value > 255)
        value = 255;

    bool ignore = m_ignoreUpdates;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), value, c.Blue(), c.Alpha()));

    m_ignoreUpdates = true;
    m_greenSlider->SetValue(value);
    m_ignoreUpdates = ignore;

    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnBlueSliderValue(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    int value = wxAtoi(m_blueSliderValue->GetValue());
    if (value < 0)
        value = 0;
    if (value > 255)
        value = 255;

    bool ignore = m_ignoreUpdates;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), c.Green(), value, c.Alpha()));

    m_ignoreUpdates = true;
    m_blueSlider->SetValue(value);
    m_ignoreUpdates = ignore;

    SetHexValue();
    RefreshDialog(Draw_Selection);
}

void wxGenericColourDialog2::OnAlphaSliderValue(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    int value = wxAtoi(m_alphaSliderValue->GetValue());
    if (value < 0)
        value = 0;
    if (value > 255)
        value = 255;

    bool ignore = m_ignoreUpdates;

    wxColour c = m_colourData.GetColour();
    m_colourData.SetColour(wxColour(c.Red(), c.Green(), c.Blue(), value));

    m_ignoreUpdates = true;
    m_alphaSlider->SetValue(value);
    m_ignoreUpdates = ignore;

    RefreshDialog(Draw_Selection);
}

#if wxCLRDLGG_HEX_CONTROL
void wxGenericColourDialog2::OnHexValue(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    m_ignoreUpdates = true;

    wxString value = m_hexCtrl->GetValue();
    if (value.IsEmpty())
    {
    }
    else
    {
        if (value[0] != wxT('#'))
            value = wxString(wxT("#")) + value;

        wxColour col = wxColour(value);
        if (col.IsOk())
        {
            m_colourData.SetColour(col);
            m_redSlider->SetValue((int) col.Red());
            m_greenSlider->SetValue((int) col.Green());
            m_blueSlider->SetValue((int) col.Blue());
            SetSliderValues();
            RefreshDialog(Draw_Selection);
        }
    }

    m_ignoreUpdates = false;
}
#endif

#if wxCLRDLGG_USE_PREVIEW_WITH_ALPHA
void wxGenericColourDialog2::DoPreviewBitmap(wxBitmap& bmp, const wxColour& colour)
{
    if ( bmp.HasAlpha() && colour.Alpha() != wxALPHA_OPAQUE )
    {
        // For real ARGB draw a chessboard grid
        // with actual ARGB fields and reference RGB fields.
        const int w = bmp.GetWidth();
        const int h = bmp.GetHeight();

        // Calculate field size: 4 fields per row/column,
        // with size in range [2..10]
        int dx = wxMax(wxMin(w / 4, 10), 2);
        int dy = wxMax(wxMin(h / 4, 10), 2);
        // We want a square field
        dx = wxMax(dx, dy);
        dy = dx;

        // Prepare opaque colour
        wxColour colourRGB(colour.Red(), colour.Green(), colour.Blue(), wxALPHA_OPAQUE);

        {
            wxBrush brushARGB(colour);
            wxBrush brushRGB(colourRGB);

            wxMemoryDC mdc(bmp);
            {
                wxGCDC gdc(mdc);

                gdc.SetPen(*wxTRANSPARENT_PEN);

                for (int x = 0, ix = 0; x < w; x += dx, ix++)
                {
                    for (int y = 0, iy = 0; y < h; y += dy, iy++)
                    {
                        if ( (ix+iy) % 2 == 0 )
                        {
                            gdc.SetBrush(brushARGB);
                        }
                        else
                        {
                            gdc.SetBrush(brushRGB);
                        }
                        gdc.DrawRectangle(x, y, dx, dy);
                    }
                }

                // Draw a frame
                gdc.SetPen(*wxBLACK_PEN);
                gdc.SetBrush(*wxTRANSPARENT_BRUSH);
                gdc.DrawRectangle(0, 0, w, h);
            }
        }
    }
    else
    {
        wxMemoryDC mdc(bmp);
        // Fill with custom colour
        wxBrush brush(colour);
        mdc.SetPen(*wxBLACK_PEN);
        mdc.SetBrush(brush);
        mdc.DrawRectangle(wxPoint(0, 0), bmp.GetSize());
    }
}
#endif // wxCLRDLGG_USE_PREVIEW_WITH_ALPHA

#if !wxCHECK_VERSION(3,0,0)
wxSize wxGenericColourDialog2::FromDIP(const wxSize& sz)
{
    return HiDPI::Scale(sz, NULL);
}

int wxGenericColourDialog2::FromDIP(int sz)
{
    return HiDPI::Scale(sz, NULL);
}
#endif

// Set the content of the slider's value text control
void wxGenericColourDialog2::SetSliderValue(int value, wxTextCtrl* ctrl)
{
    if (value < 0)
        value = 0;
    if (value > 255)
        value = 255;
    wxString str;
    str << value;
    m_ignoreUpdates = true;
    ctrl->SetValue(str);
    m_ignoreUpdates = false;
}

// Set all slider values
void wxGenericColourDialog2::SetSliderValues()
{
    SetSliderValue((int) m_redSlider->GetValue(), m_redSliderValue);
    SetSliderValue((int) m_greenSlider->GetValue(), m_greenSliderValue);
    SetSliderValue((int) m_blueSlider->GetValue(), m_blueSliderValue);
#if wxCHECK_VERSION(3,0,0)
    if ( m_colourData.GetChooseAlpha() )
    {
        SetSliderValue((int) m_alphaSlider->GetValue(), m_alphaSliderValue);
    }
#endif
}

// Set the hex value
void wxGenericColourDialog2::SetHexValue()
{
#if wxCLRDLGG_HEX_CONTROL
    bool ignore = m_ignoreUpdates;
    m_ignoreUpdates = true;

    wxString value;
    if (m_colourData.GetColour().IsOk())
    {
        value = m_colourData.GetColour().GetAsString(wxC2S_HTML_SYNTAX);
        if (!value.IsEmpty() && value[0] == wxT('#'))
            value = value.Mid(1);
    }

    m_hexCtrl->SetValue(value);

    m_ignoreUpdates = ignore;
#endif
}

void wxGenericColourDialog2::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxGenericColourDialog2::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}
