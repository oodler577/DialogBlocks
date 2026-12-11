/////////////////////////////////////////////////////////////////////////////
// Name:        pmsettings.h
// Purpose:     UI framework project settings classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-19
// RCS-ID:      $Id: pmsettings.h,v 1.6 2007/11/29 16:11:53 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSETTINGS_H_
#define _PM_PMSETTINGS_H_

#include "wx/treectrl.h"
#include "wx/imaglist.h"
#include "wx/dialog.h"

class WXDLLEXPORT wxHtmlWindow;
class WXDLLEXPORT wxSplitterWindow;

class pmSettingsPage;
class pmSettingsDialog;

/*!
 * This is the tree control used to display the settings
 * hierarchy.
 */

class pmSettingsTreeCtrl: public wxTreeCtrl
{

DECLARE_CLASS(pmSettingsTreeCtrl)
public:

    pmSettingsTreeCtrl(wxWindow *parent, const wxWindowID id, const wxPoint& pos, const wxSize& size,
       long style = 0);

    ~pmSettingsTreeCtrl();

protected:

DECLARE_EVENT_TABLE()
};

/*!
 * This wraps up each pointer to the document.
 */

class pmSettingsTreeData: public wxTreeItemData
{
public:
    pmSettingsTreeData(const wxString& name, pmSettingsPage* window)
    {
        m_name = name; m_window = window;
    }

    inline pmSettingsPage* GetWindow() const { return m_window; }
    void SetWindow(pmSettingsPage* window) { m_window = window; }

    inline const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    inline const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& description) { m_description = description; }

protected:
    pmSettingsPage* m_window;
    wxString        m_name;
    wxString        m_description;
};

/*!
 * A base class for settings pages.
 */

class pmSettingsPage: public wxScrolledWindow
{
DECLARE_CLASS(pmSettingsPage)
  public:
    pmSettingsPage() {}
    pmSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL)
    {
        Create(parent, id, pos, size, style);
    }

    bool Create(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL)
    {
        wxScrolledWindow::Create(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL);

        return true;
    }

    /// Called when OK is pressed
    virtual void OnSettingsOK(pmSettingsDialog* parent) {}
};

/*!
 * An HTML viewer page.
 */

class pmHtmlSettingsPage: public pmSettingsPage
{
DECLARE_CLASS(pmHtmlSettingsPage)
  public:
    pmHtmlSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL):
        pmSettingsPage(parent, id, pos, size, style)
    {
        m_htmlWindow = NULL;
    }
    void SetHtmlWindow(wxHtmlWindow* win) { m_htmlWindow = win; }
    void OnSize(wxSizeEvent& event);
protected:
    wxHtmlWindow* m_htmlWindow;
DECLARE_EVENT_TABLE()
};

/*!
 * The settings container window (contains the pages).
 */

class pmSettingsContainerWindow: public wxWindow
{
DECLARE_CLASS(pmSettingsContainerWindow)
  public:
    pmSettingsContainerWindow(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER):
        wxWindow(parent, id, pos, size, style)
    {
    }
    void OnSize(wxSizeEvent& event);

    virtual wxSize DoGetBestSize() const;

protected:
DECLARE_EVENT_TABLE()
};


/*!
 * A settings dialog class.
 */

class pmSettingsDialog: public wxDialog
{
DECLARE_CLASS(pmSettingsDialog)
  public:
    pmSettingsDialog(wxWindow *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style);
    ~pmSettingsDialog();

// Operations

    /// Create the controls.
    bool CreateControls();

    /// Add a panel with the given path.
    bool AddPanel(const wxString& path, pmSettingsPage* panel);

    /// Just associate a description with the node, without
    /// creating an individual window.
    bool AddNodeDescription(const wxString& path, const wxString& htmlDescription);

    /// Show the given path.
    bool ShowPath(const wxString& path);

    /// Find whether scrolling will be necessary for the dialog, returning wxVERTICAL, wxHORIZONTAL or both
    int MustScroll(wxSize& windowSize, wxSize& displaySize);

    /// Fit the pages
    bool FitWithScrolling();

// Helpers

    /// Calls TransferDataToWindow for each child panel.
    virtual bool TransferDataToWindow();

    /// Calls TransferDataFromWindow for each child panel.
    virtual bool TransferDataFromWindow();

    /// Finds a tree item matching the given path at
    /// this level of the tree.
    wxTreeItemId FindTreeItem(const wxTreeItemId& id, const wxString& name);

    /// Find the best size given all items
    wxSize GetBestTreeSize() const;
    void GetBestTreeSize(const wxTreeItemId& id, wxSize& sz) const;

    /// Set the sash position based on the current best size of the tree
    void SetBestSashPosition();

    /// Shows the given page.
    bool ShowPage(pmSettingsTreeData* data);

    /// Initializes all the pages by querying modules.
    void InitPages();

    /// Set the initial path
    static void SetInitialPath(const wxString& path) { sm_initialPath = path; }

    /// Get the initial path
    static wxString GetInitialPath() { return sm_initialPath ; }

// Accessors

    pmSettingsPage* GetCurrentPage() const { return m_currentPage; }
    pmSettingsContainerWindow* GetPageContainerWindow() const { return m_pageContainerWindow; }

// Event handling

    /// Closes the dialog.
    void OnCloseWindow(wxCloseEvent& event);

    /// OK
    void OnOK(wxCommandEvent& event);

    /// Cancel
    void OnCancel(wxCommandEvent& event);

    /// Help
    void OnHelp(wxCommandEvent& event);

    /// Show the panel when the selection changes.
    void OnSelChanged(wxTreeEvent& event);

    /// Change the size when items are collapsed or expanded
    void OnItemExpandCollapse(wxTreeEvent& event);

DECLARE_EVENT_TABLE()

protected:
    wxSplitterWindow*           m_splitterWindow;
    pmSettingsTreeCtrl*         m_treeCtrl;
    wxHtmlWindow*               m_htmlWindow;
    pmHtmlSettingsPage*         m_htmlPage;
    pmSettingsContainerWindow*  m_pageContainerWindow;
    pmSettingsPage*             m_currentPage;
    bool                        m_bControlsInited;
    static wxString             sm_initialPath;
};

#endif
  // _PM_PMSETTINGS_H_

