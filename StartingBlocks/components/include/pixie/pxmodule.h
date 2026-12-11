/////////////////////////////////////////////////////////////////////////////
// Name:        pxmodule.h
// Purpose:     A class representing a chunk of functionality.
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-07
// RCS-ID:      $Id: pxmodule.h,v 1.1 2005/12/01 06:50:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMMODULE_H_
#define _PM_PMMODULE_H_

#include "pixie/pxdocview.h"
#include "wx/config.h"

class pxProject;
class pxView;
class pxDocument;

// declare a linked list of modules
class pxModule;
WX_DECLARE_EXPORTED_LIST(pxModule, pxModuleList);

// Priority symbols
#define pxHIGHEST_PRIORITY	100
#define pxHIGH_PRIORITY		80
#define pxMEDIUM_PRIORITY	50
#define pxLOW_PRIORITY		20
#define pxLOWEST_PRIORITY	0

class pxSettingsDialog;
class pxSearchData;
class pxProjectManager;

/*!
 * Classes derived from pxModule define behaviour of
 * a chunk of functionality such as an HTML editor.
 *
 * Command events unprocessed
 * by the currently focused control are sent to each module
 * in turn, stopping when the command has been processed.
 */

class pxModule: public wxEvtHandler
{
DECLARE_CLASS(pxModule)

public:
    /// Constructor.
    pxModule();

    /// Destructor.
    ~pxModule() {}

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
    virtual bool AddSettingsPages(pxSettingsDialog* WXUNUSED(dialog), wxWindow* WXUNUSED(panelParent)) { return true; }

	/// Read config settings
	virtual bool LoadConfig(wxConfigBase& WXUNUSED(config)) { return true; }

	/// Write config settings
    virtual bool SaveConfig(wxConfigBase& WXUNUSED(config)) { return true; }

    /// Called to add permanent (document-independent) menu items to
    /// the menubar for the main window or undocked window.
    virtual bool AddPermanentMenuItems(wxMenuBar* WXUNUSED(menuBar), bool WXUNUSED(undocked)) { return true; }

    /// Called to add permanent (document-independent) tools to
    /// the main toolbar for the main window or undocked window.
    virtual bool AddPermanentToolBarItems(wxToolBar* WXUNUSED(toolBar), bool WXUNUSED(undocked)) { return true; }

    /// Add attributes to the index file. If you
    /// override this, call the base function first.
    virtual bool ProjectEnumerateAttributes(pxProject* WXUNUSED(project), pxVariantArray& WXUNUSED(attributes)) { return true; }

    /// Recognise an attribute read from the index file.
    virtual bool ProjectRecogniseAttribute(pxProject* WXUNUSED(project), const wxVariant& WXUNUSED(attribute)) { return false; }

    /// Called just after the project has been read, e.g. to do
    /// final initialisation such as linking structures.
//    virtual bool ProjectPostLoad(pxProject* project) { return true; }

    // Called just after a new project object has been created.
    // If this function returns false, the creation is vetoed.
    // This function is called for both new project creation and
    // when a project is opened.
    virtual bool OnProjectCreate(pxProject* WXUNUSED(project)) { return true; }

    // Called just before a new project has been created and initialised.
    // If this function returns false, the new project is vetoed.
    virtual bool OnProjectNewPre(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called just after a new project has been created, initialised
    // and displayed in the tree.
    // If this function returns false, the new project is vetoed.
    virtual bool OnProjectNewPost(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called just before the project is opened. If
    // it returns false, the open is vetoed.
    virtual bool OnProjectOpenPre(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called after the project has been opened, but before
    // it has been displayed.
    virtual bool OnProjectOpenPost(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called after the project has been opened and displayed.
    virtual bool OnProjectOpenPostDisplay(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called before the project is saved.
    virtual bool OnProjectSavePre(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called after the project is saved.
    virtual bool OnProjectSavePost(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called after the project is saved under a new name.
    virtual bool OnProjectSaveAsPost(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return true; }

    // Called just before the project is closed.
    virtual bool OnProjectClosePre(pxProject* WXUNUSED(project)) { return true; }

    // Called just before the project's views will be deleted (at the point of no return).
    virtual void OnProjectClosePreDeleteViews(pxProject* WXUNUSED(project)) { }

    // Called just after the project has been closed.
    virtual bool OnProjectClosePost(pxProject* WXUNUSED(project)) { return true; }

    // Called just before the project object is deleted.
    // It's a chance to cleanup this module's client data. The
    // client data will be destroyed if it still exists, when the
    // the project object is finally destroyed.
    virtual bool OnProjectDestroy(pxProject* WXUNUSED(project)) { return true; }

    // Called when the focus changes to a different view, particularly when clicking
    // on different document tabs that are simultaneously shown.
    virtual bool OnActivateView(pxView* WXUNUSED(view)) { return true; }

    // Called just before the frame is closed. Return false vetoes
    // the frame/app close.
    virtual bool OnCloseMainWindow() { return true; }

    // Allows app to search amongst its own objects. Call pxProjectManager::AddSearchItem
    // for each item.
    virtual bool OnSearch(const wxString& WXUNUSED(searchString), int WXUNUSED(flags), pxProjectManager* WXUNUSED(projMan)) { return false; }

    // Called when the navigator is touched.
    virtual bool OnTouchNavigator(wxEvent& WXUNUSED(event)) { return true; }

    // Allows app to display item.
    virtual bool DisplaySearchItem(const pxSearchData& WXUNUSED(data)) { return false; }

    // Allows app to make file writeable, e.g. by using version control. If returns
    // true, no more modules are send OnFileReadOnly
    virtual bool OnFileReadOnly(pxProject* WXUNUSED(project), const wxString& WXUNUSED(filename)) { return false; }

    // Called when the active project changes
    virtual bool OnChangeActiveProject(pxProject* WXUNUSED(oldProject), pxProject* WXUNUSED(newProject)) { return false; }

    // Called when the read-only mode changes
    virtual bool OnChangeReadOnly(pxProject* WXUNUSED(project), bool WXUNUSED(newReadOnlyValue)) { return true; }

    /// TODO: priorities for e.g. initialisation, so we can
    /// have consistency in the way tabs are added, for example.

    /// TODO: association of client data with each project, e.g.
    /// the macro db in the case of HelpBlocks

// Operations

    /// Finds the module with the given wxClassInfo
    static pxModule* FindModule(wxClassInfo* info);

// Implementation

    bool Init() { return OnInit(); }
    void Exit() { OnExit(); }
    static void RegisterModule(pxModule* module);
    static void RegisterModules();
    static bool InitializeModules();
    static void CleanUpModules();
    static void UnregisterModule(pxModule* module);
    static pxModuleList& GetModules() { return m_modules; }

// Accessors

	/// Set the priority: 0 is lowest, 100 is highest
	void SetPriority(int priority) { m_priority = priority; }
	int GetPriority() { return m_priority; }

protected:
    static pxModuleList m_modules;

	int	m_priority;
};

#endif
    // _PM_PMMODULE_H_

