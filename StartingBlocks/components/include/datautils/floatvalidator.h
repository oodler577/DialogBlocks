/////////////////////////////////////////////////////////////////////////////
// Name:        floatvalidator.h
// Purpose:     wxFloatValidator class
// Author:      Julian Smart
// Modified by:
// Created:     2010-04-25
// RCS-ID:
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _FLOATVALIDATOR_H_
#define _FLOATVALIDATOR_H_

#include "wx/validate.h"

#if wxUSE_VALIDATORS

class WXDLLEXPORT wxFloatValidator: public wxValidator
{
DECLARE_CLASS(wxFloatValidator)
public:
  wxFloatValidator(float* val);
  wxFloatValidator(double* val);
  wxFloatValidator(const wxFloatValidator& copyFrom);

  virtual ~wxFloatValidator(){}

  // Make a clone of this validator (or return NULL) - currently necessary
  // if you're passing a reference to a validator.
  // Another possibility is to always pass a pointer to a new validator
  // (so the calling code can use a copy constructor of the relevant class).
  virtual wxObject *Clone() const { return new wxFloatValidator(*this); }
  bool Copy(const wxFloatValidator& val);

  // Called when the value in the window must be validated.
  // This function can pop up an error message.
  virtual bool Validate(wxWindow * WXUNUSED(parent)) { return true; }

  // Called to transfer data to the window
  virtual bool TransferToWindow();

  // Called to transfer data to the window
  virtual bool TransferFromWindow();

protected:
  void Initialize();

  float*       m_pFloat;
  double*      m_pDouble;

private:
// Cannot use
//  DECLARE_NO_COPY_CLASS(wxFloatValidator)
// because copy constructor is explicitly declared above;
// but no copy assignment operator is defined, so declare
// it private to prevent the compiler from defining it:
    wxFloatValidator& operator=(const wxFloatValidator&);
};

#endif
  // wxUSE_VALIDATORS

#endif
  // _FLOATVALIDATOR_H_
