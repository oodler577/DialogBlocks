/////////////////////////////////////////////////////////////////////////////
// Name:        translatedvalidator.h
// Purpose:     Validator displaying translated strings, but using
//              untranslated ones.
// Author:      Julian Smart
// Modified by:
// Created:     2002-04-17
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _TRANSLATEDVALIDATOR_H_
#define _TRANSLATEDVALIDATOR_H_

#include "wx/validate.h"

/*
 * A validator that shows translated values but associates the
 * original values with the variable. E.g. shows
 * Color but actually stores Colour.
 * This only works when you have a fixed number of strings,
 * i.e. only wxListBox, wxChoice for now.
 */

class wxGenericTranslatedValidator: public wxValidator
{
DECLARE_CLASS(wxGenericTranslatedValidator)
public:
  wxGenericTranslatedValidator(bool* val);
  wxGenericTranslatedValidator(int* val);
  wxGenericTranslatedValidator(wxString* val, const wxArrayString& untranslatedStrings);
  wxGenericTranslatedValidator(wxArrayInt* val);
  wxGenericTranslatedValidator(const wxGenericTranslatedValidator& copyFrom);

  ~wxGenericTranslatedValidator();

  // Make a clone of this validator (or return NULL) - currently necessary
  // if you're passing a reference to a validator.
  // Another possibility is to always pass a pointer to a new validator
  // (so the calling code can use a copy constructor of the relevant class).
  virtual wxObject *Clone() const { return new wxGenericTranslatedValidator(*this); }
  bool Copy(const wxGenericTranslatedValidator& val);

  // Called when the value in the window must be validated.
  // This function can pop up an error message.
  virtual bool Validate(wxWindow * WXUNUSED(parent)) { return TRUE; }

  // Called to transfer data to the window
  virtual bool TransferToWindow();

  // Called to transfer data to the window
  virtual bool TransferFromWindow();

protected:
  void Initialize();

  bool*       m_pBool;
  int*        m_pInt;
  wxString*   m_pString;
  wxArrayInt* m_pArrayInt;
  wxArrayString m_untranslatedStrings;

private:
// Cannot use
//  DECLARE_NO_COPY_CLASS(wxGenericTranslatedValidator)
// because copy constructor is explicitly declared above;
// but no copy assignment operator is defined, so declare
// it private to prevent the compiler from defining it:
    wxGenericTranslatedValidator& operator=(const wxGenericTranslatedValidator&);
};

#endif
    // _TRANSLATEDVALIDATOR_H_

