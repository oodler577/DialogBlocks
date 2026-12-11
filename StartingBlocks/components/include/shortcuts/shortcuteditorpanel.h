/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuteditorpanel.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/02/2011 19:55:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _SHORTCUTEDITORPANEL_H_
#define _SHORTCUTEDITORPANEL_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/treectrl.h"
#include "wx/valgen.h"
#include "wx/srchctrl.h"
////@end includes

#include "wx/dynarray.h"

#include "shortcuts/shortcuts.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxTreeCtrl;
class wxBoxSizer;
class wxSearchCtrl;
////@end forward declarations

class wxShortcutEditorTreeData;

WX_DECLARE_STRING_HASH_MAP(wxShortcutEditorTreeData*, wxShortcutEditorTreeDataHashMap);

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_SHORTCUTEDITORPANEL 10000
#define ID_SHORTCUTEDITORPANEL_TREECTRL 10001
#define ID_SHORTCUTEDITORPANEL_EDIT 10003
#define ID_SHORTCUTEDITORPANEL_ADD 10005
#define ID_SHORTCUTEDITORPANEL_REMOVE 10004
#define ID_SHORTCUTEDITORPANEL_RESET 10010
#define ID_SHORTCUTEDITORPANEL_PURGE 10013
#define ID_SHORTCUTEDITORPANEL_EXPANDALL 10007
#define ID_SHORTCUTEDITORPANEL_COLLAPSEALL 10008
#define ID_SHORTCUTEDITORPANEL_DESCRIPTION 10009
#define ID_SHORTCUTEDITORPANEL_MATCHES 10002
#define ID_SHORTCUTEDITORPANEL_ONLYSHOWSHORTCUTS 10011
#define ID_SHORTCUTEDITORPANEL_MATCHNAMEANDCATEGORY 10012
#define ID_SHORTCUTEDITORPANEL_SEARCHCTRL 10006
#define SYMBOL_WXSHORTCUTEDITORPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WXSHORTCUTEDITORPANEL_TITLE wxEmptyString
#define SYMBOL_WXSHORTCUTEDITORPANEL_IDNAME ID_SHORTCUTEDITORPANEL
#define SYMBOL_WXSHORTCUTEDITORPANEL_SIZE wxSize(267, 185)
#define SYMBOL_WXSHORTCUTEDITORPANEL_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxShortcutEditorPanel class declaration
 */

class wxShortcutEditorPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxShortcutEditorPanel )
    DECLARE_EVENT_TABLE()

public:
    enum { Match_Name_And_Category, Match_Name, Match_Category, Match_Shortcut };

    /// Constructors
    wxShortcutEditorPanel();
    wxShortcutEditorPanel( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXSHORTCUTEDITORPANEL_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTEDITORPANEL_SIZE, long style = SYMBOL_WXSHORTCUTEDITORPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXSHORTCUTEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXSHORTCUTEDITORPANEL_POSITION, const wxSize& size = SYMBOL_WXSHORTCUTEDITORPANEL_SIZE, long style = SYMBOL_WXSHORTCUTEDITORPANEL_STYLE );

    /// Destructor
    ~wxShortcutEditorPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Get a pointer to the shortcut manager
    static wxShortcutManager* GetShortcutManager() { return sm_shortcutManager; }

    /// Set a pointer to the shortcut manager
    static void SetShortcutManager(wxShortcutManager* manager) { sm_shortcutManager = manager; }

    /// Populate the shortcut tree
    bool PopulateShortcutsTree();

    /// Find the node corresponding to this category (sub)path
    wxShortcutEditorTreeData* FindCategoryNode(const wxString& categoryPath);
    
    /// Find the node by shortcut object
    wxShortcutEditorTreeData* FindNode(wxShortcut* shortcut);
    
    /// Transfer data
    bool TransferDataToWindow();

    wxString GetShortcutItemText(const wxShortcut& shortcut);

    void Edit();

    wxString GetShortcutLongLabel(const wxShortcut& shortcut);
    void UpdateDescription(const wxShortcut& shortcut);

    void UpdateMatchLists();
    void SelectMatch(int sel);

    wxShortcutEditorTreeData* GetSelectionData() const;

    int GetInitialFavouriteId() const { return m_initialFavouriteId; }
    void SetInitialFavouriteId(int id) { m_initialFavouriteId = id; }

    bool GetReadOnlyStyles() const { return m_readOnlyStyles; }
    void SetReadOnlyStyles(bool b) { m_readOnlyStyles = b; }

////@begin wxShortcutEditorPanel event handler declarations

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_SHORTCUTEDITORPANEL_TREECTRL
    void OnShortcuteditorpanelTreectrlSelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_SHORTCUTEDITORPANEL_TREECTRL
    void OnShortcuteditorpanelTreectrlItemActivated( wxTreeEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_EDIT
    void OnShortcuteditorpanelEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_EDIT
    void OnShortcuteditorpanelEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_ADD
    void OnShortcuteditorpanelAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_ADD
    void OnShortcuteditorpanelAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_REMOVE
    void OnShortcuteditorpanelRemoveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_REMOVE
    void OnShortcuteditorpanelRemoveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_RESET
    void OnShortcuteditorpanelResetClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_PURGE
    void OnShortcuteditorpanelPurgeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_PURGE
    void OnShortcuteditorpanelPurgeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_EXPANDALL
    void OnShortcuteditorpanelExpandallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_COLLAPSEALL
    void OnShortcuteditorpanelCollapseallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_SHORTCUTEDITORPANEL_MATCHES
    void OnShortcuteditorpanelMatchesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_SHORTCUTEDITORPANEL_ONLYSHOWSHORTCUTS
    void OnShortcuteditorpanelOnlyshowshortcutsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_SHORTCUTEDITORPANEL_MATCHNAMEANDCATEGORY
    void OnShortcuteditorpanelMatchnameandcategorySelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_SHORTCUTEDITORPANEL_SEARCHCTRL
    void OnShortcuteditorpanelSearchctrlTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_SHORTCUTEDITORPANEL_SEARCHCTRL
    void OnShortcuteditorpanelSearchctrlEnter( wxCommandEvent& event );

////@end wxShortcutEditorPanel event handler declarations

////@begin wxShortcutEditorPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxShortcutEditorPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxShortcutEditorPanel member variables
    wxTreeCtrl* m_treeCtrl;
    wxBoxSizer* m_buttonSizer;
    wxButton* m_purgeButton;
    wxStaticText* m_descriptionCtrl;
    wxListBox* m_matchesListCtrl;
    wxSearchCtrl* m_searchCtrl;
////@end wxShortcutEditorPanel member variables

    // After the tree is populated, this has a pointer to the last-added item,
    // the first link in the chain to be traversed when necessary.
    wxShortcutEditorTreeData*       m_treeData;
    static wxShortcutManager*       sm_shortcutManager;
    wxShortcutEditorTreeDataHashMap m_treeDataHashMap;
    wxShortcutUtils                 m_utils;

    wxArrayString                   m_matchDescriptions;
    wxArrayString                   m_matchPaths;
    int                             m_initialFavouriteId;    
    bool                            m_disableUpdates;
    int                             m_matchMode;
    bool                            m_showItemsWithShortcutsOnly;
    bool                            m_readOnlyStyles;
};

class wxShortcutEditorTreeData: public wxTreeItemData
{
public:
    // For shortcut leaf nodes
    wxShortcutEditorTreeData(wxShortcutEditorTreeData** previous, wxShortcut* shortcut);
    // For category nodes
    wxShortcutEditorTreeData(wxShortcutEditorTreeData** previous, const wxString& category);
    ~wxShortcutEditorTreeData();

    wxShortcut* GetShortcut() const { return m_shortcut; }
    const wxString& GetCategory() const { return m_category; }

    const wxTreeItemId& GetTreeItemId() const { return m_treeItemId; }
    void SetTreeItemId(wxTreeItemId& id) { m_treeItemId = id; }

    wxShortcutEditorTreeData* GetNext() const { return m_next; }
    wxShortcutEditorTreeData* GetPrevious() const { return m_previous; }

protected:
    wxShortcut*                 m_shortcut;
    wxTreeItemId                m_treeItemId;
    wxShortcutEditorTreeData*   m_next;
    wxShortcutEditorTreeData*   m_previous;
    wxShortcutEditorTreeData**  m_startPtr;
    wxString                    m_category;
};

#endif
    // _SHORTCUTEDITORPANEL_H_
