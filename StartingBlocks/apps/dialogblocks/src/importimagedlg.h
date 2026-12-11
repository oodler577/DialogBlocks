/////////////////////////////////////////////////////////////////////////////
// Name:        importimagedlg.h
// Purpose:     Import image dialog
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-30
// RCS-ID:      $Id: importimagedlg.h,v 1.1 2005/12/01 05:06:50 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _HE_IMPORTIMAGEDLG_H_
#define _HE_IMPORTIMAGEDLG_H_

#include "wx/splitter.h"
#include "wx/notebook.h"

class heProjectImageBrowserWindow;
class wxFileBrowserWindow;
class pmDocument;
class pmProject;

typedef enum
{
    heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT,
    heIMAGE_BROWSER_STYLE_SINGLE_CHOICE
} heImageBrowserStyle;
    

/*!
 * heImportImageDialog
 */

class heImportImageDialog: public wxDialog
{
    DECLARE_DYNAMIC_CLASS(heImportImageDialog)

public:
    /// Constructor
    heImportImageDialog() ;

    /// Constructor
    heImportImageDialog(const wxString& defaultDir, pmProject* project, heImageBrowserStyle browserStyle,
        bool selectFileTab, const wxString& msg,
        wxWindow* parent, const wxString& title,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER);

    bool Create(const wxString& defaultDir, pmProject* project, heImageBrowserStyle browserStyle,
        bool selectFileTab, const wxString& msg,
        wxWindow* parent, const wxString& title,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER);

    void Init();

    /// Destructor
    ~heImportImageDialog() {}

//// Operations

    /// Create the controls.
    void CreateControls(bool selectFileTab);

//// Events

    /// Called when OK is pressed.
    void OnOK(wxCommandEvent& event);

    /// Called when Help is pressed.
    void OnHelp(wxCommandEvent& event);

    /// Called when Add is pressed.
    void OnAdd(wxCommandEvent& event);

    /// Called when Add All is pressed.
    void OnAddAll(wxCommandEvent& event);

    /// Called when Remove is pressed.
    void OnRemove(wxCommandEvent& event);

    /// Called when Remove All is pressed.
    void OnRemoveAll(wxCommandEvent& event);

    /// Handles UI update for All.
    void OnUpdateAdd(wxUpdateUIEvent& event);

    /// Handles UI update for Add All.
    void OnUpdateAddAll(wxUpdateUIEvent& event);

    /// Handles UI update for Remove.
    void OnUpdateRemove(wxUpdateUIEvent& event);

    /// Handles UI update for Remove All.
    void OnUpdateRemoveAll(wxUpdateUIEvent& event);

//// Accessors

    /// Get the current file selection, if any
    wxArrayString GetMultipleSelection() const { return m_selection; }

    /// Get single file selection, if any
    wxString GetSelection() ;

    /// Get the filename selected in the file browser, if it's an image
    wxString GetSelectedImageFilename();

    /// Get the folder selected in the file browser
    wxString GetSelectedImageFolder();

    /// Create copies, or link?
    bool GetCreateImageCopies();

    /// Create copies, or link?
    void SetCreateImageCopies(bool create) { m_createImageCopies = create; }

    /// Set the current folder
    void SetDirSelection(const wxString& dir) ;

protected:
    wxNotebook*             m_notebook;
    wxFileBrowserWindow*    m_fileBrowserWindow;
    heProjectImageBrowserWindow* m_imageBrowserWindow;
    wxArrayString           m_selection;
    pmProject*              m_project;
    heImageBrowserStyle     m_browserStyle;
    wxString                m_message;
    bool                    m_createImageCopies;

    DECLARE_EVENT_TABLE()
};

// Identifiers
#define heID_IMAGE_IMPORT_BROWSER       10033
#define heID_IMAGE_IMPORT_NOTEBOOK      10034
#define heID_IMAGE_IMPORT_LISTBOX       10035
#define heID_IMAGE_IMPORT_ADD           10036
#define heID_IMAGE_IMPORT_REMOVE        10037
#define heID_IMAGE_IMPORT_ADD_ALL       10038
#define heID_IMAGE_IMPORT_REMOVE_ALL    10039
#define heID_IMAGE_IMPORT_MESSAGE       10040
#define heID_IMAGE_IMPORT_MODE          10041

class heImagePreviewWindow;
class WXDLLEXPORT wxTreeCtrl;

/*!
 * heProjectImageBrowserWindow shows a tree control
 * and a preview, allowing the user to pick an
 * image from a loaded project.
 */

class heProjectImageBrowserWindow: public wxSplitterWindow
{
    DECLARE_DYNAMIC_CLASS(heProjectImageBrowserWindow)

public:
    heProjectImageBrowserWindow() {}

    heProjectImageBrowserWindow(pmProject* project, heImageBrowserStyle browserStyle, wxWindow* parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxSP_3DSASH|wxSP_NO_XP_THEME);

    ~heProjectImageBrowserWindow() {}

//// Operations

    /// Create the controls.
    void CreateControls();

    /// Fills the tree with image document items.
    void FillTree();

    /// Fills the tree with image document items.
    void FillTree(wxTreeItemId parentId, pmDocument* doc);

    /// Returns TRUE if doc has at least one descendant document of the kind specified.
    bool HasChildOfKind(pmDocument* doc, wxClassInfo* info);

//// Events

    /// Handles tree select event.
    void OnSelect(wxTreeEvent& event);

//// Accessors

    /// Get the current document selection, if any
    pmDocument* GetSelection() const { return m_selection; }

protected:
    wxTreeCtrl*             m_treeCtrl;
    heImagePreviewWindow*   m_previewWindow;
    pmDocument*             m_selection;
    pmProject*              m_project;
    heImageBrowserStyle     m_browserStyle;

    DECLARE_EVENT_TABLE()
};

/*!
 * The tree data class.
 */

class heImageSelectorData: public wxTreeItemData
{
public:
    heImageSelectorData(pmDocument* doc) { m_doc = doc; }

    pmDocument* GetDocument() { return m_doc; }

protected:
    pmDocument*     m_doc;
};


/*!
 * heImagePreviewWindow shows a small preview of an image.
 */

class heImagePreviewWindow: public wxWindow
{
    DECLARE_DYNAMIC_CLASS(heImagePreviewWindow)

public:
    heImagePreviewWindow() {}

    heImagePreviewWindow(wxWindow* parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER);

    ~heImagePreviewWindow() {}

//// Operations

    /// Load and display the given image file.
    bool LoadFile(const wxString& filename);

    /// Clear image and refresh, if there was an image previously loaded.
    void ClearImage();

//// Events

    /// Paint the preview.
    void OnPaint(wxPaintEvent& event);

    /// Render the preview.
    void RenderPreview(wxDC& dc, wxBitmap& bitmap);

//// Accessors

protected:
    wxBitmap                m_previewBitmap;
    wxSize                  m_previewSize;

    DECLARE_EVENT_TABLE()
};


#endif
    // _HE_IMPORTIMAGEDLG_H_
