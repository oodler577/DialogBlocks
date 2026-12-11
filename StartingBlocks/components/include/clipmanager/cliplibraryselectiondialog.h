/////////////////////////////////////////////////////////////////////////////
// Name:        clipmanager/cliplibraryselectiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     29/02/2008 10:36:33
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CLIPSLIBRARYCLIPSELECTIONDIALOG_H_
#define _CLIPSLIBRARYCLIPSELECTIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/scrollingdialog.h"
#include "uiutils/uicustomization.h"
#include "uiutils/checktreectrl.h"

#include "clipmanager/clipmanager.h"

class wxClipSelectionTreeItemData;

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxClipLibrarySelectionPanel;
////@end forward declarations

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_TITLE _("Select Clips")
#define SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_IDNAME ID_CLIPLIBRARYSELECTIONDIALOG
#define SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxClipLibrarySelectionDialog class declaration
 */

class wxClipLibrarySelectionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxClipLibrarySelectionDialog )

    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxClipLibrarySelectionDialog();
    wxClipLibrarySelectionDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYSELECTIONDIALOG_STYLE );

    /// Destructor
    ~wxClipLibrarySelectionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }
    static void SetUICustomization(wxUICustomization* c) { sm_uiCustomization = c; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
    
    /// Show dialog next time
    void SetShowDialog(bool showDialog) { m_showDialogNextTime = showDialog; }
    bool GetShowDialog() const { return m_showDialogNextTime; }

    const wxString& GetCustomHeading() const { return m_customHeading; }
    void SetCustomHeading(const wxString& heading) { m_customHeading = heading; }

    const wxString& GetCustomExplanation() const { return m_customExplanation; }
    void SetCustomExplanation(const wxString& expl) { m_customExplanation = expl; }

    wxClipLibraryCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxClipLibraryCollectionSource* source);

    wxClipLibrarySelectionPanel* GetPanel() const { return m_scrapSelectionPanel; }

////@begin wxClipLibrarySelectionDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wxClipLibrarySelectionDialog event handler declarations

////@begin wxClipLibrarySelectionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxClipLibrarySelectionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxClipLibrarySelectionDialog member variables
    wxBoxSizer* m_parentSizer;
    wxStaticText* m_printProjectCtrl;
    wxStaticText* m_choosePartsCtrl;
    wxClipLibrarySelectionPanel* m_scrapSelectionPanel;
    wxBoxSizer* m_showNextTimeSizerParent;
    wxCheckBox* m_showNextTimeCtrl;
    /// Control identifiers
    enum {
        ID_CLIPLIBRARYSELECTIONDIALOG = 25000,
        ID_CLIPLIBRARYSELECTIONDIALOG_SELECTIONPANEL = 25001,
        ID_CLIPLIBRARYSELECTIONDIALOG_SHOW_NEXT_TIME = 25002
    };
////@end wxClipLibrarySelectionDialog member variables

    bool            m_showDialogNextTime;
    wxString        m_customHeading;
    wxString        m_customExplanation;
    wxClipLibraryCollectionSource*  m_source;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

#define SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_TITLE wxEmptyString
#define SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_IDNAME ID_PXDOCUMENTSELECTIONPANEL
#define SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_SIZE wxSize(400, 300)
#define SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_POSITION wxDefaultPosition

/*!
 * wxClipLibrarySelectionPanel class declaration
 */

class wxClipLibrarySelectionPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxClipLibrarySelectionPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxClipLibrarySelectionPanel();
    wxClipLibrarySelectionPanel( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_SIZE, long style = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_SIZE, long style = SYMBOL_WXCLIPLIBRARYSELECTIONPANEL_STYLE );

    /// Destructor
    ~wxClipLibrarySelectionPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Populate the tree
    void Populate(bool checkAll = true);

    /// Transfer data from the window
    virtual bool TransferDataFromWindow();

    /// Find selections
    void FindSelections(const wxTreeItemId& id);

    wxClipLibraryCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxClipLibraryCollectionSource* source) { m_source = source; }

#if 0
    /// Add an item and its children
    void AddItem(pmDocument* doc, wxTreeItemId& parentId, bool checked);

    /// Set/get project
    void SetProject(pmProject* project) { m_project = project; }
    pmProject* GetProject() const { return m_project; }
    
    pmDocument* GetTopDocument() const { return m_topDocument; }
    void SetTopDocument(pmDocument* doc) { m_topDocument = doc; }

    wxList& GetDocumentSelections() { return m_documentSelections; }
#endif

    wxClipIdentifierArray& GetIdSelections() { return m_selections; }

    void OnOptionToggled(wxCheckTreeEvent& event);
    
    /// If true, will check parents when child is checked
    void SetAutoCheckParents(bool b) { m_autoCheckParents = b; }
    bool GetAutoCheckParents() const { return m_autoCheckParents; }

////@begin wxClipLibrarySelectionPanel event handler declarations

////@end wxClipLibrarySelectionPanel event handler declarations

////@begin wxClipLibrarySelectionPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxClipLibrarySelectionPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxClipLibrarySelectionPanel member variables
    wxCheckTreeCtrl* m_checkTreeCtrl;
    /// Control identifiers
    enum {
        ID_PXDOCUMENTSELECTIONPANEL = 24808,
        ID_DOCUMENT_SELECTION_PANEL_CHECKTREECTRL = 24809
    };
////@end wxClipLibrarySelectionPanel member variables

    wxClipLibraryCollectionSource*  m_source;
    wxClipIdentifierArray           m_selections;
    wxList                          m_documentSelections;
    bool                            m_autoCheckParents;
};

/*!
 * wxClipSelectionTreeItemData
 * Holds the data for each tree item.
 */

class wxClipSelectionTreeItemData: public wxCheckTreeItemData
{
public:
    wxClipSelectionTreeItemData() {}

    wxClipIdentifier m_treeNode;
};

#endif
    // _CLIPSLIBRARYCLIPSELECTIONDIALOG_H_
