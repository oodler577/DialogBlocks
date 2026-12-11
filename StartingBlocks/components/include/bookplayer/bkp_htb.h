/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_htb.h
// Purpose:     Book player framework - HTB content provider
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_HTB_H_
#define _BKP_HTB_H_

/*!
 * Includes
 */

#include "bookplayer/bkp_book.h"

/*
 * Forward declarations
 */

class wxTTSSimpleHtmlTag;

/**
    @class wxBookPlayerContentProviderHTB
 */

class wxBookPlayerContentProviderHTB: public wxBookPlayerContentProvider
{    
    DECLARE_CLASS( wxBookPlayerContentProviderHTB )

public:
// Constructors

    wxBookPlayerContentProviderHTB(const wxString& name = wxEmptyString) { Init(); m_name = name; }
    ~wxBookPlayerContentProviderHTB() {}

// Operations

    /// Member initialisation
    void Init() {}

    /// Copy
    void Copy(const wxBookPlayerContentProviderHTB& provider) { m_name = provider.m_name; }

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

    wxTTSSimpleHtmlTag* ParseHHC(wxTTSSimpleHtmlTag* tag, wxBookPlayerSection* sectionParent);
};

#endif
    // _BKP_HTB_H_
