/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_windows.h
// Purpose:     Book player framework - window classes
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_WINDOWS_H_
#define _BKP_WINDOWS_H_

/*
 * Includes
 */

#include "wx/treectrl.h"
#include "wx/splitter.h"
#include "wx/notebook.h"
#include "wx/html/htmlwin.h"
#include "wx/timer.h"

#include "toolbarcust/toolbarcust.h"

#include "bookplayer/bkp_book.h"
#include "bookplayer/bkp_view.h"
#include "bookplayer/bkp_outline.h"
#include "bookplayer/bkp_pagerctrl.h"

class wxTextToSpeech;
class wxTTSSpeechSettingsInfo;
//class wxBookPlayerArtProvider;

// A timer class to wake up idle processing
class wxBookPlayerCtrlWakeUpIdleTimer: public wxTimer
{
public:
    virtual void Notify();
};

/**
    @class wxBookPlayerCtrl

    The window containing outline and content.
    It also takes ownership of the wxBookPlayerView class, which
    coordinates navigation, loading pages, etc.
 */

// Add a notebook around the outline
#define wxBOOK_PLAYER_NOTEBOOK 0x1000

class wxBookPlayerCtrl: public wxSplitterWindow
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerCtrl )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxBookPlayerCtrl( ) { Init(); }
    wxBookPlayerCtrl( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );
    ~wxBookPlayerCtrl( );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Create default content window
    virtual bool CreateDefaultContentWindow();

    /// Replace the content window
    //virtual bool ReplaceContentWindow(wxWindow* win);

    /// Add a content window, such as an HTML window, to the pager control.
    bool AddContentWindow(wxWindow* win, const wxString& name, bool select = false);

    /// Find a content window by name
    wxWindow* FindContentWindow(const wxString& name) const;

    /// Create the workspace window
    virtual bool CreateWorkspaceWindow();

    /// Create the outline window
    virtual bool CreateOutlineWindow();

    /// Show the given section of this book
    bool ShowSectionInOutline(wxBookPlayerBook& book, const wxBookPlayerSection& section);

    wxWindow* GetWorkspaceCtrl() const { return m_workspaceCtrl; }
    wxBookPlayerOutlineCtrl* GetOutlineCtrl() const { return m_outlineCtrl; }

    wxNotebook* GetWorkspaceNotebookCtrl() const { return m_workspaceNotebookCtrl; }

    wxPagerCtrl* GetPagerCtrl() const { return m_pagerCtrl; }
    void SetPagerCtrl(wxPagerCtrl* win) { m_pagerCtrl = win; }

    wxTextToSpeech* GetTextToSpeech() const { return m_textToSpeech; }
    void SetTextToSpeech(wxTextToSpeech* speech) { m_textToSpeech = speech; }

    /// Get speech settings info
    wxTTSSpeechSettingsInfo* GetSpeechSettings() const { return m_textToSpeechSettings; }
    void SetSpeechSettings(wxTTSSpeechSettingsInfo* info) { m_textToSpeechSettings = info; }

    wxBookPlayerSpeechStatus GetSpeechStatus() const { return m_speechStatus; }
    void SetSpeechStatus(wxBookPlayerSpeechStatus status) { m_speechStatus = status; }

    static int GetSashPos() { return sm_sashPosition; }
    static void SetSashPos(int pos) { sm_sashPosition = pos; }

    /// Get the active view
    wxBookPlayerView* GetActiveView() const;

    /// Get the active section
    wxBookPlayerSection* GetActiveSection() const;

    /// Get the art provider
    //static wxBookPlayerArtProvider* GetArtProvider() { return sm_artProvider; }

    /// Set the art provider, deleting the old one.
    //static void SetArtProvider(wxBookPlayerArtProvider* provider);

    // Wrong - there may be several books and several views, one active at a time
#if 0
    /// Set the view
    void SetView(wxBookPlayerView* view);
#endif

    /// Get the book
    wxBookPlayerBook& GetBook() { return m_book; }
    const wxBookPlayerBook& GetBook() const { return m_book; }

    /// Set the book
    void SetBook(const wxBookPlayerBook& book) { m_book = book; }

    /// Process link clicked event from an wxHtmlWindow
    void OnLinkClicked(wxHtmlLinkEvent& event);

protected:

    wxNotebook*                         m_workspaceNotebookCtrl;
    wxWindow*                           m_workspaceCtrl;
    wxBookPlayerOutlineCtrl*            m_outlineCtrl;
    wxPagerCtrl*                        m_pagerCtrl;
    wxTextToSpeech*                     m_textToSpeech;
    wxTTSSpeechSettingsInfo*            m_textToSpeechSettings;
    wxBookPlayerSpeechStatus            m_speechStatus;

    wxBookPlayerBook                    m_book;
    wxBookPlayerCtrlWakeUpIdleTimer     m_wakeUpIdleTimer;

    static int                          sm_sashPosition;

    //static wxBookPlayerArtProvider*     sm_artProvider;
};

/**
    @class wxBookPlayerHtmlCtrl
    
    The default, simple HTML content window
 */

class wxBookPlayerHtmlCtrl: public wxHtmlWindow
{
public:
    DECLARE_CLASS(wxBookPlayerHtmlCtrl)

    wxBookPlayerHtmlCtrl(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
#if 0
    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
#endif
    void ShowDisabled();

    bool ScrollToAnchor(const wxString& anchor);
protected:
};

/**
    @class wxBookPlayerContainer

    The window containing the wxBookPlayerCtrl
    and optionally, toolbar
 */

class wxCustomisableToolBar;
class wxToolBarCustomisationInfo;
class wxToolBarCustomisationManager;

class wxBookPlayerContainer: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerContainer )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxBookPlayerContainer( ) { Init(); }
    ~wxBookPlayerContainer();
    wxBookPlayerContainer( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0 );

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    virtual void CreateControls();

    /// Create toolbar customisation - override to provide something different
    virtual bool CreateCustomisation(wxToolBarCustomisationInfo* info);

    /// Default addition of toolbar info to manager; override or do something different if you want
    /// to customise this.
    virtual bool FillToolBarCustomisationManager();

    /// Create default toolbar customisation
    static bool CreateDefaultCustomisation(wxToolBarCustomisationInfo* info);

    /// (Re)create toolbar
    virtual bool RecreateToolbar();

    /// Show the toolbar customisation dialog
    virtual bool ShowToolBarCustomisation(const wxString& toolBarName = wxEmptyString, wxWindow* parent = NULL);

    /// Change UI to paused or play symbol
    virtual bool ChangeUIToPauseState(bool showPauseSymbol);

// Accessors

    /// Set/get player control
    void SetBookCtrl(wxBookPlayerCtrl* player) { m_bookCtrl = player; }
    wxBookPlayerCtrl* GetBookCtrl() const { return m_bookCtrl; }

    /// Set/get toolbar
    void SetToolBar(wxCustomisableToolBar* toolBar) { m_toolBar = toolBar; }
    wxCustomisableToolBar* GetToolBar() const { return m_toolBar; }

    /// Set/get toolbar customisation manager
    void SetToolBarCustomisationManager(wxToolBarCustomisationManager* manager) { m_toolBarCustomisationManager = manager; }
    wxToolBarCustomisationManager* GetToolBarCustomisationManager() const { return m_toolBarCustomisationManager; }

    const wxString& GetPlayCommandLabel() const { return m_playLabel; }
    const wxString& GetPauseCommandLabel() const { return m_pauseLabel; }

    void SetPlayCommandLabel(const wxString& label) { m_playLabel = label; }
    void SetPauseCommandLabel(const wxString& label) { m_pauseLabel = label; }

// Event handlers

    /// Respond to customisation event
    void OnCustomiseToolbars(wxCommandEvent& event);

    /// Respond to 'customise this' event
    void OnCustomiseThisToolBar(wxCommandEvent& event);

    /// Disable the menu item or toolbar button
    void OnUpdateDisable(wxUpdateUIEvent& event);

    /// Show speech settings
    void OnSpeechSettings(wxCommandEvent& event);
    void OnUpdateSpeechSettings(wxUpdateUIEvent& event);

    /// Redirect events to view
    virtual bool ProcessEvent(wxEvent& event);

protected:

    wxBookPlayerCtrl*               m_bookCtrl;
    wxCustomisableToolBar*          m_toolBar;
    wxToolBarCustomisationManager*  m_toolBarCustomisationManager;
    wxToolBarCustomisationManager   m_defaultToolBarCustomisationManager;
    wxString                        m_playLabel;
    wxString                        m_pauseLabel;

};

#endif
    // _BKP_WINDOWS_H_
