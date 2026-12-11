/////////////////////////////////////////////////////////////////////////////
// Name:        pmmodule.h
// Purpose:     A class representing a chunk of functionality.
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-07
// RCS-ID:      $Id: pmmodule.h,v 1.1 2005/12/01 06:50:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMMODULE_H_
#define _PM_PMMODULE_H_

#include "guide/pmdocview.h"
#include "wx/config.h"

class pmProject;
class pmView;
class pmDocument;

// declare a linked list of modules
class pmModule;
WX_DECLARE_EXPORTED_LIST(pmModule, pmModuleList);

// Priority symbols
#define pmHIGHEST_PRIORITY	100
#define pmHIGH_PRIORITY		80
#define pmMEDIUM_PRIORITY	50
#define pmLOW_PRIORITY		20
#define pmLOWEST_PRIORITY	0

class pmSettingsDialog;
class pmSearchData;
class pmProjectManager;

/*!
 * Classes derived from pmModule define behaviour of
 * a chunk of functionality such as an HTML editor.
 *
 * Command events unprocessed
 * by the currently focused control are sent to each module
 * in turn, stopping when the command has been processed.
 */

class pmModule: public wxEvtHandler
{
DECLARE_CLASS(pmModule)

public:
    /// Constructor.
    pmModule();

    /// Destructor.
    ~pmModule() {}

// Overridables

    /// Called on IDE startup, before the main window has been created.
    virtual bool OnInit() = 0;

    /// Called on IDE startup, after the main window has been created.
    /// You can add your windows to the main window here, such as
    /// extra pages in the workspace window, or extra console tabs.
    /// Add main menubar/toolbar items in the specific functions below.
    virtual bool OnInitUI() = 0;

 	/// Called just before program termination, but only if OnInit()
    /// succeeded.
    virtual void OnExit() = 0;

    /// Called to add zero or more pages to the settings dialog.
    virtual bool AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent) { return TRUE; }

	/// Read config settings
	virtual bool LoadConfig(wxConfigBase& config) { return TRUE; }

	/// Write config settings
    virtual bool SaveConfig(wxConfigBase& config) { return TRUE; }

    /// Called to add permanent (document-independent) menu items to
    /// the menubar for the main window or undocked window.
    virtual bool AddPermanentMenuItems(wxMenuBar* menuBar, bool undocked) { return TRUE; }

    /// Called to add permanent (document-independent) tools to
    /// the main toolbar for the main window or undocked window.
    virtual bool AddPermanentToolBarItems(wxToolBar* toolBar, bool undocked) { return TRUE; }

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    virtual bool ProjectEnumerateAttributes(pmProject* WXUNUSED(project), pmVariantArray& WXUNUSED(attributes)) { return TRUE; }

    /// Recognise an attribute read from the index file.
    virtual bool ProjectRecogniseAttribute(pmProject* WXUNUSED(project), const wxVariant& WXUNUSED(attribute)) { return FALSE; }

    /// Called just after the project has been read, e.g. to do
    /// final initialisation such as linking structures.
//    virtual bool ProjectPostLoad(pmProject* project) { return TRUE; }

    // Called just after a new project object has been created.
    // If this function returns FALSE, the creation is vetoed.
    // This function is called for both new project creation and
    // when a project is opened.
    virtual bool OnProjectCreate(pmProject* project) { return TRUE; }

    // Called just before a new project has been created and initialised.
    // If this function returns FALSE, the new project is vetoed.
    virtual bool OnProjectNewPre(pmProject* project, const wxString& filename) { return TRUE; }

    // Called just after a new project has been created, initialised
    // and displayed in the tree.
    // If this function returns FALSE, the new project is vetoed.
    virtual bool OnProjectNewPost(pmProject* project, const wxString& filename) { return TRUE; }

    // Called just before the project is opened. If
    // it returns FALSE, the open is vetoed.
    virtual bool OnProjectOpenPre(pmProject* project, const wxString& filename) { return TRUE; }

    // Called after the project has been opened, but before
    // it has been displayed.
    virtual bool OnProjectOpenPost(pmProject* project, const wxString& filename) { return TRUE; }

    // Called after the project has been opened and displayed.
    virtual bool OnProjectOpenPostDisplay(pmProject* project, const wxString& filename) { return TRUE; }

    // Called before the project is saved.
    virtual bool OnProjectSavePre(pmProject* project, const wxString& filename) { return TRUE; }

    // Called after the project is saved.
    virtual bool OnProjectSavePost(pmProject* project, const wxString& filename) { return TRUE; }

    // Called just before the project is closed.
    virtual bool OnProjectClosePre(pmProject* project) { return TRUE; }

    // Called just after the project has been closed.
    virtual bool OnProjectClosePost(pmProject* project) { return TRUE; }

    // Called just before the project object is deleted.
    // It's a chance to cleanup this module's client data. The
    // client data will be destroyed if it still exists, when the
    // the project object is finally destroyed.
    virtual bool OnProjectDestroy(pmProject* project) { return TRUE; }

    // Called just before the frame is closed. Return false vetoes
    // the frame/app close.
    virtual bool OnCloseMainWindow() { return true; }

    // Allows app to search amongst its own objects. Call pmProjectManager::AddSearchItem
    // for each item.
    virtual bool OnSearch(const wxString& WXUNUSED(searchString), int WXUNUSED(flags), pmProjectManager* WXUNUSED(projMan)) { return false; }

    // Allows app to display item.
    virtual bool DisplaySearchItem(const pmSearchData& WXUNUSED(data)) { return false; }

    // Allows app to make file writeable, e.g. by using version control. If returns
    // true, no more modules are send OnFileReadOnly
    virtual bool OnFileReadOnly(pmProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return false; }

    /// TODO: priorities for e.g. initialisation, so we can
    /// have consistency in the way tabs are added, for example.

    /// TODO: association of client data with each project, e.g.
    /// the macro db in the case of HelpBlocks

// Operations

    /// Finds the module with the given wxClassInfo
    static pmModule* FindModule(wxClassInfo* info);

// Implementation

    bool Init() { return OnInit(); }
    void Exit() { OnExit(); }
    static void RegisterModule(pmModule* module);
    static void RegisterModules();
    static bool InitializeModules();
    static void CleanUpModules();
    static void UnregisterModule(pmModule* module);
    static pmModuleList& GetModules() { return m_modules; }

// Accessors

	/// Set the priority: 0 is lowest, 100 is highest
	void SetPriority(int priority) { m_priority = priority; }
	int GetPriority() { return m_priority; }

protected:
    static pmModuleList m_modules;

	int	m_priority;
};

#endif
    // _PM_PMMODULE_H_

