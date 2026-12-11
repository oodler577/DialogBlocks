// ============================================================================
// headers
// ============================================================================

#include "pch/pch.h"

#ifndef WX_PRECOMP
    #include "wx/dcclient.h"
    #include "wx/dcmemory.h"
    #include "wx/intl.h"
#endif

#include "uiutils/ledctrl.h"
#include "core/wxcompat.h"

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

// A LED digit is build up like this, with maximum 7 Lines :
//
// 111
// 6 2
// 777
// 5 3
// 444
//
// Each number contains combinations of the lines, and they are set up below.

const int LINE1 = 1;
const int LINE2 = 2;
const int LINE3 = 4;
const int LINE4 = 8;
const int LINE5 = 16;
const int LINE6 = 32;
const int LINE7 = 64;

const int DIGIT0 = LINE1 | LINE2 | LINE3 | LINE4 | LINE5 | LINE6;
const int DIGIT1 = LINE2 | LINE3;
const int DIGIT2 = LINE1 | LINE2 | LINE4 | LINE5 | LINE7;
const int DIGIT3 = LINE1 | LINE2 | LINE3 | LINE4 | LINE7;
const int DIGIT4 = LINE2 | LINE3 | LINE6 | LINE7;
const int DIGIT5 = LINE1 | LINE3 | LINE4 | LINE6 | LINE7;
const int DIGIT6 = LINE1 | LINE3 | LINE4 | LINE5 | LINE6 | LINE7;
const int DIGIT7 = LINE1 | LINE2 | LINE3;
const int DIGIT8 = LINE1 | LINE2 | LINE3 | LINE4 | LINE5 | LINE6 | LINE7;
const int DIGIT9 = LINE1 | LINE2 | LINE3 | LINE6 | LINE7;
const int DASH   = LINE7;

const int DIGITALL = -1;

// ============================================================================
// wxLEDNumberCtrl class implementation
// ============================================================================

wxLEDNumberCtrl::wxLEDNumberCtrl()
:   m_Alignment(wxLED_ALIGN_LEFT),
    m_LineMargin(-1),
    m_DigitMargin(-1),
    m_LineLength(-1),
    m_LineWidth(-1),
    m_DrawFaded(FALSE),
    m_LeftStartPos(-1),
    m_padding(wxSize(0,0)),
    m_spaceColumn(-1)
{
}


wxLEDNumberCtrl::wxLEDNumberCtrl(wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style)
:   m_Alignment(wxLED_ALIGN_LEFT),
    m_LineMargin(-1),
    m_DigitMargin(-1),
    m_LineLength(-1),
    m_LineWidth(-1),
    m_DrawFaded(FALSE),
    m_LeftStartPos(-1),
    m_padding(wxSize(0,0)),
    m_spaceColumn(-1)
{
    Create(parent, id, pos, size, style);
}


bool wxLEDNumberCtrl::Create(wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style)
{
    bool RetVal = wxControl::Create(parent, id, pos, size, style);

    if ((style & wxLED_DRAW_FADED) != 0)
        SetDrawFaded(TRUE);
    if ((style & wxLED_ALIGN_MASK) != 0)
        SetAlignment((wxLEDValueAlign)(style & wxLED_ALIGN_MASK));

    SetBackgroundColour(*wxBLACK);
    SetForegroundColour(*wxGREEN);

    return RetVal;
}


void wxLEDNumberCtrl::SetAlignment(wxLEDValueAlign Alignment, bool Redraw)
{
    if (Alignment != m_Alignment)
    {
        m_Alignment = Alignment;
        RecalcInternals(GetClientSize());

        if (Redraw)
            Refresh(FALSE);
    }
}


void wxLEDNumberCtrl::SetDrawFaded(bool DrawFaded, bool Redraw)
{
    if (DrawFaded != m_DrawFaded)
    {
        m_DrawFaded = DrawFaded;

        if (Redraw)
            Refresh(FALSE);
    }
}


void wxLEDNumberCtrl::SetValue(wxString const &Value, bool Redraw)
{
    if (Value != m_Value)
    {
#ifdef __WXDEBUG__
        if (!Value.IsEmpty())
        {
            for(size_t i=0; i<Value.Length(); i++) {
                wxChar ch = Value[i];
                wxASSERT_MSG((ch>='0' && ch<='9') || ch=='-' || ch==' ',
                             wxT("wxLEDNumberCtrl can only display numeric string values."));
            }
        }
#endif

        m_Value = Value;
        RecalcInternals(GetClientSize());

        if (Redraw)
            Refresh(FALSE);
    }
}

BEGIN_EVENT_TABLE(wxLEDNumberCtrl, wxControl)
    EVT_ERASE_BACKGROUND(wxLEDNumberCtrl::OnEraseBackground)
    EVT_PAINT(wxLEDNumberCtrl::OnPaint)
    EVT_SIZE(wxLEDNumberCtrl::OnSize)
END_EVENT_TABLE()

void wxLEDNumberCtrl::OnEraseBackground(wxEraseEvent &WXUNUSED(event))
{
}


void wxLEDNumberCtrl::OnPaint(wxPaintEvent &WXUNUSED(event))
{
    wxPaintDC Dc(this);

    int Width, Height;
    GetClientSize(&Width, &Height);

    wxBitmap *pMemoryBitmap = new wxBitmap(Width, Height);
    wxMemoryDC MemDc;

    MemDc.SelectObject(*pMemoryBitmap);
    // MemDc.BeginDrawing();

    // Draw background.
    MemDc.SetBrush(wxBrush(GetBackgroundColour(), wxBRUSHSTYLE_SOLID));
    MemDc.SetPen(wxPen(GetBackgroundColour()));
    MemDc.DrawRectangle(wxRect(0, 0, Width, Height));
    MemDc.SetBrush(wxNullBrush);

    // Iterate each digit in the value, and draw.
    const int DigitCount = m_Value.Len();
    for (int i = 0; i < DigitCount; ++i)
    {
        // Draw faded lines if wanted.
        if (m_DrawFaded)
            DrawDigit(MemDc, DIGITALL, i);

        // Draw the digits.
        switch ((long) m_Value.GetChar(i))
        {
            case '0' :
                DrawDigit(MemDc, DIGIT0, i);
                break;
            case '1' :
                DrawDigit(MemDc, DIGIT1, i);
                break;
            case '2' :
                DrawDigit(MemDc, DIGIT2, i);
                break;
            case '3' :
                DrawDigit(MemDc, DIGIT3, i);
                break;
            case '4' :
                DrawDigit(MemDc, DIGIT4, i);
                break;
            case '5' :
                DrawDigit(MemDc, DIGIT5, i);
                break;
            case '6' :
                DrawDigit(MemDc, DIGIT6, i);
                break;
            case '7' :
                DrawDigit(MemDc, DIGIT7, i);
                break;
            case '8' :
                DrawDigit(MemDc, DIGIT8, i);
                break;
            case '9' :
                DrawDigit(MemDc, DIGIT9, i);
                break;
            case '-' :
                DrawDigit(MemDc, DASH, i);
                break;
            case ' ' :
                // just skip it
                break;
            default :
                wxFAIL_MSG(wxT("Unknown digit value"));
                break;
        }
    }

    // MemDc.EndDrawing();

    // Blit the memory dc to screen.
    Dc.Blit(0, 0, Width, Height, &MemDc, 0, 0, wxCOPY);
    delete pMemoryBitmap;
}

void wxLEDNumberCtrl::DrawDigit(wxDC &Dc, int Digit, int Column)
{
    wxColour LineColor(GetForegroundColour());

    if (Digit == DIGITALL)
    {
        const int R = LineColor.Red() / 3;
        const int G = LineColor.Green() / 3;
        const int B = LineColor.Blue() / 3;

        LineColor.Set(R, G, B);
    }

    int XPos = m_LeftStartPos + m_padding.x;

    if (Column > 0)
        XPos += (Column * m_LineLength) + (m_DigitMargin) * Column;

    // JACS
    // Reduce the spacing for the missing digit
    if (m_spaceColumn >= 0 && Column > m_spaceColumn)
        XPos -= (m_LineLength + m_DigitMargin)/2;

    // Create a pen and draw the lines.
    wxPen Pen(LineColor, m_LineWidth, wxPENSTYLE_SOLID);
    Pen.SetCap(wxCAP_BUTT);
    Dc.SetPen(Pen);

    if ((Digit & LINE1))
    {
        Dc.DrawLine(XPos + m_LineMargin*2, m_LineMargin + m_padding.y,
            XPos + m_LineLength, m_LineMargin + m_padding.y);
	}

    if (Digit & LINE2)
    {
        Dc.DrawLine(XPos + m_LineLength + m_LineMargin, m_LineMargin*2 + m_padding.y,
            XPos + m_LineLength + m_LineMargin, m_LineLength + (m_LineMargin*2) + m_padding.y);
    }

    if (Digit & LINE3)
    {
        Dc.DrawLine(XPos + m_LineLength + m_LineMargin, m_LineLength + (m_LineMargin*4) + m_padding.y,
            XPos + m_LineLength + m_LineMargin, m_LineLength*2 + (m_LineMargin*3) + m_padding.y);
    }

    if (Digit & LINE4)
    {
        Dc.DrawLine(XPos + m_LineMargin*2, m_LineLength*2 + (m_LineMargin*4) + m_padding.y,
            XPos + m_LineLength, m_LineLength*2 + (m_LineMargin*4) + m_padding.y);
    }

    if (Digit & LINE5)
    {
        Dc.DrawLine(XPos + m_LineMargin, m_LineLength + (m_LineMargin*4) + m_padding.y,
            XPos + m_LineMargin, m_LineLength*2 + (m_LineMargin*3) + m_padding.y);
    }

    if (Digit & LINE6)
    {
        Dc.DrawLine(XPos + m_LineMargin, m_LineMargin*2 + m_padding.y,
            XPos + m_LineMargin, m_LineLength + (m_LineMargin*2) + m_padding.y);
    }

    if (Digit & LINE7)
    {
        Dc.DrawLine(XPos + m_LineMargin*2, m_LineLength + (m_LineMargin*3) + m_padding.y,
            XPos + m_LineMargin + m_LineLength - m_LineMargin, m_LineLength + (m_LineMargin*3) + m_padding.y);
    }

    Dc.SetPen(wxNullPen);
}

void wxLEDNumberCtrl::RecalcInternals(const wxSize &CurrentSize)
{
    const int Height = CurrentSize.GetHeight() - m_padding.y;

    if ((Height * 0.07) < 1)
        m_LineMargin = 1;
    else
        m_LineMargin = (int)(Height * 0.07);

    if ((Height * 0.35) < 1)
        m_LineLength = 1;
    else
        m_LineLength = (int)(Height * 0.35);

    //m_LineWidth = m_LineMargin;
    // JACS: thicken the lines to make the digits clearer
    m_LineWidth = m_LineMargin + 1;

    m_DigitMargin = m_LineMargin * 4;

    int ValueWidth = (m_LineLength + m_DigitMargin) * m_Value.Len();
    int pos = m_Value.Find(wxT(' '));
    m_spaceColumn = pos;
    if (m_spaceColumn >= 0)
        // Take away half a digit's worth to reduce the spacing
        ValueWidth -= (m_LineLength + m_DigitMargin)/2;

    const int ClientWidth = CurrentSize.GetWidth() - m_padding.x;

    switch (m_Alignment)
    {
        case wxLED_ALIGN_LEFT :
            m_LeftStartPos = 0;
            break;
        case wxLED_ALIGN_RIGHT :
            m_LeftStartPos = ClientWidth - ValueWidth;
            break;
        case wxLED_ALIGN_CENTER :
            m_LeftStartPos = (ClientWidth - ValueWidth) / 2;
            break;
        default :
            wxFAIL_MSG(wxT("Unknown alignent value for wxLEDNumberCtrl."));
            break;
    }
}


void wxLEDNumberCtrl::OnSize(wxSizeEvent &Event)
{
    // RecalcInternals(Event.GetSize());
    RecalcInternals(GetClientSize());

    Event.Skip();
}
