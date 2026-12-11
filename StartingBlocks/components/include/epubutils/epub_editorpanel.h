/////////////////////////////////////////////////////////////////////////////
// Name:        mainpanel.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     21/11/2008 18:18:44
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MAINPANEL_H_
#define _MAINPANEL_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/spinctrl.h"
#include "wx/notebook.h"
////@end includes

#include "wx/statbmp.h"
#include "uiutils/externalcontrollerbook.h"
#include "uiutils/imageviewer.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
class wxSpinCtrl;
class wxExternalControllerBook;
////@end forward declarations

class ebEditorViewManager;
class ebEditorData;
class ebEditorSection;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EDITORPANEL 12000
#define ID_FILES_PAGE_HTML_FILES 10037
#define ID_FILES_PAGE_HTML_FILES_MOVE_DOWN 10039
#define ID_FILES_PAGE_HTML_FILES_MOVE_UP 10038
#define ID_FILES_PAGE_HTML_FILES_ADD 10040
#define ID_FILES_PAGE_HTML_FILES_DELETE 10043
#define ID_FILES_PAGE_HTML_FILES_RELOAD 12007
#define ID_FILES_PAGE_HTML_FILES_VIEW 10041
#define ID_FILES_PAGE_HTML_FILES_EDIT 10042
#define ID_FILES_PAGE_HTML_FILES_IMPORT 10044
#define ID_FILES_PAGE_TOC_TITLE 10045
#define ID_FILES_PAGE_TOC_FILENAME 10054
#define ID_FILES_PAGE_GUIDE_TYPE 10046
#define ID_FILES_PAGE_LEVEL 10053
#define ID_FILES_PAGE_SHOW_IN_TOC 10047
#define ID_FILES_PAGE_SHOW_IN_NAVMAP 12015
#define ID_FILES_PAGE_GENERATE_AUTOMATICALLY 10001
#define ID_FILES_CONTENT_NOTEBOOK 12011
#define SYMBOL_EBEDITORPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_EBEDITORPANEL_TITLE wxEmptyString
#define SYMBOL_EBEDITORPANEL_IDNAME ID_EDITORPANEL
#define SYMBOL_EBEDITORPANEL_SIZE wxSize(400, 300)
#define SYMBOL_EBEDITORPANEL_POSITION wxDefaultPosition
////@end control identifiers

// Use file-related controls
#define ebEDITOR_PANEL_FILE_CONTROLS 0x00001000

/*!
 * ebEditorPanel class declaration
 */

class ebEditorPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( ebEditorPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    ebEditorPanel();
    ebEditorPanel( wxWindow* parent, wxWindowID id = SYMBOL_EBEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_EBEDITORPANEL_POSITION, const wxSize& size = SYMBOL_EBEDITORPANEL_SIZE, long style = SYMBOL_EBEDITORPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_EBEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_EBEDITORPANEL_POSITION, const wxSize& size = SYMBOL_EBEDITORPANEL_SIZE, long style = SYMBOL_EBEDITORPANEL_STYLE );

    /// Destructor
    ~ebEditorPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets document
    //ebDocument* GetDocument() const;

    /// Show page
    void ShowPage(int page);

    /// Choose a file
    void ChooseFile(wxTextCtrl* textCtrl, const wxString& wildcard, const wxString& ext);

    /// Choose a folder
    void ChooseFolder(wxTextCtrl* textCtrl);

    /// List all the HTML files
    void PopulateHtmlFiles(int sel = -1);

    /// Add section to list
    void AddSectionToList(ebEditorSection* section);

    /// Show HTML item
    void ShowHtmlFile(int item, bool select = false);

    /// Launch file either immediately or after user chooses from a menu
    //void LaunchFile(const wxString& filename, const wxString& fileType, bool editing, int flags = wxEDITOR_COMMAND_BY_TYPE);

    /// Save text if necessary
    bool SaveTextFile(int sel);
    bool SaveCurrentTextFile();

    /// Implement document saving
    bool DoSaveTextFile(const wxString& filename, bool leaveBackup = true);

    /// Load text
    bool LoadTextFile(int sel);
    bool LoadCurrentFile();

    /// Load image
    bool LoadImageFile(int sel);

    /// Returns the original file or temporary filename if there is a selection
    wxString GetFilenameForFileOrFragment(const wxString& originalFilename, wxTextCtrl* textCtrl);

    /// Popup menu event handler
    void OnCommandMenu(wxCommandEvent& event);

    ebEditorViewManager* GetViewManager() const { return m_viewManager; }
    void SetViewManager(ebEditorViewManager* manager) { m_viewManager = manager; }

    ebEditorData* GetEditorData() const;
    
    ebEditorSection* GetCurrentSection() const;

    wxExternalControllerBook* GetNotebook() const { return m_contentNotebook; }

////@begin ebEditorPanel event handler declarations

    /// wxEVT_LEFT_DOWN event handler for ID_EDITORPANEL
    void OnLeftDown( wxMouseEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_FILES_PAGE_HTML_FILES
    void OnFilesPageHtmlFilesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_FILES_PAGE_HTML_FILES
    void OnFilesPageHtmlFilesToggled( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_MOVE_DOWN
    void OnFilesPageHtmlFilesMoveDownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_MOVE_DOWN
    void OnFilesPageHtmlFilesMoveDownUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_MOVE_UP
    void OnFilesPageHtmlFilesMoveUpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_MOVE_UP
    void OnFilesPageHtmlFilesMoveUpUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_ADD
    void OnFilesPageHtmlFilesAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_ADD
    void OnFilesPageHtmlFilesAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_DELETE
    void OnFilesPageHtmlFilesDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_DELETE
    void OnFilesPageHtmlFilesDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_RELOAD
    void OnFilesPageHtmlFilesReloadClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_RELOAD
    void OnFilesPageHtmlFilesReloadUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_VIEW
    void OnFilesPageHtmlFilesViewClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_VIEW
    void OnFilesPageHtmlFilesViewUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_EDIT
    void OnFilesPageHtmlFilesEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_EDIT
    void OnFilesPageHtmlFilesEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_IMPORT
    void OnFilesPageHtmlFilesImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_IMPORT
    void OnFilesPageHtmlFilesImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_FILES_PAGE_TOC_TITLE
    void OnFilesPageTocTitleTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_TOC_TITLE
    void OnFilesPageTocTitleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_TOC_FILENAME
    void OnFilesPageTocFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_FILES_PAGE_GUIDE_TYPE
    void OnFilesPageGuideTypeSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_GUIDE_TYPE
    void OnFilesPageGuideTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_FILES_PAGE_LEVEL
    void OnFilesPageLevelUpdated( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_FILES_PAGE_LEVEL
    void OnFilesPageLevelTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_LEVEL
    void OnFilesPageLevelUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_SHOW_IN_TOC
    void OnFilesPageShowInTocClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_SHOW_IN_TOC
    void OnFilesPageShowInTocUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_SHOW_IN_NAVMAP
    void OnFilesPageShowInNavmapClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_SHOW_IN_NAVMAP
    void OnFilesPageShowInNavmapUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_GENERATE_AUTOMATICALLY
    void OnFilesPageGenerateAutomaticallyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_GENERATE_AUTOMATICALLY
    void OnFilesPageGenerateAutomaticallyUpdate( wxUpdateUIEvent& event );

////@end ebEditorPanel event handler declarations

////@begin ebEditorPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end ebEditorPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin ebEditorPanel member variables
    wxCheckListBox* m_htmlFiles;
    wxBoxSizer* m_horizontalButtonSizer;
    wxBoxSizer* m_fileControlsSizer;
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_tocTitle;
    wxStaticText* m_fileLabel;
    wxTextCtrl* m_fileCtrl;
    wxComboBox* m_guideType;
    wxSpinCtrl* m_levelCtrl;
    wxCheckBox* m_showInTOC;
    wxCheckBox* m_showInNavMap;
    wxCheckBox* m_generateAutomaticallyCtrl;
    wxExternalControllerBook* m_contentNotebook;
    wxStaticText* m_descriptionCtrl;
////@end ebEditorPanel member variables

    int                     m_lastSelection;
    bool                    m_noUpdate;
    ebEditorViewManager*    m_viewManager;
};

#endif
    // _MAINPANEL_H_
