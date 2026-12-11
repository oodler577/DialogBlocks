/////////////////////////////////////////////////////////////////////////////
// Name:        floatvalidator.cpp
// Purpose:     wxFloatValidator class
// Author:      Julian Smart
// Modified by:
// Created:     2010-04-25
// RCS-ID:
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "datautils/floatvalidator.h"

IMPLEMENT_CLASS(wxFloatValidator, wxValidator)

wxFloatValidator::wxFloatValidator(float *val)
{
    Initialize();
    m_pFloat = val;
}

wxFloatValidator::wxFloatValidator(double *val)
{
    Initialize();
    m_pDouble = val;
}

wxFloatValidator::wxFloatValidator(const wxFloatValidator& val)
    : wxValidator()
{
    Copy(val);
}

bool wxFloatValidator::Copy(const wxFloatValidator& val)
{
    wxValidator::Copy(val);

    m_pFloat = val.m_pFloat;
    m_pDouble = val.m_pDouble;

    return true;
}

// Called to transfer data to the window
bool wxFloatValidator::TransferToWindow(void)
{
    if ( !m_validatorWindow )
        return false;

#if wxUSE_STATTEXT
    if (m_validatorWindow->IsKindOf(CLASSINFO(wxStaticText)) )
    {
        wxStaticText* pControl = (wxStaticText*) m_validatorWindow;
        if (m_pDouble)
        {
            wxString label = wxString::Format(wxT("%.2f"), (float) * m_pDouble);
            pControl->SetLabel(label) ;
            return true;
        }
        else if (m_pFloat)
        {
            wxString label = wxString::Format(wxT("%.2f"), * m_pFloat);
            pControl->SetLabel(label) ;
            return true;
        }
    } else
#endif
#if wxUSE_TEXTCTRL
    if (m_validatorWindow->IsKindOf(CLASSINFO(wxTextCtrl)) )
    {
        wxTextCtrl* pControl = (wxTextCtrl*) m_validatorWindow;
        if (m_pDouble)
        {
            wxString label = wxString::Format(wxT("%.2f"), (float) * m_pDouble);
            pControl->SetValue(label) ;
            return true;
        }
        else if (m_pFloat)
        {
            wxString label = wxString::Format(wxT("%.2f"), * m_pDouble);
            pControl->SetValue(label);
            return true;
        }
    } else
#endif
        ;   // to match the last 'else' above

  // unrecognized control, or bad pointer
  return false;
}

// Called to transfer data from the window
bool wxFloatValidator::TransferFromWindow(void)
{
    if ( !m_validatorWindow )
        return false;

#if wxUSE_TEXTCTRL
    if (m_validatorWindow->IsKindOf(CLASSINFO(wxTextCtrl)) )
    {
        wxTextCtrl* pControl = (wxTextCtrl*) m_validatorWindow;
        if (m_pFloat || m_pDouble)
        {
            double val = 0.0;
            pControl->GetValue().ToDouble(& val);
            if (m_pFloat)
                (*m_pFloat) = (float) val;
            else if (m_pDouble)
                (*m_pDouble) = val;

            return true;
        }
    } else
#endif

    // unrecognized control, or bad pointer
        return false;

    return false;
}

/*
  Called by constructors to initialize ALL data members
*/
void wxFloatValidator::Initialize()
{
    m_pDouble = NULL;
    m_pFloat = NULL;
}
