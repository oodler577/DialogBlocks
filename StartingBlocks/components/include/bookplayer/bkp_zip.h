/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_zip.h
// Purpose:     Book player framework - ZIP content provider
//              for viewing contents of arbitrary zip files, such as Epub
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_ZIP_H_
#define _BKP_ZIP_H_

/*!
 * Includes
 */

#include "bookplayer/bkp_book.h"

class ebElement;

/*
 * Forward declarations
 */

/**
    @class wxBookPlayerContentProviderZIP
 */

class wxBookPlayerContentProviderZIP: public wxBookPlayerContentProvider
{    
    DECLARE_CLASS( wxBookPlayerContentProviderZIP )

public:
// Constructors

    wxBookPlayerContentProviderZIP(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    ~wxBookPlayerContentProviderZIP() {}

// Operations

    /// Member initialisation
    void Init() {}

    /// Copy
    void Copy(const wxBookPlayerContentProviderZIP& provider) { m_name = provider.m_name; }

    /// Returns true if this file can be handled by the provider
    virtual bool CanHandle(const wxString& filename) const;

    /// Returns an array of filters of the form HTB files (*.htb)|*.htb, and extensions
    virtual bool GetFilters(wxArrayString& filters, wxArrayString& extensions) const;

    /// Pass book location
    virtual bool LoadBook(wxBookPlayerBook& book, const wxString& location);

    /// Unload the current book
    virtual bool UnloadBook(wxBookPlayerBook& book);

    /// Pass section
    virtual bool ShowSection(wxBookPlayerBook& book, const wxBookPlayerSection& section);

    /// Return the current section as a string
    virtual wxString GetSectionText(wxBookPlayerBook& book, const wxBookPlayerSection& section);

    /// Create a view object
    virtual wxBookPlayerView* CreateView();

// Implementation

    /// The patterns that determine whether a file is a text file.
    /// Also assume a file with no extension is a text file.
    static void SetTextFilePatterns(const wxArrayString& textFilePatterns) { sm_textFilePatterns = textFilePatterns; }
    static wxArrayString GetTextFilePatterns() { return sm_textFilePatterns; }

    // More specific patterns

    static void SetHTMLFilePatterns(const wxArrayString& patterns) { sm_htmlFilePatterns = patterns; }
    static wxArrayString GetHTMLFilePatterns() { return sm_htmlFilePatterns; }

    static void SetXMLFilePatterns(const wxArrayString& patterns) { sm_xmlFilePatterns = patterns; }
    static wxArrayString GetXMLFilePatterns() { return sm_xmlFilePatterns; }

    static void SetCSSFilePatterns(const wxArrayString& patterns) { sm_cssFilePatterns = patterns; }
    static wxArrayString GetCSSFilePatterns() { return sm_cssFilePatterns; }

    static void SetJavaScriptFilePatterns(const wxArrayString& patterns) { sm_javascriptFilePatterns = patterns; }
    static wxArrayString GetJavaScriptFilePatterns() { return sm_javascriptFilePatterns; }

    /// Whether to use the STC viewer instead of wxRTC-based one
    static bool GetUseSTCViewer() { return sm_useSTCViewer; }
    static void SetUseSTCViewer(bool b) { sm_useSTCViewer = b; }

    /// Match against patterns
    static bool MatchesPatterns(const wxArrayString& patterns, const wxString& target);

    /// Returns @true if the user wants to tidy the XML
    static bool GetTidyXML() { return sm_tidyXML; }
    static void SetTidyXML(bool b) { sm_tidyXML = b; }

    /// Helpers
    static bool IsTextFile(const wxString& target) { return MatchesPatterns(sm_textFilePatterns, target); }
    static bool IsHTMLFile(const wxString& target) { return MatchesPatterns(sm_htmlFilePatterns, target); }
    static bool IsXMLFile(const wxString& target) { return MatchesPatterns(sm_xmlFilePatterns, target); }
    static bool IsCSSFile(const wxString& target) { return MatchesPatterns(sm_cssFilePatterns, target); }
    static bool IsJavaScriptFile(const wxString& target) { return MatchesPatterns(sm_javascriptFilePatterns, target); }

    /// Find a section for this part of the path at this level
    wxBookPlayerSection* FindSectionForPathFragment(const wxBookPlayerSections& sections, const wxString& path);

    /// Get/set the HTML to be used when viewing a folder - an overview of the book, if an epub
    const wxString& GetCurrentBookOverviewHTML() const { return m_currentBookOverviewHTML; }
    void SetCurrentBookOverviewHTML(const wxString& html) { m_currentBookOverviewHTML = html; }

    /// Make the HTML overview if an epub
    wxString MakeBookOverview(const wxString& filename);

    /// Output name/value to HTML
    bool OutputNameValue(wxString& html, const wxString& name, const wxString& value, int width1 = 150, int width2 = 400);

    /// Output a metadata element
    bool OutputElement(wxString& html, const ebElement& element);

    /// Extra zip file extensions to handle, perhaps temporarily e.g. htb to be examined rather than viewed
    static void SetExtraExtensions(const wxArrayString& extraExtensions) { sm_extraExtensions = extraExtensions; }

protected:
    static wxArrayString    sm_textFilePatterns;
    static wxArrayString    sm_xmlFilePatterns;
    static wxArrayString    sm_cssFilePatterns;
    static wxArrayString    sm_htmlFilePatterns;
    static wxArrayString    sm_javascriptFilePatterns;

    static wxArrayString    sm_extraExtensions;

    static bool             sm_useSTCViewer;
    static bool             sm_tidyXML;


    wxString                m_currentBookOverviewHTML;
    wxString                m_coverImageMemoryBitmap;
};

#endif
    // _BKP_ZIP_H_
