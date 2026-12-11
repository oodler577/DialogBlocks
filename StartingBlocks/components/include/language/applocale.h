/////////////////////////////////////////////////////////////////////////////
// Name:        applocale.h
// Purpose:     Locale-related helper class
// Author:      Julian Smart
// Modified by:
// Created:     2008-12-05
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _APPLOCALE_H_
#define _APPLOCALE_H_

#include "wx/intl.h"

/*!
 * wxAppLocale defines extra language handling functionality
 */

class wxAppLocale: public wxObject
{
    DECLARE_CLASS(wxAppLocale)
public:

    // Constructor.
    wxAppLocale();

    // Destructor.
    ~wxAppLocale();

    // Initialisation
    void Init();

// Accessors

    // Set the application directory.
    void SetAppDir(const wxString& appDir ) { m_appDir = appDir; }

    // Returns the application directory.
    wxString GetAppDir() const { return m_appDir; }

    // Set the language
    void SetLanguage(int lang) { m_language = lang; }

    // Returns the language
    int GetLanguage() const { return m_language; }

    // Set the fallback locale
    void SetFallbackLocaleName(const wxString& fallbackLocaleName) { m_fallbackLocaleName = fallbackLocaleName; }

    // Returns the fallback locale
    const wxString& GetFallbackLocaleName() const { return m_fallbackLocaleName; }

    // Set the supported languages
    void SetLanguages(const wxArrayString& languages) { m_languages = languages; }

    // Returns the supported languages
    const wxArrayString& GetLanguages() const { return m_languages; }
    wxArrayString& GetLanguages() { return m_languages; }

    // Returns the locale
    const wxLocale& GetLocale() const { return m_locale; }
    wxLocale& GetLocale() { return m_locale; }

// Operations

    // Find supported languages
    bool FindSupportedLanguages(const wxString& appDataDir);

    /// Initialize language
    bool Initialize(const wxString& language, const wxString appDataDir, const wxString& appCatalogPrefix);

    /// Get the current locale name
    wxString GetCurrentLocaleName() const;

    /// Find the full path for a file under the canonical directory;
    /// if not found, try the fallback directory.
    wxString GetValidCanonicalPathFile(const wxString& appDataDir, const wxString& filename) const;

protected:
    wxString        m_appDir;
    wxLocale        m_locale;
    int             m_language;
    wxArrayString   m_languages;
    wxString        m_fallbackLocaleName;
};

#endif
 // _APPLOCALE_H_

