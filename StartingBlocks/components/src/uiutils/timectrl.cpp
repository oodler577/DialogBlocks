/////////////////////////////////////////////////////////////////////////////
// Name:        timectrl.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     18/01/2014 14:24:32
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

#include "uiutils/uiutils.h"
#include "uiutils/timectrl.h"
#include "datautils/datautils.h"

/*
 * wxTimeCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTimeCtrl, wxControl )

/*
 * wxTimeCtrl event table definition
 */

BEGIN_EVENT_TABLE( wxTimeCtrl, wxControl )

////@begin wxTimeCtrl event table entries
    EVT_SIZE( wxTimeCtrl::OnSize )
////@end wxTimeCtrl event table entries

END_EVENT_TABLE()


/*
 * wxTimeCtrl constructors
 */

wxTimeCtrl::wxTimeCtrl()
{
    Init();
}

wxTimeCtrl::wxTimeCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxTimeCtrl creator
 */

bool wxTimeCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxControl::Create(parent, id, pos, size, style);
    CreateControls();
    
    GetSizer()->Fit(this);
    
    return true;
}

/*
 * wxTimeCtrl destructor
 */

wxTimeCtrl::~wxTimeCtrl()
{
////@begin wxTimeCtrl destruction
////@end wxTimeCtrl destruction
}

/*
 * Member initialisation
 */

void wxTimeCtrl::Init()
{
////@begin wxTimeCtrl member initialisation
    m_hourCtrl = NULL;
    m_minCtrl = NULL;
    m_secondsCtrl = NULL;
////@end wxTimeCtrl member initialisation
}

/*
 * Control creation for wxTimeCtrl
 */

void wxTimeCtrl::CreateControls()
{    
////@begin wxTimeCtrl content construction
    wxTimeCtrl* itemControl1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
    itemControl1->SetSizer(itemBoxSizer2);

    m_hourCtrl = new wxSpinCtrl( itemControl1, wxID_ANY, wxT("0"), wxDefaultPosition, wxSize(45, -1), wxSP_ARROW_KEYS, 0, 10000, 0 );
    itemBoxSizer2->Add(m_hourCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemControl1, wxID_STATIC, _(":"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText4, 0, wxALIGN_CENTER_VERTICAL, 5);

    m_minCtrl = new wxSpinCtrl( itemControl1, wxID_ANY, wxT("0"), wxDefaultPosition, wxSize(45, -1), wxSP_ARROW_KEYS, 0, 59, 0 );
    itemBoxSizer2->Add(m_minCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemControl1, wxID_STATIC, _(":"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText6, 0, wxALIGN_CENTER_VERTICAL, 5);

    m_secondsCtrl = new wxTextCtrl( itemControl1, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(45, -1), 0 );
    itemBoxSizer2->Add(m_secondsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);

////@end wxTimeCtrl content construction

    // Make the text controls font-independent
    wxFont font = m_hourCtrl->GetFont();
    wxClientDC dc(this);
    dc.SetFont(font);
    int charWidth = dc.GetCharWidth();
    //int charHeight = dc.GetCharHeight();
    
    //int ctrlHeight = charHeight * 1.2;
    int extraCtrlWidth = HiDPI::Scale(4, this);
    int upDownWidth = HiDPI::Scale(6, this);
    
    m_hourCtrl->SetSize(charWidth*2 + extraCtrlWidth + upDownWidth, -1);
    m_minCtrl->SetSize(charWidth*2 + extraCtrlWidth + upDownWidth, -1);
    m_secondsCtrl->SetSize(charWidth*6 + extraCtrlWidth, -1);
    
    SetTime(0.0);
}

wxSize wxTimeCtrl::DoGetBestSize() const
{
    return wxWindow::DoGetBestSize();
}

// set the window size and/or position
void wxTimeCtrl::SetSize(int x, int y, int width, int height, int sizeFlags)
{
    wxControl::SetSize(x, y, width, height, sizeFlags);
}

/*
 * Should we show tooltips?
 */

bool wxTimeCtrl::ShowToolTips()
{
    return true;
}

// Sets the time in seconds
void wxTimeCtrl::SetTime(double t)
{
    int hours = (int) (t / 3600);
    int minutes = (int) ((t - (hours * 3600)) / 60);
    double seconds = t - (hours * 3600) - (minutes * 60);
    
    m_hourCtrl->SetValue(hours /* wxString::Format(wxT("%d"), hours) */);
    m_minCtrl->SetValue(minutes /* wxString::Format(wxT("%d"), minutes) */);
    m_secondsCtrl->SetValue(wxString::Format(wxT("%06.03f"), seconds));
}

// Gets the time in seconds
double wxTimeCtrl::GetTime() const
{
    int hours = m_hourCtrl->GetValue();
    int mins = m_minCtrl->GetValue();
    double seconds = DataUtilities::LocaleIndependentStringToDouble(m_secondsCtrl->GetValue());
    return (hours * 3600) + (mins * 60) + seconds;
}

/*
 * wxEVT_SIZE event handler for ID_TIMECTRL
 */

void wxTimeCtrl::OnSize( wxSizeEvent& event )
{
    Layout();
}

IMPLEMENT_DYNAMIC_CLASS(wxTimeCtrlValidator, wxValidator)

BEGIN_EVENT_TABLE(wxTimeCtrlValidator, wxValidator)
END_EVENT_TABLE()

wxTimeCtrlValidator::wxTimeCtrlValidator(double *t)
{
    Init();

    m_time = t;
}

wxTimeCtrlValidator::wxTimeCtrlValidator(const wxTimeCtrlValidator& val)
{
    Copy(val);
}

void wxTimeCtrlValidator::Init()
{
    m_time = NULL;
}

bool wxTimeCtrlValidator::Copy(const wxTimeCtrlValidator& val)
{
    wxValidator::Copy(val);

    m_time = val.m_time;

    return true;
}

wxTimeCtrlValidator::~wxTimeCtrlValidator()
{
}

// Called when the value in the window must be validated.
// This function can pop up an error message.
bool wxTimeCtrlValidator::Validate(wxWindow *parent)
{
    if( !CheckValidator() )
        return false;

    wxTimeCtrl* control = wxDynamicCast(m_validatorWindow, wxTimeCtrl);

    if (control)
    {
        // If window is disabled, simply return
        if ( !control->IsEnabled() )
            return true;
    }

    return true;
}

// Called to transfer data to the window
bool wxTimeCtrlValidator::TransferToWindow(void)
{
    if( !CheckValidator() )
        return false;

    wxTimeCtrl* control = wxDynamicCast(m_validatorWindow, wxTimeCtrl);

    if (control && m_time)
        control->SetTime(*m_time);

    return true;
}

// Called to transfer data to the window
bool wxTimeCtrlValidator::TransferFromWindow(void)
{
    if( !CheckValidator() )
        return false;

    wxTimeCtrl* control = wxDynamicCast(m_validatorWindow, wxTimeCtrl);

    if (control && m_time)
        (*m_time) = control->GetTime();

    return true;
}

#if 0
/*
 * Get bitmap resources
 */

wxBitmap wxTimeCtrl::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTimeCtrl bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTimeCtrl bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxTimeCtrl::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTimeCtrl icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTimeCtrl icon retrieval
}
#endif
