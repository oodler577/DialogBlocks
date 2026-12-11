/////////////////////////////////////////////////////////////////////////////
// Name:        encodings.h
// Purpose:     Enumerates strings and constants for language and encoding purposes
// Author:      Julian Smart
// Modified by:
// Created:     2006-01-09
// RCS-ID:      $Id: encodings.h,v 1.1 2006/01/11 17:46:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ENCODINGS_H_
#define _ENCODINGS_H_

#include "wx/wx.h"
#include "wx/fontenc.h"

/*!
 * wxEncodingEnumerator enumerates various encoding and language names
 */

class wxEncodingEnumerator
{
public:
    wxEncodingEnumerator() {}

    /// Initialise if necessary
    static void Init();

    /// Clear arrays
    static void CleanUp();

// Platform-independent encodings

    /// Returns the number of display and canonical encoding names
    static size_t GetEncodingNamesCount();

    /// Returns the encoding names
    static wxArrayString GetEncodingNames();

    /// Returns the descriptions
    static wxArrayString GetEncodingDescriptions();

    static wxString GetEncodingDescriptionForName(const wxString& name);
    static wxString GetEncodingNameForDescription(const wxString& canonicalName);

    /// Find the wxFontMapper index (but not wxFontEncoding) for the given encoding
    static size_t FindEncodingForName(const wxString& name);
    static wxString GetEncodingName(size_t i);
    static wxString GetEncodingDescription(size_t i);

// MS Windows character sets

    /// Get Windows (MS HTML Help) charset count
    static size_t GetWindowsCharsetCount();
    static wxArrayString GetWindowsCharsetNames();
    static wxArrayInt GetWindowsCharsetCodes();

    static wxString GetWindowsCharsetName(size_t i);
    static int GetWindowsCharsetCode(size_t i);

    // Get the index for name or code
    static int FindWindowsCharsetForName(const wxString& name);
    static int FindWindowsCharsetForCode(int code);

    static int GetDefaultWindowsCharsetCode();

    // Get the wxWidgets encoding name for charset
    static wxString GetEncodingForWindowsCharsetCode(int code);

    // Get the wxWidgets encoding name for language code
    // NO: totally broken, can't do it
    // static wxString GetEncodingForWindowsLanguage(int lang);

// MS Windows language

    static size_t GetWindowsLanguageCount();
    static wxArrayString GetWindowsLanguageNames();
    static wxArrayString GetWindowsLanguageISOCodes();
    static wxArrayInt GetWindowsLanguageCodes();
    static wxString GetWindowsLanguageName(size_t i);
    static wxString GetWindowsLanguageISOCode(size_t i);
    static int GetWindowsLanguageCode(size_t i);
    static int GetDefaultWindowsLanguageCode();

    // Get the index for name or code
    static int FindWindowsLanguageForName(const wxString& name);
    // Get the code (or -1) for the name
    static int FindWindowsLanguageCodeForName(const wxString& name);
    static int FindWindowsLanguageForCode(int code);

    // Get the index for the given windows language
    static int FindWindowsLanguage(int lang);

protected:
    static wxArrayString sm_WindowsCharsetNames;
    static wxArrayInt sm_WindowsCharsetCodes;
    static wxArrayString sm_WindowsCharsetEquivalentEncoding; // to map between Windows charset and wxWidgets encoding
    static wxArrayString sm_WindowsLanguageNames;
    static wxArrayString sm_WindowsLanguageISOCodes;
    static wxArrayInt sm_WindowsLanguageCodes;
};


#endif
    // _ENCODINGS_H_
