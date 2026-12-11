/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_view.h
// Purpose:     Book player framework - view classes
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_VIEW_H_
#define _BKP_VIEW_H_

/*!
 * Includes
 */

#include "wx/treectrl.h"
// #include "wx/dynarray.h"

#include "bookplayer/bkp_book.h"

/*!
 * Styles, identifiers and types
 */

#define wxBKP_ID_BASE               20000

// Navigation command identifiers

#define wxBKP_ID_NEXT_SECTION       wxBKP_ID_BASE
#define wxBKP_ID_PREVIOUS_SECTION   wxBKP_ID_BASE + 1
#define wxBKP_ID_BOOK_START         wxBKP_ID_BASE + 2
#define wxBKP_ID_BOOK_END           wxBKP_ID_BASE + 3
#define wxBKP_ID_SECTION_START      wxBKP_ID_BASE + 4
#define wxBKP_ID_SECTION_END        wxBKP_ID_BASE + 5
#define wxBKP_ID_NEXT_SENTENCE      wxBKP_ID_BASE + 6
#define wxBKP_ID_PREVIOUS_SENTENCE  wxBKP_ID_BASE + 7
#define wxBKP_ID_NEXT_PARAGRAPH     wxBKP_ID_BASE + 8
#define wxBKP_ID_PREVIOUS_PARAGRAPH wxBKP_ID_BASE + 9
#define wxBKP_ID_NEXT_WORD          wxBKP_ID_BASE + 10
#define wxBKP_ID_PREVIOUS_WORD      wxBKP_ID_BASE + 11
#define wxBKP_ID_BACK               wxBKP_ID_BASE + 12
#define wxBKP_ID_FORWARD            wxBKP_ID_BASE + 13

// Other commands

#define wxBKP_ID_CYCLE_TEXT_SIZE    wxBKP_ID_BASE + 14
#define wxBKP_ID_CYCLE_COLOURS      wxBKP_ID_BASE + 15
#define wxBKP_ID_PLAY               wxBKP_ID_BASE + 16
#define wxBKP_ID_PAUSE              wxBKP_ID_BASE + 17
#define wxBKP_ID_STOP               wxBKP_ID_BASE + 18
#define wxBKP_ID_SPEECH_SETTINGS    wxBKP_ID_BASE + 19

typedef enum {
    wxBKP_SPEECH_STATUS_OFF,
    wxBKP_SPEECH_STATUS_PLAYING
} wxBookPlayerSpeechStatus;

/**
    @class wxBookPlayerView
    The view which coordinates navigation, page loading etc.
 */

class wxBookPlayerOutlineData;
class wxBookPlayerOutlineCtrl;
class wxBookPlayerCtrl;
class wxBookPlayerContainer;

class wxBookPlayerView: public wxEvtHandler
{
    DECLARE_CLASS(wxBookPlayerView)
    DECLARE_EVENT_TABLE()
public:
    wxBookPlayerView() { Init(); }
    ~wxBookPlayerView();

    void Init() { m_book = NULL; m_bookCtrl = NULL; }

    /// Respond to outline selection change
    virtual bool OnOutlineSelChanged(wxBookPlayerOutlineData& data);

    /// Navigate in the required direction
    virtual bool Navigate(wxBookPlayerNavigation direction);

    /// Can we navigate in the required direction?
    /// This may return true because either we reached the end or start,
    /// or because this kind of navigation is not suppported by the content.
    virtual bool CanNavigate(wxBookPlayerNavigation direction) const;

    /// Populate the outline
    virtual bool PopulateOutline(wxBookPlayerOutlineCtrl* outline);

    /// Clear the outline
    virtual bool ClearOutline(wxBookPlayerOutlineCtrl* outline);

    /// Add a section to the outline
    virtual bool AddOutlineSection(wxBookPlayerOutlineCtrl* outline, wxBookPlayerSection* section);

    /// Show initial page. By default, shows the first page.
    virtual bool ShowInitialPage(wxBookPlayerCtrl* ctrl);

    /// Play this section
    virtual bool PlaySection(wxBookPlayerSection* section);

    /// Play the next section if need to
    virtual bool CheckPlayNextSection();

    /// Show the given section of this book
    virtual bool ShowLocation(wxBookPlayerBook& book, const wxBookPlayerSection& section, bool addToHistory = true);

    /// Stop speaking if playing or paused, and don't go to the next section.
    virtual bool Stop();

    /// Get book
    wxBookPlayerBook* GetBook() const { return m_book; }

    /// Set book
    void SetBook(wxBookPlayerBook* book) { m_book = book; }

    /// Get current section
    wxString GetCurrentSection() const { return m_currentSection; }

    /// Set current section
    void SetCurrentSection(const wxString& currentSection) { m_currentSection = currentSection; }

    /// Get book control
    wxBookPlayerCtrl* GetBookCtrl() const { return m_bookCtrl; }

    /// Set book control
    void SetBookCtrl(wxBookPlayerCtrl* ctrl) { m_bookCtrl = ctrl; }

    /// Get container, if any
    virtual wxBookPlayerContainer* GetContainerWindow() const;

    /// Clear temporary file
    void ClearTempFile();

    /// Respond to 'play' event
    void OnPlay(wxCommandEvent& event);
    void OnUpdatePlay(wxUpdateUIEvent& event);

    /// Respond to 'stop' event
    void OnStop(wxCommandEvent& event);
    void OnUpdateStop(wxUpdateUIEvent& event);

    /// Respond to 'home' event
    void OnHome(wxCommandEvent& event);
    void OnUpdateHome(wxUpdateUIEvent& event);

    /// Respond to 'next section' event
    void OnNextSection(wxCommandEvent& event);
    void OnUpdateNextSection(wxUpdateUIEvent& event);

    /// Respond to 'previous section' event
    void OnPreviousSection(wxCommandEvent& event);
    void OnUpdatePreviousSection(wxUpdateUIEvent& event);

    /// Respond to 'back' event
    void OnBack(wxCommandEvent& event);
    void OnUpdateBack(wxUpdateUIEvent& event);

    /// Respond to 'forward' event
    void OnForward(wxCommandEvent& event);
    void OnUpdateForward(wxUpdateUIEvent& event);

    /// Do idle processing
    void OnIdle(wxIdleEvent& event);

protected:
    wxBookPlayerBook*   m_book;
    wxBookPlayerCtrl*   m_bookCtrl;
    wxString            m_currentSection;
    wxString            m_speechFilename;
};

/**
    @class wxBookPlayerOutlineData
    This wraps up each pointer to the book section
 */

class wxBookPlayerOutlineData: public wxTreeItemData
{
public:
    wxBookPlayerOutlineData(wxBookPlayerSection* section, wxBookPlayerBook* book) { m_section = section; m_book = book; }

    wxBookPlayerSection* GetSection() const { return m_section; }
    void SetSection(wxBookPlayerSection* section) { m_section = section; }

    wxBookPlayerBook* GetBook() const { return m_book; }
    void SetBook(wxBookPlayerBook* book) { m_book = book; }
protected:
    wxBookPlayerSection* m_section;
    wxBookPlayerBook* m_book;
};


#endif
    // _BKP_VIEW_H_
