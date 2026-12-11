/////////////////////////////////////////////////////////////////////////////
// Name:        fontselector.cpp
// Purpose:     A font selector control
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id:$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/fontdlg.h"

#include "uiutils/uiutils.h"
#include "uiutils/fontctrl.h"

/*
 * A control for selecting font styles and colours
 */

BEGIN_EVENT_TABLE(wxFontSelectorCtrl, wxControl)
    EVT_PAINT(wxFontSelectorCtrl::OnPaint)
    EVT_MOUSE_EVENTS(wxFontSelectorCtrl::OnMouseEvent)
END_EVENT_TABLE()

DEFINE_EVENT_TYPE(wxEVT_COMMAND_FONT_SELECTION_CHANGED)
IMPLEMENT_DYNAMIC_CLASS(wxFontSelectorCtrlEvent, wxNotifyEvent)

IMPLEMENT_CLASS(wxFontSelectorCtrl, wxControl)

wxFontSelectorCtrl::wxFontSelectorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style,
                                             const wxValidator& validator)
{
    wxBorder borderStyle = (wxBorder) (style & wxBORDER_MASK);
    if (borderStyle == wxBORDER_DEFAULT)
        borderStyle = UIUtilities::GetControlBorderStyle();

    wxControl::Create(parent, id, pos, size, style|borderStyle, validator);

    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));

    m_fontData.SetInitialFont(GetFont());
    m_fontData.SetChosenFont(GetFont());
    m_fontData.SetColour(GetForegroundColour());
    m_sampleText = wxT("abcdeABCDE");

    SetInitialSize(size);
}

wxSize wxFontSelectorCtrl::DoGetBestSize() const
{
    return GetSize();
}

void wxFontSelectorCtrl::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    wxRect rect = GetClientRect();

    int topMargin = 2;
    int leftMargin = 2;

    dc.SetFont(m_fontData.GetChosenFont());
    wxCoord width, height;
    dc.GetTextExtent(m_sampleText, & width, & height);

    int x = wxMax(leftMargin, ((rect.GetWidth() - width) / 2)) ;
    int y = wxMax(topMargin, ((rect.GetHeight() - height) / 2)) ;

    dc.SetBackgroundMode(wxTRANSPARENT);

    if (m_textBackgroundColour.IsOk())
    {
        wxPen pen(m_textBackgroundColour);
        wxBrush brush(m_textBackgroundColour);
        dc.SetPen(pen);
        dc.SetBrush(brush);
        dc.DrawRectangle(x, y, width, height);
    }

    dc.SetTextForeground(m_fontData.GetColour());
    dc.DrawText(m_sampleText, x, y);
    dc.SetFont(wxNullFont);
}

void wxFontSelectorCtrl::OnMouseEvent(wxMouseEvent& event)
{
    if (event.LeftDown())
    {
        wxWindow* parent = GetParent();
        while (parent != NULL && !parent->IsKindOf(CLASSINFO(wxDialog)) && !parent->IsKindOf(CLASSINFO(wxFrame)))
            parent = parent->GetParent();
        wxFontDialog *dialog = new wxFontDialog(parent, m_fontData);
        dialog->SetTitle(_("Please choose a font"));
        if (dialog->ShowModal() == wxID_OK)
        {
            m_fontData = dialog->GetFontData();
            m_fontData.SetInitialFont(dialog->GetFontData().GetChosenFont());
        }
        dialog->Destroy();
        Refresh();

        wxFontSelectorCtrlEvent event(wxEVT_COMMAND_FONT_SELECTION_CHANGED, GetId());
        GetEventHandler()->ProcessEvent(event);
    }
}

IMPLEMENT_DYNAMIC_CLASS(wxFontSelectorValidator, wxValidator)

BEGIN_EVENT_TABLE(wxFontSelectorValidator, wxValidator)
END_EVENT_TABLE()

wxFontSelectorValidator::wxFontSelectorValidator(wxFontData *val)
{
    Init();

    m_fontDataValue = val ;
}

wxFontSelectorValidator::wxFontSelectorValidator(wxFont *fontVal, wxColour* colourVal)
{
    Init();

    m_fontValue = fontVal ;
    m_colourValue = colourVal ;
}

wxFontSelectorValidator::wxFontSelectorValidator(int* pointSize, int* family, int* weight, int* style, bool* underlined, wxString* faceName)
{
    Init();

    m_pointSize = pointSize;
    m_family = family;
    m_weight = weight;
    m_style = style;
    m_underlined = underlined;
    m_faceName = faceName;
}

wxFontSelectorValidator::wxFontSelectorValidator(const wxFontSelectorValidator& val)
{
    Copy(val);
}

void wxFontSelectorValidator::Init()
{
    m_fontDataValue = NULL;
    m_fontValue = NULL;
    m_colourValue = NULL;
    m_pointSize = NULL;
    m_family = NULL;
    m_weight = NULL;
    m_style = NULL;
    m_underlined = NULL;
    m_faceName = NULL;
}

bool wxFontSelectorValidator::Copy(const wxFontSelectorValidator& val)
{
    wxValidator::Copy(val);

    m_fontDataValue = val.m_fontDataValue ;
    m_fontValue = val.m_fontValue ;
    m_colourValue = val.m_colourValue ;

    m_pointSize = val.m_pointSize;
    m_family = val.m_family;
    m_weight = val.m_weight;
    m_style = val.m_style;
    m_underlined = val.m_underlined;
    m_faceName = val.m_faceName;

    return TRUE;
}

wxFontSelectorValidator::~wxFontSelectorValidator()
{
}

// Called when the value in the window must be validated.
// This function can pop up an error message.
bool wxFontSelectorValidator::Validate(wxWindow *parent)
{
    if( !CheckValidator() )
        return FALSE;

    wxFontSelectorCtrl* control = wxDynamicCast(m_validatorWindow, wxFontSelectorCtrl);
    wxSpinCtrl* spinCtrl = wxDynamicCast(m_validatorWindow, wxSpinCtrl) ;

    if (control)
    {
        // If window is disabled, simply return
        if ( !control->IsEnabled() )
            return TRUE;

        if ((m_fontDataValue && !m_fontDataValue->GetChosenFont().Ok()) ||
            (m_fontValue && !m_fontValue->Ok()))
        {
            wxString errormsg(_("The font is invalid."));

            wxMessageBox(errormsg, _("Validation conflict"),
                wxOK | wxICON_EXCLAMATION, parent);
            return FALSE;
        }
        if (m_colourValue && !m_colourValue->Ok())
        {
            wxString errormsg(_("The colour is invalid."));

            wxMessageBox(errormsg, _("Validation conflict"),
                wxOK | wxICON_EXCLAMATION, parent);
            return FALSE;
        }
    }

    if (spinCtrl)
    {
        // If window is disabled, simply return
        if ( !control->IsEnabled() )
            return TRUE;
    }

    return TRUE;
}

// Called to transfer data to the window
bool wxFontSelectorValidator::TransferToWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxFontSelectorCtrl* control = wxDynamicCast(m_validatorWindow, wxFontSelectorCtrl);
    wxSpinCtrl* spinCtrl = wxDynamicCast(m_validatorWindow, wxSpinCtrl) ;

    if (control)
    {
        if (m_fontDataValue)
            control->SetFontData(* m_fontDataValue);
        if (m_fontValue)
        {
            wxFontData fontData = control->GetFontData();
            fontData.SetChosenFont(* m_fontValue);
            fontData.SetInitialFont(* m_fontValue);
            control->SetFontData(fontData);
        }
        if (m_pointSize || m_family || m_weight || m_style || m_underlined || m_faceName)
        {
            int pointSize = 12;
            wxFontFamily family = wxFONTFAMILY_DEFAULT;
            wxFontStyle style = wxFONTSTYLE_NORMAL;
            wxFontWeight weight = wxFONTWEIGHT_NORMAL;
            bool underlined = false;
            wxString faceName ;
            
            if (m_pointSize)
                pointSize = *m_pointSize;
            if (m_family)
                family = (wxFontFamily) *m_family;
            if (m_style)
                style = (wxFontStyle) *m_style;
            if (m_weight)
                weight = (wxFontWeight) *m_weight;
            if (m_underlined)
                underlined = *m_underlined;
            if (m_faceName)
                faceName = *m_faceName;
            
            wxFont font(pointSize, family, style, weight, underlined, faceName);
            
            wxFontData fontData = control->GetFontData();
            fontData.SetChosenFont(font);
            fontData.SetInitialFont(font);
            control->SetFontData(fontData);
        }
        if (m_colourValue)
        {
            wxFontData fontData = control->GetFontData();
            fontData.SetColour(* m_colourValue);
            control->SetFontData(fontData);
        }

        control->Refresh();
    }
    else if (spinCtrl)
    {
        if (m_fontValue)
            spinCtrl->SetValue(m_fontValue->GetPointSize());
    }

    return TRUE;
}

// Called to transfer data to the window
bool wxFontSelectorValidator::TransferFromWindow(void)
{
    if( !CheckValidator() )
        return FALSE;

    wxFontSelectorCtrl* control = wxDynamicCast(m_validatorWindow, wxFontSelectorCtrl);
    wxSpinCtrl* spinCtrl = wxDynamicCast(m_validatorWindow, wxSpinCtrl) ;

    if (control)
    {
        if (m_fontDataValue)
            (* m_fontDataValue) = control->GetFontData() ;
        if (m_fontValue)
            (* m_fontValue) = control->GetFontData().GetChosenFont();
        if (m_pointSize || m_family || m_weight || m_style || m_underlined || m_faceName)
        {
            wxFont font = control->GetFontData().GetChosenFont();
            
            if (m_pointSize)
                (*m_pointSize) = font.GetPointSize();
            if (m_family)
                (*m_family) = font.GetFamily();
            if (m_style)
                (*m_style) = font.GetStyle();
            if (m_weight)
                (*m_weight) = font.GetWeight();
            if (m_underlined)
                (*m_underlined) = font.GetUnderlined();
            if (m_faceName)
                (*m_faceName) = font.GetFaceName();
        }
        if (m_colourValue)
        {
            wxFontData fontData(control->GetFontData());
            (* m_colourValue) = fontData.GetColour();
        }
    }
    else if (spinCtrl)
    {
        if (m_fontValue)
            m_fontValue->SetPointSize(spinCtrl->GetValue());
    }

    return TRUE;
}
