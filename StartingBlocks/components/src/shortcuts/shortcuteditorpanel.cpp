/////////////////////////////////////////////////////////////////////////////
// Name:        shortcuteditorpanel.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/02/2011 19:55:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "shortcuts/shortcuteditorpanel.h"
#include "shortcuts/shortcutitemeditordialog.h"
#include "shortcuts/shortcuteditordialog.h"

////@begin XPM images
////@end XPM images

/*
Start with root. Then pass root data to first child, so

  child1->m_next = root
  child1->m_previous = child2

  Then next ones would be

  child2->m_next = child1
  child2->m_previous = child3

  child3->m_next = child2
  child3->m_previous = NULL

  Say we delete child2. We would want child3->m_next to then point to child1.
  In other words, when we added child3 we want to record child2->m_previous = child3

  */

wxShortcutEditorTreeData::wxShortcutEditorTreeData(wxShortcutEditorTreeData** previous, wxShortcut* shortcut)
{
    m_previous = NULL;
    m_startPtr = previous;

    m_shortcut = shortcut;
    m_next = *previous;
    *previous = this;

    if (m_next)
        m_next->m_previous = this;
}

wxShortcutEditorTreeData::wxShortcutEditorTreeData(wxShortcutEditorTreeData** previous, const wxString& category)
{
    m_previous = NULL;
    m_startPtr = previous;

    m_shortcut = NULL;
    m_category = category;
    m_next = *previous;
    *previous = this;

    if (m_next)
        m_next->m_previous = this;
}

wxShortcutEditorTreeData::~wxShortcutEditorTreeData()
{
    if (*m_startPtr == this)
        (*m_startPtr) = m_next;

    if (m_next)
        m_next->m_previous = m_previous;
    if (m_previous)
        m_previous->m_next = m_next;
}

/*
 * wxShortcutEditorPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxShortcutEditorPanel, wxPanel )

wxShortcutManager* wxShortcutEditorPanel::sm_shortcutManager = NULL;

/*
 * wxShortcutEditorPanel event table definition
 */

BEGIN_EVENT_TABLE( wxShortcutEditorPanel, wxPanel )

////@begin wxShortcutEditorPanel event table entries
    EVT_TREE_SEL_CHANGED( ID_SHORTCUTEDITORPANEL_TREECTRL, wxShortcutEditorPanel::OnShortcuteditorpanelTreectrlSelChanged )
    EVT_TREE_ITEM_ACTIVATED( ID_SHORTCUTEDITORPANEL_TREECTRL, wxShortcutEditorPanel::OnShortcuteditorpanelTreectrlItemActivated )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_EDIT, wxShortcutEditorPanel::OnShortcuteditorpanelEditClick )
    EVT_UPDATE_UI( ID_SHORTCUTEDITORPANEL_EDIT, wxShortcutEditorPanel::OnShortcuteditorpanelEditUpdate )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_ADD, wxShortcutEditorPanel::OnShortcuteditorpanelAddClick )
    EVT_UPDATE_UI( ID_SHORTCUTEDITORPANEL_ADD, wxShortcutEditorPanel::OnShortcuteditorpanelAddUpdate )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_REMOVE, wxShortcutEditorPanel::OnShortcuteditorpanelRemoveClick )
    EVT_UPDATE_UI( ID_SHORTCUTEDITORPANEL_REMOVE, wxShortcutEditorPanel::OnShortcuteditorpanelRemoveUpdate )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_RESET, wxShortcutEditorPanel::OnShortcuteditorpanelResetClick )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_PURGE, wxShortcutEditorPanel::OnShortcuteditorpanelPurgeClick )
    EVT_UPDATE_UI( ID_SHORTCUTEDITORPANEL_PURGE, wxShortcutEditorPanel::OnShortcuteditorpanelPurgeUpdate )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_EXPANDALL, wxShortcutEditorPanel::OnShortcuteditorpanelExpandallClick )
    EVT_BUTTON( ID_SHORTCUTEDITORPANEL_COLLAPSEALL, wxShortcutEditorPanel::OnShortcuteditorpanelCollapseallClick )
    EVT_LISTBOX( ID_SHORTCUTEDITORPANEL_MATCHES, wxShortcutEditorPanel::OnShortcuteditorpanelMatchesSelected )
    EVT_CHECKBOX( ID_SHORTCUTEDITORPANEL_ONLYSHOWSHORTCUTS, wxShortcutEditorPanel::OnShortcuteditorpanelOnlyshowshortcutsClick )
    EVT_CHOICE( ID_SHORTCUTEDITORPANEL_MATCHNAMEANDCATEGORY, wxShortcutEditorPanel::OnShortcuteditorpanelMatchnameandcategorySelected )
    EVT_TEXT( ID_SHORTCUTEDITORPANEL_SEARCHCTRL, wxShortcutEditorPanel::OnShortcuteditorpanelSearchctrlTextUpdated )
    EVT_TEXT_ENTER( ID_SHORTCUTEDITORPANEL_SEARCHCTRL, wxShortcutEditorPanel::OnShortcuteditorpanelSearchctrlEnter )
////@end wxShortcutEditorPanel event table entries

END_EVENT_TABLE()


/*
 * wxShortcutEditorPanel constructors
 */

wxShortcutEditorPanel::wxShortcutEditorPanel()
{
    Init();
}

wxShortcutEditorPanel::wxShortcutEditorPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxShortcutEditorPanel creator
 */

bool wxShortcutEditorPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxShortcutEditorPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxShortcutEditorPanel creation
    return true;
}


/*
 * wxShortcutEditorPanel destructor
 */

wxShortcutEditorPanel::~wxShortcutEditorPanel()
{
    m_treeCtrl->DeleteAllItems();

////@begin wxShortcutEditorPanel destruction
////@end wxShortcutEditorPanel destruction
}


/*
 * Member initialisation
 */

void wxShortcutEditorPanel::Init()
{
    m_treeData = NULL;
    m_matchMode = Match_Name_And_Category;
    m_showItemsWithShortcutsOnly = false;
    m_disableUpdates = false;
    m_initialFavouriteId = -1;
    m_readOnlyStyles = true;

////@begin wxShortcutEditorPanel member initialisation
    m_treeCtrl = NULL;
    m_buttonSizer = NULL;
    m_purgeButton = NULL;
    m_descriptionCtrl = NULL;
    m_matchesListCtrl = NULL;
    m_searchCtrl = NULL;
////@end wxShortcutEditorPanel member initialisation
}


/*
 * Control creation for wxShortcutEditorPanel
 */

void wxShortcutEditorPanel::CreateControls()
{    
////@begin wxShortcutEditorPanel content construction
    wxShortcutEditorPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Shortcuts:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 2, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_treeCtrl = new wxTreeCtrl( itemPanel1, ID_SHORTCUTEDITORPANEL_TREECTRL, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(240, 148)), wxTR_HAS_BUTTONS |wxTR_LINES_AT_ROOT|wxTR_HIDE_ROOT|wxTR_SINGLE|wxSUNKEN_BORDER );
    m_treeCtrl->SetHelpText(_("Double-click to edit a shortcut."));
    if (wxShortcutEditorPanel::ShowToolTips())
        m_treeCtrl->SetToolTip(_("Double-click to edit a shortcut."));
    itemBoxSizer5->Add(m_treeCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_buttonSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Edits the selected shortcut."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemButton8->SetToolTip(_("Edits the selected shortcut."));
    m_buttonSizer->Add(itemButton8, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Adds a symbol shortcut to the Symbols category."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemButton9->SetToolTip(_("Adds a symbol shortcut to the Symbols category."));
    m_buttonSizer->Add(itemButton9, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_REMOVE, _("&Remove"), wxDefaultPosition, wxDefaultSize, 0 );
    m_buttonSizer->Add(itemButton10, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_RESET, _("&Reset"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Resets all shortcuts to their original settings."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemButton11->SetToolTip(_("Resets all shortcuts to their original settings."));
    m_buttonSizer->Add(itemButton11, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_purgeButton = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_PURGE, _("&Purge"), wxDefaultPosition, wxDefaultSize, 0 );
    m_purgeButton->SetHelpText(_("Removes obsolete style shortcut entries."));
    if (wxShortcutEditorPanel::ShowToolTips())
        m_purgeButton->SetToolTip(_("Removes obsolete style shortcut entries."));
    m_buttonSizer->Add(m_purgeButton, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_buttonSizer->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_EXPANDALL, _("E&xpand All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Expands the shortcut tree."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemButton14->SetToolTip(_("Expands the shortcut tree."));
    m_buttonSizer->Add(itemButton14, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemPanel1, ID_SHORTCUTEDITORPANEL_COLLAPSEALL, _("C&ollapse All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Collapses the shortcut tree."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemButton15->SetToolTip(_("Collapses the shortcut tree."));
    m_buttonSizer->Add(itemButton15, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxStaticText( itemPanel1, ID_SHORTCUTEDITORPANEL_DESCRIPTION, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_descriptionCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Matches:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText17, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_matchesListCtrlStrings;
    m_matchesListCtrl = new wxListBox( itemPanel1, ID_SHORTCUTEDITORPANEL_MATCHES, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(-1, 43)), m_matchesListCtrlStrings, wxLB_SINGLE );
    m_matchesListCtrl->SetHelpText(_("Shows the matching shortcuts."));
    if (wxShortcutEditorPanel::ShowToolTips())
        m_matchesListCtrl->SetToolTip(_("Shows the matching shortcuts."));
    itemBoxSizer3->Add(m_matchesListCtrl, 1, wxGROW|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer19, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox20 = new wxCheckBox( itemPanel1, ID_SHORTCUTEDITORPANEL_ONLYSHOWSHORTCUTS, _("&Only show items with shortcuts"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox20->SetValue(false);
    itemCheckBox20->SetHelpText(_("Check to filter out items without shortcuts."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemCheckBox20->SetToolTip(_("Check to filter out items without shortcuts."));
    itemBoxSizer19->Add(itemCheckBox20, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer19->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString itemChoice22Strings;
    itemChoice22Strings.Add(_("Match Name and Category"));
    itemChoice22Strings.Add(_("Match Name"));
    itemChoice22Strings.Add(_("Match Category"));
    itemChoice22Strings.Add(_("Match Shortcut"));
    wxChoice* itemChoice22 = new wxChoice( itemPanel1, ID_SHORTCUTEDITORPANEL_MATCHNAMEANDCATEGORY, wxDefaultPosition, wxDefaultSize, itemChoice22Strings, 0 );
    itemChoice22->SetStringSelection(_("Match Name and Category"));
    itemChoice22->SetHelpText(_("The match mode."));
    if (wxShortcutEditorPanel::ShowToolTips())
        itemChoice22->SetToolTip(_("The match mode."));
    itemBoxSizer19->Add(itemChoice22, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_searchCtrl = new wxSearchCtrl( itemPanel1, ID_SHORTCUTEDITORPANEL_SEARCHCTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
    m_searchCtrl->SetHelpText(_("Type to search for a shortcut."));
    if (wxShortcutEditorPanel::ShowToolTips())
        m_searchCtrl->SetToolTip(_("Type to search for a shortcut."));
    itemBoxSizer3->Add(m_searchCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    // Set validators
    itemCheckBox20->SetValidator( wxGenericValidator(& m_showItemsWithShortcutsOnly) );
    itemChoice22->SetValidator( wxGenericValidator(& m_matchMode) );
////@end wxShortcutEditorPanel content construction

    if (sm_shortcutManager && !sm_shortcutManager->CanPurgeObsoleteShortcuts())
    {
        m_buttonSizer->Show(m_purgeButton, false);
    }
}

/*
 * Should we show tooltips?
 */

bool wxShortcutEditorPanel::ShowToolTips()
{
    if (wxShortcutEditorDialog::GetUICustomization())
        return wxShortcutEditorDialog::GetUICustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxShortcutEditorPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxShortcutEditorPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxShortcutEditorPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxShortcutEditorPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxShortcutEditorPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxShortcutEditorPanel icon retrieval
}

// Transfer data
bool wxShortcutEditorPanel::TransferDataToWindow()
{
    m_disableUpdates = true;

    wxPanel::TransferDataToWindow();
    PopulateShortcutsTree();
    UpdateMatchLists();
    
    m_disableUpdates = false;

    // Don't display initial one again on refresh
    m_initialFavouriteId = -1;

    m_searchCtrl->SetFocus();
    
    return true;
}

// Populate the shortcut tree
bool wxShortcutEditorPanel::PopulateShortcutsTree()
{
    if (!sm_shortcutManager)
        return false;

    m_treeDataHashMap.clear();
    m_treeCtrl->DeleteAllItems();
    m_treeData = NULL;

    wxShortcutEditorTreeData* item = new wxShortcutEditorTreeData(& m_treeData, wxEmptyString);
    wxTreeItemId rootId = m_treeCtrl->AddRoot(_("Shortcuts"), -1, -1, item);
    item->SetTreeItemId(rootId);

    wxTreeItemId selectedItem;

    int i;
    for (i = 0; i < sm_shortcutManager->GetShortcuts().GetCount(); i++)
    {
        wxShortcut& shortcut = sm_shortcutManager->GetShortcuts().GetShortcuts()[i];

        wxString category = shortcut.GetCategory();
        wxArrayString categories = wxShortcut::GetCategoryArray(category);

        wxString categoryPath;
        wxTreeItemId parentId = rootId;

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString categoryNodeName = categories[j];
            if (!categoryPath.IsEmpty())
                categoryPath += wxT("/");
            categoryPath += categoryNodeName;

            wxShortcutEditorTreeData* item = FindCategoryNode(categoryPath);
            if (!item)
            {
                item = new wxShortcutEditorTreeData(& m_treeData, categoryPath);
                wxTreeItemId itemId = m_treeCtrl->AppendItem(parentId, wxGetTranslation(categoryNodeName), -1, -1, item);
                item->SetTreeItemId(itemId);
                m_treeCtrl->SetItemBold(itemId, true);

                m_treeDataHashMap[categoryPath] = item;
            }
            parentId = item->GetTreeItemId();
        }

        wxShortcutEditorTreeData* shortcutItem = new wxShortcutEditorTreeData(& m_treeData, & shortcut);

        wxString treeLabel(GetShortcutItemText(shortcut));

        wxTreeItemId itemId = m_treeCtrl->AppendItem(parentId, treeLabel, -1, -1, shortcutItem);
        shortcutItem->SetTreeItemId(itemId);

        if (m_initialFavouriteId != -1 && m_initialFavouriteId == shortcut.GetCmd())
            selectedItem = itemId;
    }

    if (!sm_shortcutManager->GetCategoryForSymbols().IsEmpty())
    {
        wxShortcutEditorTreeData* data = FindCategoryNode(sm_shortcutManager->GetCategoryForSymbols());
        if (!data)
        {
            data = new wxShortcutEditorTreeData(& m_treeData, sm_shortcutManager->GetCategoryForSymbols());
            wxTreeItemId itemId = m_treeCtrl->AppendItem(rootId, sm_shortcutManager->GetCategoryForSymbols(), -1, -1, data);
            m_treeCtrl->SetItemBold(itemId);
            data->SetTreeItemId(itemId);

            m_treeDataHashMap[sm_shortcutManager->GetCategoryForSymbols()] = data;
        }
    }

    wxTreeItemId firstItem;

    wxTreeItemIdValue cookie;
    for ( wxTreeItemId idCurr = m_treeCtrl->GetFirstChild(m_treeCtrl->GetRootItem(), cookie);
          idCurr.IsOk();
          idCurr = m_treeCtrl->GetNextChild(m_treeCtrl->GetRootItem(), cookie) )
    {
        if (!firstItem.IsOk())
            firstItem = idCurr;
        m_treeCtrl->ExpandAllChildren(idCurr);
    }
    if (selectedItem.IsOk())
    {
        m_treeCtrl->SelectItem(selectedItem);
        m_treeCtrl->EnsureVisible(selectedItem);
    }
    else if (firstItem.IsOk())
    {
        m_treeCtrl->SelectItem(firstItem);
        m_treeCtrl->EnsureVisible(firstItem);
    }
#if 0
    wxShortcutEditorTreeData* firstItem = FindCategoryNode(wxT("Commands"));
    if (firstItem)
        m_treeCtrl->SelectItem(firstItem->GetTreeItemId());
#endif
    return true;
}

wxString wxShortcutEditorPanel::GetShortcutItemText(const wxShortcut& shortcut)
{
    wxString treeLabel(wxGetTranslation(shortcut.GetName()));
    
    // TODO: append accelerator if any
    wxString accelInfo;
    if (shortcut.GetPrimaryShortcut().IsEnabled())
        accelInfo << m_utils.MakeShortcutStringMacFriendly(shortcut.GetPrimaryShortcut());
    if (shortcut.GetSecondaryShortcut().IsEnabled())
    {
        wxString editorShortcut = m_utils.MakeShortcutStringMacFriendly(sm_shortcutManager->GetEditorShortcut().GetPrimaryShortcut());
        if (!accelInfo.IsEmpty())
            accelInfo += wxT(", ");
        accelInfo << editorShortcut + wxString(wxT(" ")) + m_utils.MakeShortcutStringMacFriendly(shortcut.GetSecondaryShortcut());
    }
    
    if (!accelInfo.IsEmpty())
        treeLabel = treeLabel + wxT(" (") + accelInfo + wxT(")");

    return treeLabel;
}    

wxShortcutEditorTreeData* wxShortcutEditorPanel::FindCategoryNode(const wxString& categoryPath)
{
    wxShortcutEditorTreeDataHashMap::iterator entry = m_treeDataHashMap.find(categoryPath);

    if (entry != m_treeDataHashMap.end())
        return entry->second;

    // Fall back to search

    wxShortcutEditorTreeData* item = m_treeData;
    while (item)
    {
        if (item->GetCategory() == categoryPath)
            return item;
        item = item->GetNext();
    }
    return NULL;
}

// Find the node by shortcut object
wxShortcutEditorTreeData* wxShortcutEditorPanel::FindNode(wxShortcut* shortcut)
{
    wxShortcutEditorTreeData* item = m_treeData;
    while (item)
    {
        if (item->GetShortcut() == shortcut)
            return item;
        item = item->GetNext();
    }
    return NULL;
}

void wxShortcutEditorPanel::UpdateMatchLists()
{
    wxString searchText = m_searchCtrl->GetValue();
    m_matchDescriptions.Clear();
    m_matchPaths.Clear();

    bool ok = true;

    wxString searchTextLower = searchText.Lower();
    wxShortcutInfo searchShortcut;
    if (m_matchMode == Match_Shortcut)
    {
        if (!searchShortcut.ParseShortcut(searchText))
            ok = false;
    }

    if (ok)
    {
        int i;
        for (i = 0; i < sm_shortcutManager->GetShortcuts().GetCount(); i++)
        {
            const wxShortcut& shortcut = sm_shortcutManager->GetShortcuts().GetShortcuts()[i];
            wxString name = shortcut.GetName().Lower();
            wxString category = shortcut.GetCategory().Lower();

            bool matches = false;
            if (searchTextLower.IsEmpty())
                matches = true;
            else if (m_matchMode == Match_Name_And_Category && (name.Find(searchTextLower) != wxNOT_FOUND || category.Find(searchTextLower) != wxNOT_FOUND))
                matches = true;
            else if (m_matchMode == Match_Name && (name.Find(searchTextLower) != wxNOT_FOUND))
                matches = true;
            else if (m_matchMode == Match_Category && (category.Find(searchTextLower) != wxNOT_FOUND))
                matches = true;
            else if (m_matchMode == Match_Shortcut && (searchShortcut == shortcut.GetPrimaryShortcut() || searchShortcut == shortcut.GetSecondaryShortcut()))
                matches = true;

            if (matches && m_showItemsWithShortcutsOnly && !shortcut.GetPrimaryShortcut().IsEnabled() && !shortcut.GetSecondaryShortcut().IsEnabled())
                matches = false;

            if (matches)
            {
                m_matchDescriptions.Add(GetShortcutLongLabel(shortcut));
                m_matchPaths.Add(shortcut.GetCategory() + wxT("/") + shortcut.GetName());
            }
        }
    }

    m_matchesListCtrl->Clear();
    m_matchesListCtrl->Append(m_matchDescriptions);
    if (m_matchPaths.GetCount() > 0)
    {
        m_matchesListCtrl->SetSelection(0);

        if (m_initialFavouriteId == -1)
            SelectMatch(0);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_EDIT
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelEditClick( wxCommandEvent& event )
{
    Edit();
}

wxShortcutEditorTreeData* wxShortcutEditorPanel::GetSelectionData() const
{
    wxTreeItemId treeId = m_treeCtrl->GetSelection();
    if (treeId.IsOk())
    {
        wxShortcutEditorTreeData* item = (wxShortcutEditorTreeData*) m_treeCtrl->GetItemData(treeId);
        return item;
    }
    return NULL;
}

void wxShortcutEditorPanel::Edit()
{
    wxTreeItemId treeId = m_treeCtrl->GetSelection();
    if (treeId.IsOk())
    {
        wxShortcutEditorTreeData* item = (wxShortcutEditorTreeData*) m_treeCtrl->GetItemData(treeId);
        if (item && item->GetShortcut())
        {
            if (sm_shortcutManager->EditShortcut(* (item->GetShortcut()), this))
            {
                wxString label = GetShortcutItemText(* (item->GetShortcut()));
                m_treeCtrl->SetItemText(item->GetTreeItemId(), label);

                UpdateDescription(*(item->GetShortcut()));
            }
        }
    }
}

wxString wxShortcutEditorPanel::GetShortcutLongLabel(const wxShortcut& shortcut)
{
    wxString label = GetShortcutItemText(shortcut);
    if (!shortcut.GetDescription().IsEmpty())
    {
        label += wxT(": ");
        label += wxGetTranslation(shortcut.GetDescription());
    }
    return label;
}

void wxShortcutEditorPanel::UpdateDescription(const wxShortcut& shortcut)
{
    wxString label = GetShortcutLongLabel(shortcut);
    m_descriptionCtrl->SetLabel(label);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_EDIT
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelEditUpdate( wxUpdateUIEvent& event )
{
    wxTreeItemId treeId = m_treeCtrl->GetSelection();
    if (treeId.IsOk())
    {
        wxShortcutEditorTreeData* item = (wxShortcutEditorTreeData*) m_treeCtrl->GetItemData(treeId);
        if (item && item->GetShortcut())
        {
            if (GetReadOnlyStyles() && item->GetShortcut()->GetCategory().Find(wxT("Styles/")) != wxNOT_FOUND)
            {
                event.Enable(false);
                return;
            }
 
            event.Enable(true);
            return;
        }
    }
    event.Enable(false);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_EXPANDALL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelExpandallClick( wxCommandEvent& WXUNUSED(event) )
{
    wxTreeItemIdValue cookie;
    for ( wxTreeItemId idCurr = m_treeCtrl->GetFirstChild(m_treeCtrl->GetRootItem(), cookie);
          idCurr.IsOk();
          idCurr = m_treeCtrl->GetNextChild(m_treeCtrl->GetRootItem(), cookie) )
    {
        m_treeCtrl->ExpandAllChildren(idCurr);
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_COLLAPSEALL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelCollapseallClick( wxCommandEvent& WXUNUSED(event) )
{
    wxTreeItemIdValue cookie;
    for ( wxTreeItemId idCurr = m_treeCtrl->GetFirstChild(m_treeCtrl->GetRootItem(), cookie);
          idCurr.IsOk();
          idCurr = m_treeCtrl->GetNextChild(m_treeCtrl->GetRootItem(), cookie) )
    {
        m_treeCtrl->CollapseAllChildren(idCurr);
    }
}


/*
 * wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_SHORTCUTEDITORPANEL_TREECTRL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelTreectrlItemActivated( wxTreeEvent& WXUNUSED(event) )
{
    Edit();
}


/*
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_SHORTCUTEDITORPANEL_TREECTRL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelTreectrlSelChanged( wxTreeEvent& event )
{
    wxShortcutEditorTreeData* item = (wxShortcutEditorTreeData*) m_treeCtrl->GetItemData(event.GetItem());
    if (item && item->GetShortcut())
    {
        UpdateDescription((*item->GetShortcut()));
    }
    else
        m_descriptionCtrl->SetLabel(wxEmptyString);
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_SHORTCUTEDITORPANEL_SEARCHCTRL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelSearchctrlTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    UpdateMatchLists();
}


/*
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_SHORTCUTEDITORPANEL_SEARCHCTRL
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelSearchctrlEnter( wxCommandEvent& WXUNUSED(event) )
{
    UpdateMatchLists();
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_SHORTCUTEDITORPANEL_MATCHES
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelMatchesSelected( wxCommandEvent& event )
{
    SelectMatch(event.GetSelection());
}

void wxShortcutEditorPanel::SelectMatch(int sel)
{
    if (sel != -1)
    {
        wxString text = m_matchPaths[sel];
        int idx = sm_shortcutManager->GetShortcuts().FindByCategoryAndName(wxPathOnly(text), wxFileNameFromPath(text));
        if (idx != -1)
        {
            wxShortcut& shortcut = sm_shortcutManager->GetShortcuts().GetShortcuts()[idx];
            wxShortcutEditorTreeData* item = FindNode(& shortcut);
            if (item)
                m_treeCtrl->SelectItem(item->GetTreeItemId());
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_RESET
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelResetClick( wxCommandEvent& WXUNUSED(event) )
{
    int ans = wxMessageBox(_("Reset all shortcuts to their defaults?"), _("Reset Shortcuts"), wxICON_QUESTION|wxYES_NO, wxGetTopLevelParent(this));
    if (ans == wxYES)
    {
        if (sm_shortcutManager->Reset() > 0)
        {
            sm_shortcutManager->SetModified();
            PopulateShortcutsTree();
            UpdateMatchLists();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_ADD
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelAddClick( wxCommandEvent& WXUNUSED(event) )
{
    wxShortcutEditorTreeData* data = FindCategoryNode(sm_shortcutManager->GetCategoryForSymbols());
    if (data)
    {   
        wxShortcutItemEditorDialog dialog;
        dialog.SetShortcutManager(sm_shortcutManager);
        dialog.SetSymbolMode(true);
        dialog.SetNewShortcut(true);
        dialog.Create(wxGetTopLevelParent(this));

        wxShortcut shortcut;
        shortcut.SetType(wxT("symbol"));
        shortcut.SetCategory(sm_shortcutManager->GetCategoryForSymbols());

        dialog.SetShortcut(shortcut);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            sm_shortcutManager->SetModified();

            shortcut = dialog.GetShortcut();
            shortcut.SetCmd(wxWindow::NewControlId());
            // No, can't set font here, so don't add description with possibly unprintable symbol.
#if 0
            // Update the description if necessary
            if (shortcut.GetType() == wxT("symbol"))
                shortcut.SetDescription(wxString(_("Inserts")) + wxT(" \"") + shortcut.GetStringValue() + wxT("\""));
#endif
            
            wxString categoryPath = sm_shortcutManager->GetCategoryForSymbols();
            if (!categoryPath.IsEmpty())
                categoryPath += wxT("/");
            categoryPath += shortcut.GetName();

            sm_shortcutManager->GetShortcuts().AddShortcut(shortcut);
            int idx = sm_shortcutManager->GetShortcuts().FindByCategoryAndName(shortcut.GetCategory(), shortcut.GetName());
            wxShortcut& shortcutRef = sm_shortcutManager->GetShortcuts().GetShortcuts()[idx];

            wxString label = GetShortcutItemText(shortcut);

            wxShortcutEditorTreeData* shortcutItem = new wxShortcutEditorTreeData(& m_treeData, & shortcutRef);
            wxString treeLabel(GetShortcutItemText(shortcut));

            m_treeDataHashMap[categoryPath] = shortcutItem;

            wxTreeItemId itemId = m_treeCtrl->AppendItem(data->GetTreeItemId(), treeLabel, -1, -1, shortcutItem);
            m_treeCtrl->SelectItem(itemId);
            shortcutItem->SetTreeItemId(itemId);
            
            UpdateDescription(shortcut);
            // No, since this will cause the current selection to change again.
            //UpdateMatchLists();
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_REMOVE
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelRemoveClick( wxCommandEvent& WXUNUSED(event) )
{
    wxShortcutEditorTreeData* data = GetSelectionData();
    if (data && data->GetShortcut() && data->GetShortcut()->GetCategory() == sm_shortcutManager->GetCategoryForSymbols())
    {
        wxString name = data->GetShortcut()->GetName();
        int ans = wxMessageBox(wxString::Format(_("Remove %s?"), name.c_str()), _("Remove Shortcut"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            int idx = sm_shortcutManager->GetShortcuts().FindByCategoryAndName(data->GetShortcut()->GetCategory(), data->GetShortcut()->GetName());
            if (idx != -1)
            {
                m_treeCtrl->Delete(data->GetTreeItemId());

                wxString categoryPath = sm_shortcutManager->GetCategoryForSymbols();
                if (!categoryPath.IsEmpty())
                    categoryPath += wxT("/");
                categoryPath += name;

                m_treeDataHashMap.erase(categoryPath);

                sm_shortcutManager->GetShortcuts().RemoveShortcut(idx);
                sm_shortcutManager->SetModified(true);
                UpdateMatchLists();
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_REMOVE
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelRemoveUpdate( wxUpdateUIEvent& event )
{
    wxShortcutEditorTreeData* data = GetSelectionData();
    event.Enable(data && data->GetShortcut() && data->GetShortcut()->GetCategory() == sm_shortcutManager->GetCategoryForSymbols());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_ADD
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!sm_shortcutManager->GetCategoryForSymbols().IsEmpty());
#if 0
    wxShortcutEditorTreeData* data = GetSelectionData();
    event.Enable(data && ((!data->GetCategory().IsEmpty() && data->GetCategory() == sm_shortcutManager->GetCategoryForSymbols()) ||
                          (data->GetShortcut() && data->GetShortcut()->GetType() == wxT("symbol"))));
#endif
}


/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_CHECKBOX
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelOnlyshowshortcutsClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_disableUpdates)
        return;
    TransferDataFromWindow();
    UpdateMatchLists();
}


/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CHOICE
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelMatchnameandcategorySelected( wxCommandEvent& WXUNUSED(event) )
{
    if (m_disableUpdates)
        return;
    TransferDataFromWindow();
    UpdateMatchLists();
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUTEDITORPANEL_PURGE
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelPurgeClick( wxCommandEvent& WXUNUSED(event) )
{
    int ans = wxMessageBox(_("Purge all obsolete shortcuts (delete those no longer mentioned in the project's style sheets)?"), _("Purge Shortcuts"), wxICON_QUESTION|wxYES_NO, wxGetTopLevelParent(this));
    if (ans == wxYES)
    {
        sm_shortcutManager->PurgeObsoleteShortcuts();
        sm_shortcutManager->SetModified();
        PopulateShortcutsTree();
        UpdateMatchLists();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUTEDITORPANEL_PURGE
 */

void wxShortcutEditorPanel::OnShortcuteditorpanelPurgeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_shortcutManager && sm_shortcutManager->CanPurgeObsoleteShortcuts());
}

