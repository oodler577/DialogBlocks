/////////////////////////////////////////////////////////////////////////////
// Name:        demo.h
// Purpose:     Demo application class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: demo.h,v 1.1 2005/12/01 06:50:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _DEMO_H_
#define _DEMO_H_

#include <wx/docview.h>
#include <wx/help.h>

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"

// Override a few project management functions
class DemoProjectManager: public pmProjectManager
{
public:
    DemoProjectManager() {}

//    pmFrame* CreateUndockedFrame(wxRect* rect);

    // Show search page when done
//    void OnCompleteSearch();
};

// Define a new application
class DemoApp: public wxApp
{
    friend class pmMainFrame;
    friend class pmProjectManager;
public:
    DemoApp();
    ~DemoApp();

// Operations
    bool OnInit(void);
    int OnExit(void);

    // Add the document templates for this application
    void AddTemplates();

    // Create a menubar for main frame or undocked frame
//    wxMenuBar* CreateMenuBar(bool undockedFrame = FALSE);

    //// Accessors
    wxString GetAppDir() const { return m_appDir; }

    // Prepend the current app program directory to the name
    wxString GetFullAppPath(const wxString& filename) const;

    // Accessors
    pmProjectManager& GetProjectManager() { return * m_projectManager; }

    // Add image resources for this application
    void AddResources();

protected:
    wxString    m_appDir;

    // Global print data, to remember settings during the session
    wxPrintData             m_printData;

    // Global page setup data
    wxPageSetupDialogData   m_pageSetupData;

    // Project manager
    DemoProjectManager*     m_projectManager;

DECLARE_EVENT_TABLE()
};

DECLARE_APP(DemoApp)

/*!
 * The module representing the main functionality of this
 * application.
 */

class AppModule: public pmModule
{
DECLARE_DYNAMIC_CLASS(AppModule)

public:
    /// Constructor.
    AppModule();

    /// Destructor.
    ~AppModule() {};

// Overridables

    /// Called on IDE startup, before the main window has been created.
    virtual bool OnInit() ;

    /// Called on IDE startup, after the main window has been created.
    /// You can add your windows to the main window here, such as
    /// extra pages in the workspace window, or extra console tabs.
    /// Add main menubar/toolbar items in the specific functions below.
    virtual bool OnInitUI() ;

 	/// Called just before program termination, but only if OnInit()
    /// succeeded.
    virtual void OnExit() ;

    /// Called to add zero or more pages to the settings dialog.
    /// TODO: some way of specifying applying changes to views.
    virtual bool AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent);

	/// Read config settings
	virtual bool ReadConfig(wxConfigBase& config) { return TRUE; }

	/// Write config settings
    virtual bool WriteConfig(wxConfigBase& config) { return TRUE; }

    /// Called to add permanent (document-independent) menu items to
    /// the menubar for the main window or undocked window.
    virtual bool AddPermanentMenuItems(wxMenuBar* menuBar, bool undocked) ;

    /// Called to add permanent (document-independent) tools to
    /// the main toolbar for the main window or undocked window.
    virtual bool AddPermanentToolBarItems(wxToolBar* toolBar, bool undocked) ;

// Event handlers

    void OnAbout(wxCommandEvent& event);
    void OnActivate(wxActivateEvent& event);
    void OnOpen(wxCommandEvent& event);
    void OnSettings(wxCommandEvent& event);

    // Quick access to new notes
    void OnNewDocument(wxCommandEvent& event);
    void OnNewTextNote(wxCommandEvent& event);
    void OnNewFolder(wxCommandEvent& event);
    void OnPasteNewNote(wxCommandEvent& event);

    void OnUpdateNewTextNote(wxUpdateUIEvent& event);
    void OnUpdateNewFolder(wxUpdateUIEvent& event);
    void OnUpdatePasteNewNote(wxUpdateUIEvent& event);
    void OnUpdateSettings(wxUpdateUIEvent& event);

DECLARE_EVENT_TABLE()

};

/*!
 * A general settings page.
 */

class GeneralSettingsPage: public pmSettingsPage
{
DECLARE_CLASS(GeneralSettingsPage)
  public:
    GeneralSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    void CreateControls();

protected:

    DECLARE_EVENT_TABLE()
};

// Convert a colour to a 6-digit hex hering
wxString pmColourToHexString(const wxColour& col);


#define ID_GENERAL_SETTINGS_SPLASH_SCREEN         2200
#define ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT    2202
#define ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG   2203
#define ID_GENERAL_SETTINGS_FANCY_TITLES          2221
#define ID_GENERAL_SETTINGS_SHOW_TASKBAR_ICON     2222
#define ID_GENERAL_SETTINGS_HHW_DIR               2223
#define ID_GENERAL_SETTINGS_CHOOSE_HHW_DIR        2224
#define ID_GENERAL_SETTINGS_SHOW_AFTER_GENERATING 2225
#define ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS 2226
#define ID_GENERAL_SETTINGS_EDITOR_FONT           2227
#define ID_GENERAL_SETTINGS_FONT_VERY_SMALL       2204
#define ID_GENERAL_SETTINGS_FONT_SMALL            2205
#define ID_GENERAL_SETTINGS_FONT_NORMAL           2206
#define ID_GENERAL_SETTINGS_FONT_LARGE            2207
#define ID_GENERAL_SETTINGS_FONT_VERY_LARGE       2208
#define ID_GENERAL_SETTINGS_SHOW_TOOLTIPS         2209

#define ID_SEARCH_SETTINGS_IGNORE_CASE            2230
#define ID_SEARCH_SETTINGS_TITLES_ONLY            2231
#define ID_SEARCH_SETTINGS_UNDER_SELECTION        2232


#define pmID_DOC_SCALE_TO_FIT               1000
#define pmID_DOC_NEW_NOTE_TEXT              1001
#define pmID_DOC_NEW_NOTE_IMAGE             1002
#define pmID_DOC_NEW_NOTE_URL               1003
#define pmID_DOC_NEW_NOTE_FOLDER            1004

#define pmID_IMPORT_FAVOURITES              1100
#define pmID_REGISTER                       1104
#define pmID_GOTO_WEBSITE                   1105

#define pmID_TASKBAR_PASTE_FROM_BROWSER     1200
#define pmID_TASKBAR_PASTE_FROM_CLIPBOARD   1201
#define pmID_TASKBAR_EXIT_SQUIRREL          1202
#define pmID_TASKBAR_SHOW_SQUIRREL          1203

#define pmID_TEST                           1300

// Window ids

#define pmID_WINDOW_HTML                    1400
#define pmID_IMAGE_NOTE_WINDOW              1401
#define pmID_URL_PANEL                      1403
#define pmID_ABOUT_DIALOG_HTML_WINDOW       1406

#endif
  // _DEMO_H_

