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

#include "pch/pch.h"

#include "fileutils/fileutils.h"
#include "language/applocale.h"

IMPLEMENT_CLASS(wxAppLocale, wxObject)

// Constructor.
wxAppLocale::wxAppLocale()
{
    Init();
}

// Destructor.
wxAppLocale::~wxAppLocale()
{
}

// Initialisation
void wxAppLocale::Init()
{
    m_language = wxLANGUAGE_ENGLISH_UK;
    m_fallbackLocaleName = wxT("en_GB");
}

// Find supported languages
bool wxAppLocale::FindSupportedLanguages(const wxString& appDataDir)
{
    m_languages.Clear();

    // Set up the languages
    int i;
    for (i = wxLANGUAGE_UNKNOWN; i < (int) wxLANGUAGE_USER_DEFINED; i++)
    {
        const wxLanguageInfo* info = wxLocale::GetLanguageInfo((wxLanguage) i);
        if (info)
        {
            wxString name = info->Description;
            wxString canonicalName = info->CanonicalName;
            
            // Don't register wxLANGUAGE_ENGLISH since we already have wxLANGUAGE_ENGLISH_UK
            if (!name.IsEmpty() && (i != wxLANGUAGE_ENGLISH))
            {
                bool dirExists = false;
                if (!canonicalName.IsEmpty())
                {
                    wxString path = FileUtilities::AppendPaths(appDataDir, canonicalName);
                    dirExists = wxDirExists(path);
                }
                
                if ((((wxLanguage) i) == wxLANGUAGE_ENGLISH_UK || dirExists) && m_languages.Index(name) == wxNOT_FOUND)
                    m_languages.Add(name);
            }
        }
    }

    return true;
}

/// Initialize language
bool wxAppLocale::Initialize(const wxString& language, const wxString appDataDir, const wxString& appCatalogPrefix)
{
    FindSupportedLanguages(appDataDir);

    wxLanguage lang = wxLANGUAGE_UNKNOWN;

    // Change the locale if not English and is in the found list of languages.
    // Hm, probably we should still change the locale to English because
    // the default locale may be different for others.
    // OTOH, if we only have UK English, won't this set other aspects of
    // the locale for US users?
    if (/* language != wxT("English") && */ m_languages.Index(language) != wxNOT_FOUND)
    {
        const wxLanguageInfo* info = wxLocale::FindLanguageInfo(language);
        if (info)
        {
            lang = (wxLanguage) info->Language;
        }
    }

    // If it's not initialised already, use the current system language.
    if (lang == wxLANGUAGE_UNKNOWN)
        lang = (wxLanguage) wxLocale::GetSystemLanguage();
    if (lang == wxLANGUAGE_UNKNOWN)
        lang = wxLANGUAGE_ENGLISH_UK;

#if 0
    wxLogError(wxString::Format(wxT("Language is %d"), (int) lang));
    {
        int defaultLang = wxLocale::GetSystemLanguage();
        wxString systemEncoding = wxLocale::GetSystemEncodingName();
        const wxLanguageInfo* info = wxLocale::GetLanguageInfo(defaultLang);
        if (info)
        {
            wxLogError(wxString::Format(wxT("Default language is %d (%s). System encoding is %s."), (int) defaultLang, info->CanonicalName.c_str(), systemEncoding.c_str()));
        }
        else
        {
            wxLogError(wxT("Could not get info for default language."));
        }
    }
#endif

    {
        
#ifndef __WXDEBUG__
        wxLogNull logNull;
#endif
        m_locale.AddCatalogLookupPathPrefix(appDataDir);            

        if (m_locale.Init(lang))
        {
            m_locale.AddCatalog(appCatalogPrefix);
        }
        else
        {
            // wxLogError(wxString::Format(wxT("Could not initialise locale for language %d. Trying system locale."), (int) lang));
            lang = (wxLanguage) wxLocale::GetSystemLanguage();

            m_locale.AddCatalogLookupPathPrefix(FileUtilities::AppendPaths(appDataDir, m_fallbackLocaleName));
            if (m_locale.Init(lang))
            {
               m_locale.AddCatalog(appCatalogPrefix);
            }
            // else
            //   wxLogError(wxString::Format(wxT("Could not initialise locale for language %d either."), (int) lang));
        }
        
        m_language = lang;
    }

    return true;
}

/// Get the current locale name
wxString wxAppLocale::GetCurrentLocaleName() const
{
    wxString canonicalName = m_fallbackLocaleName;
    if (m_locale.IsOk())
    {
        canonicalName = m_locale.GetCanonicalName();
    }
    return canonicalName;
}

/// Find the full path for a file under the canonical directory;
/// if not found, try the fallback directory.
wxString wxAppLocale::GetValidCanonicalPathFile(const wxString& appDataDir, const wxString& filename) const
{
    wxString canonicalPath = FileUtilities::AppendPaths(appDataDir, GetCurrentLocaleName());
    if (!wxDirExists(canonicalPath))
    {
        canonicalPath = FileUtilities::AppendPaths(appDataDir, m_fallbackLocaleName);
    }

    wxString fullPath = FileUtilities::AppendPaths(canonicalPath, filename);
    if (!wxFileExists(fullPath))
    {
        canonicalPath = FileUtilities::AppendPaths(appDataDir, m_fallbackLocaleName);
        fullPath = FileUtilities::AppendPaths(canonicalPath, filename);
    }

    return fullPath;
}
