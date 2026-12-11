/////////////////////////////////////////////////////////////////////////////
// Name:        multihelppanel.cpp
// Purpose:     The UI for the multi-source help system
// Author:      
// Modified by: 
// Created:     05/04/2013 11:58:58
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "pch/pch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "multihelp/multihelppanel.h"
#include "uiutils/uiutils.h"
#include "uiutils/checktreectrl.h"
#include "uiutils/fixedsearchctrl.h"
#include "wx/tokenzr.h"

#if !wxCHECK_VERSION(2,9,0)
#define wxBRUSHSTYLE_SOLID wxSOLID
#endif

////@begin XPM images
////@end XPM images

/*!
 * wxMultiHelpListBox class
 */

IMPLEMENT_CLASS(wxMultiHelpListBox, wxHtmlListBoxEx)

BEGIN_EVENT_TABLE(wxMultiHelpListBox, wxHtmlListBoxEx)
END_EVENT_TABLE()

// int wxMultiHelpListBox::sm_usageCount = 0;

wxMultiHelpListBox::wxMultiHelpListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBoxEx(parent, id, pos, size, style)
{
    m_searchResults = NULL;
}

wxMultiHelpListBox::~wxMultiHelpListBox()
{
}

/// Returns the HTML for this item
wxString wxMultiHelpListBox::OnGetItem(size_t n) const
{
    wxString str;
    if (m_searchResults && (n < (size_t) m_searchResults->GetCount()))
    {
        wxMultiHelpSearchItem* item = m_searchResults->GetSearchItem((int) n);
        if (item && item->GetHandler())
        {
            str = item->GetHandler()->GetShortItemSummary(* item);
            if (str.IsEmpty())
                str = item->GetCachedListHtml();
            else
                item->SetCachedListHtml(str);
        }

    }

    return str;
}

/// Updates the list, for example if the results changed
void wxMultiHelpListBox::UpdateResults()
{
    if (m_searchResults)
        SetItemCount(m_searchResults->GetCount());
    else
        SetItemCount(0);

    RefreshAll();
}

/*
 * wxMultiHelpPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMultiHelpPanel, wxPanel )

/*
 * wxMultiHelpPanel event table definition
 */

BEGIN_EVENT_TABLE( wxMultiHelpPanel, wxPanel )

////@begin wxMultiHelpPanel event table entries
    EVT_TEXT_ENTER( ID_MULTIHELPPANEL_SEARCH, wxMultiHelpPanel::OnMultihelppanelSearchEnter )
    EVT_BUTTON( ID_MULTIHELPPANEL_DO_SEARCH, wxMultiHelpPanel::OnMultihelppanelDoSearchClick )
    EVT_BUTTON( ID_MULTIHELPPANEL_OPTIONS, wxMultiHelpPanel::OnMultihelppanelOptionsClick )
    EVT_CHECKBOX( ID_MULTIHELPPANEL_MATCH_CASE, wxMultiHelpPanel::OnMultihelppanelMatchCaseClick )
////@end wxMultiHelpPanel event table entries

    EVT_LISTBOX(ID_MULTIHELPPANEL_RESULTS, wxMultiHelpPanel::OnSelectResult)
    EVT_LISTBOX_DCLICK(ID_MULTIHELPPANEL_RESULTS, wxMultiHelpPanel::OnDoubleClickList)
    EVT_CHECKTREECTRL_TOGGLED(ID_MULTIHELPPANEL_CATEGORIES, wxMultiHelpPanel::OnCategoryToggled)
    EVT_HTML_LINK_CLICKED(wxID_ANY, wxMultiHelpPanel::OnURLClick)
    EVT_SEARCHCTRL_SEARCH_BTN(ID_MULTIHELPPANEL_SEARCH, wxMultiHelpPanel::OnMultihelppanelSearchEnter)
END_EVENT_TABLE()

/*
 * wxMultiHelpPanel constructors
 */

wxMultiHelpPanel::wxMultiHelpPanel()
{
    Init();
}

wxMultiHelpPanel::wxMultiHelpPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxMultiHelpPanel creator
 */

bool wxMultiHelpPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxMultiHelpPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxMultiHelpPanel creation
    return true;
}

/*
 * wxMultiHelpPanel destructor
 */

wxMultiHelpPanel::~wxMultiHelpPanel()
{
////@begin wxMultiHelpPanel destruction
////@end wxMultiHelpPanel destruction
}

/*
 * Member initialisation
 */

void wxMultiHelpPanel::Init()
{
    m_ignoreUpdates = false;
    m_infoPanel = NULL;
    m_optionsChanged = false;
    m_optionsShown = false;

////@begin wxMultiHelpPanel member initialisation
    m_topSizer = NULL;
    m_label = NULL;
    m_searchCtrl = NULL;
    m_searchButton = NULL;
    m_optionsButton = NULL;
    m_resultsCtrl = NULL;
#if defined(MULTIHELP_USE_INFO_PANE)
    m_descriptionCtrl = NULL;
#endif
    m_optionsSizer = NULL;
    m_categoriesCtrl = NULL;
    m_matchCaseCtrl = NULL;
////@end wxMultiHelpPanel member initialisation
}

/*
 * Control creation for wxMultiHelpPanel
 */

#if wxCHECK_VERSION(2,9,0) && defined(__WXMAC__) 
#define EXTRACHECKTREESTYLES wxTR_NO_LINES
#else
#define EXTRACHECKTREESTYLES 0
#endif

void wxMultiHelpPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxMultiHelpPanel content construction
    wxMultiHelpPanel* itemPanel1 = this;

    m_topSizer = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(m_topSizer);

    m_label = new wxStaticText( itemPanel1, wxID_STATIC, _("Search within help, commands and options"), wxDefaultPosition, wxDefaultSize, 0 );
    m_label->Show(false);
    m_topSizer->Add(m_label, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_searchCtrl = new wxFixedSearchCtrl( itemPanel1, ID_MULTIHELPPANEL_SEARCH, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
    itemBoxSizer4->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_searchButton = new wxMultiHelpSearchButton( itemPanel1, ID_MULTIHELPPANEL_DO_SEARCH, _("Search"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_searchButton->SetHelpText(_("Performs a search."));
    if (wxMultiHelpPanel::ShowToolTips())
        m_searchButton->SetToolTip(_("Performs a search."));
    itemBoxSizer4->Add(m_searchButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_optionsButton = new wxMultiHelpSearchButton( itemPanel1, ID_MULTIHELPPANEL_OPTIONS, _(">>"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_optionsButton->SetHelpText(_("Shows and hides search options."));
    if (wxMultiHelpPanel::ShowToolTips())
        m_optionsButton->SetToolTip(_("Shows and hides search options."));
    itemBoxSizer4->Add(m_optionsButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer8, 2, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_resultsCtrl = new wxMultiHelpListBox( itemPanel1, ID_MULTIHELPPANEL_RESULTS, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(67, 18)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer8->Add(m_resultsCtrl, 2, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

#if defined(MULTIHELP_USE_INFO_PANE)
    m_descriptionCtrl = new wxExternalControllerBook( itemPanel1, ID_MULTIHELPPANEL_DESCRIPTION, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(33, 18)), wxNO_BORDER );
    m_topSizer->Add(m_descriptionCtrl, 1, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

#endif

    m_optionsSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_optionsSizer, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_categoriesCtrl = new wxCheckTreeCtrl( itemPanel1, ID_MULTIHELPPANEL_CATEGORIES, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(93, 74)), wxTR_HIDE_ROOT|wxTR_SINGLE|EXTRACHECKTREESTYLES );
    m_optionsSizer->Add(m_categoriesCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_matchCaseCtrl = new wxCheckBox( itemPanel1, ID_MULTIHELPPANEL_MATCH_CASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchCaseCtrl->SetValue(false);
    m_matchCaseCtrl->SetHelpText(_("Check to match lower and upper case letters."));
    if (wxMultiHelpPanel::ShowToolTips())
        m_matchCaseCtrl->SetToolTip(_("Check to match lower and upper case letters."));
    m_optionsSizer->Add(m_matchCaseCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end wxMultiHelpPanel content construction

    m_searchCtrl->SetDescriptiveText(_("Search Help"));

    // Give more space for the search control on wxOSX/Cocoa
    // Actually, caused by SetFixedBestHeight below.
#if 0 // wxCHECK_VERSION(2,9,0) && defined(__WXMAC__)
    wxSizerItem* item = m_topSizer->GetItem(itemBoxSizer4);
    if (item)
        item->SetFlag(wxGROW|wxTOP|wxBOTTOM);
#endif

    // Seems to cause sizing problems on Mac
#ifndef __WXMAC__
    wxFont font(GetFont());
    font.SetWeight(wxFONTWEIGHT_BOLD);
    m_searchCtrl->SetFont(font);
#endif

    // This line causes clipping of bottom in wxOSX/Cocoa
#if defined(__WXMAC__) && !wxCHECK_VERSION(2,9,0)
    m_searchCtrl->SetFixedBestHeight(18);
#endif

    // Don't use tooltips, it's too annoying. So set this manually.
    
    SetHelpText(_("Search in manuals, commands and configurations."));
    m_resultsCtrl->SetHelpText(_("The search results."));
#if wxMULTIHELP_USE_INFO_PANE
    m_descriptionCtrl->SetHelpText(_("Summarizes the selected result."));
#endif

    m_resultsCtrl->SetSearchResults(& m_searchResults);
    
#if wxMULTIHELP_USE_INFO_PANE
    m_infoPanel = new wxMultiHelpInfoPanel(m_descriptionCtrl, wxID_ANY);
    m_descriptionCtrl->AddPage(m_infoPanel, wxT("info"));

    ShowInfo();
#endif

    ShowOptions(false);
}

/*
 * Should we show tooltips?
 */

bool wxMultiHelpPanel::ShowToolTips()
{
    return true;
}

// Show options
void wxMultiHelpPanel::ShowOptions(bool show)
{
    m_topSizer->Show(m_optionsSizer, show);
    if (show)
        m_optionsButton->SetLabel(wxT("<<"));
    else
        m_optionsButton->SetLabel(wxT(">>"));
    m_optionsShown = show;
    Layout();
}

wxMultiHelpPanel* wxMultiHelpPanel::GetMultiHelpPanel(const wxWindow* win)
{
    const wxWindow* p = win;
    while (p && !p->IsKindOf(CLASSINFO(wxMultiHelpPanel)))
    {
        p = p->GetParent();
    }
    wxMultiHelpPanel* parent = wxDynamicCast(p, wxMultiHelpPanel);
    return parent;
}


/*
 * Get bitmap resources
 */

wxBitmap wxMultiHelpPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxMultiHelpPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxMultiHelpPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxMultiHelpPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxMultiHelpPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxMultiHelpPanel icon retrieval
}

// Do search
bool wxMultiHelpPanel::DoSearch()
{
    wxString matchString = m_searchCtrl->GetValue();
    if (!matchString.IsEmpty() && m_searchResults.GetManager())
    {
        m_searchResults.ClearSearchItems();
        m_resultsCtrl->UpdateResults();

        wxBusyCursor busy;

        int flags = m_searchResults.GetManager()->GetSearchFlags();
        m_searchResults.GetManager()->Search(matchString, flags, m_searchResults);
        m_resultsCtrl->UpdateResults();

        if (m_searchResults.GetCount() > 0)
        {
            ShowResult(0);

            bool didActionForOneResult = false;

            const wxMultiHelpSearchItem& item = m_searchResults.GetSearchItems()[0];

            if (m_searchResults.GetCount() == 1 && item.GetHandler())
                didActionForOneResult = item.GetHandler()->OnFindOneResult(item, this);

            if (!didActionForOneResult)
                item.GetHandler()->OnAfterResultSelection(item, this);
        }
#if wxMULTIHELP_USE_INFO_PANE
        else
            ShowInfo(wxT("There were no results."));
#endif

        return true;
    }
    else
    {
#if wxMULTIHELP_USE_INFO_PANE
        ShowInfo();
#endif
        return false;
    }
}

// Set search field and do search 
bool wxMultiHelpPanel::Search(const wxString& searchText)
{
    m_searchCtrl->SetValue(searchText);
    m_searchCtrl->SetFocus();

#ifndef __WXMAC__
    // Work around a problem with not getting a focus event
    // for setting the foreground colour back, possibly related to
    // the panel being potentially hidden when this code is called.
    // The correct solution would be to set the correct colour
    // in SetValue.
    // Crashes on Mac, presumably because no text control found as is a
    // different implementation.
    if (m_searchCtrl->FindTextCtrl())
        m_searchCtrl->FindTextCtrl()->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif
    return DoSearch();
}

// Show result
void wxMultiHelpPanel::ShowResult(int n, bool selectItem)
{
    m_ignoreUpdates = true;

    if (selectItem)
        m_resultsCtrl->SetSelection(n);

#if wxMULTIHELP_USE_INFO_PANE
    wxMultiHelpSearchItem* item = m_searchResults.GetSearchItem((size_t) n);
    if (item && item->GetHandler())
    {
        wxPanel* page = item->GetHandler()->GetDisplayPanel(m_descriptionCtrl, *item);
        if (page)
        {
            item->GetHandler()->ShowItem(page, * item);
            int idx = m_descriptionCtrl->FindPage(page);
            if (idx != wxNOT_FOUND)
            {
                m_descriptionCtrl->SetSelection(idx);
            }
        }
    }
#endif

    m_ignoreUpdates = false;
}

#if wxMULTIHELP_USE_INFO_PANE
void wxMultiHelpPanel::ShowInfo(const wxString& text)
{
    int idx = m_descriptionCtrl->FindPage(m_infoPanel);
    if (idx != wxNOT_FOUND)
    {
        m_infoPanel->m_htmlWindow->SetPage(text);
        m_descriptionCtrl->SetSelection(idx);
    }
}

void wxMultiHelpPanel::ShowInfo()
{
    ShowInfo(_("Search in manuals, commands and configurations. Enter your search text and press return.<p>Use <b>&gt;&gt;</b> to view options, and <b>&lt;&lt;</b> to hide the options.<p>"));
}
#endif

// Respond to result selection
void wxMultiHelpPanel::OnSelectResult(wxCommandEvent& event)
{
    if (m_ignoreUpdates)
        return;

    int sel = event.GetSelection();
    ShowResult(sel, false);

    wxMultiHelpSearchItem* item = GetCurrentItem();
    if (item && item->GetHandler())
    {
        item->GetHandler()->OnAfterResultSelection(*item, this);
    }
}

void wxMultiHelpPanel::OnDoubleClickList(wxCommandEvent& WXUNUSED(event))
{
    GotoMatch();
}

void wxMultiHelpPanel::GotoMatch(const wxString& WXUNUSED(id))
{
    wxMultiHelpManager* manager = GetSearchManager();
    wxMultiHelpSearchItem* item = GetCurrentItem();
    if (manager && item)
    {
        wxPanel* page = this;
#if wxMULTIHELP_USE_INFO_PANE
        int selPage = m_descriptionCtrl->GetSelection();
        if (selPage != -1)
        {
            page = wxDynamicCast(m_descriptionCtrl->GetPage((size_t) selPage), wxPanel);
        }
#endif

        manager->GotoMatch(* item, page);
    }
}

// Clicks on HTML window
void wxMultiHelpPanel::OnURLClick(wxHtmlLinkEvent& event)
{
    wxMultiHelpSearchItem* item = GetCurrentItem();
    bool success = OnExecuteURL(event.GetLinkInfo().GetHref());
    if (!success && item && item->GetHandler())
    {
        success = item->GetHandler()->OnURLClick(this, item, event);
    }
    if (!success)
    {
        wxString url = event.GetLinkInfo().GetHref();
        wxStringTokenizer tok(url, wxT(":"));
        if (tok.HasMoreTokens())
        {
            wxString tok1 = tok.GetNextToken();
            wxString tok2 = tok.GetNextToken();
            if (tok1 == wxT("goto"))
            {
                GotoMatch(tok2);
                return;
            }
        }
        event.Skip();
    }
}

/// Fills in the categories tree
void wxMultiHelpPanel::FillCategories()
{
    if (!m_searchResults.GetManager())
        return;

    // Need to initialize handlers before calling members that might rely on the dialog, for example
    size_t i;
#if 0
    for (i = 0; i < m_searchResults.GetManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxMultiHelpHandler* handler = m_searchResults.GetManager()->GetSearchHandler(i);
        // handler->SetDialog(this);
    }
#endif

    SaveOptions();

    // Now reset the internal structures in case things changed (subcategories can come and go)
    for (i = 0; i < m_searchResults.GetManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxMultiHelpHandler* handler = m_searchResults.GetManager()->GetSearchHandler((int) i);
        handler->Initialize(); /* set up structures */
    }

    LoadOptions();

    m_categoriesCtrl->DeleteAllItems();

    wxTreeItemId rootId = m_categoriesCtrl->AddRoot(_("Categories"));

    for (i = 0; i < m_searchResults.GetManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxMultiHelpHandler* handler = m_searchResults.GetManager()->GetSearchHandler((int) i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString categoryName = categories[j];

            wxTreeItemId id = m_categoriesCtrl->AddCheckedItem(rootId, wxGetTranslation(categoryName), categoryName, handler->GetCategoryActive(categoryName));

            wxArrayString subcategories;
            handler->EnumerateSubcategories(categoryName, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategoryName = subcategories[k];

                m_categoriesCtrl->AddCheckedItem(id, wxGetTranslation(subcategoryName), subcategoryName, handler->GetSubcategoryActive(categoryName, subcategoryName));
            }

            if (subcategories.GetCount() > 0)
                m_categoriesCtrl->Expand(id);
        }
    }

    wxTreeItemIdValue cookie;
    wxTreeItemId childId = m_categoriesCtrl->GetFirstChild(rootId, cookie);

    if (childId.IsOk())
        m_categoriesCtrl->EnsureVisible(childId);

    while (childId.IsOk())
    {
        m_categoriesCtrl->Expand(childId);
        childId = m_categoriesCtrl->GetNextChild(rootId, cookie);
    }
}

/// Save options if necessary
void wxMultiHelpPanel::SaveOptions()
{
    if (m_searchResults.GetManager() && GetOptionsChanged())
    {
        m_searchResults.GetManager()->SaveOptions();
        SetOptionsChanged(false);
    }
}

/// Load options
void wxMultiHelpPanel::LoadOptions()
{
    if (m_searchResults.GetManager())
        m_searchResults.GetManager()->LoadOptions();
}

wxMultiHelpManager* wxMultiHelpPanel::GetSearchManager() const
{
    return m_searchResults.GetManager();
}

// Transfer data
bool wxMultiHelpPanel::TransferDataToWindow()
{
    FillCategories();

    if (GetSearchManager())
        m_matchCaseCtrl->SetValue(0 != (GetSearchManager()->GetSearchFlags() & wxMULTIHELP_SEARCH_MATCH_CASE));

    return wxPanel::TransferDataToWindow();
}

// The current item
wxMultiHelpSearchItem* wxMultiHelpPanel::GetCurrentItem() const
{
    int sel = m_resultsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && sel < m_searchResults.GetCount())
    {
        wxMultiHelpSearchItem* item = m_searchResults.GetSearchItem((size_t) sel);
        return item;
    }
    else
        return NULL;
}

/*
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_MULTIHELPPANEL_SEARCH
 */

void wxMultiHelpPanel::OnMultihelppanelSearchEnter( wxCommandEvent& WXUNUSED(event) )
{
    DoSearch();
}

void wxMultiHelpPanel::OnCategoryToggled(wxCheckTreeEvent& event)
{
    SetOptionsChanged(true);

    wxCheckTreeItemData* data = event.GetData();
    if (data)
    {
        if (m_categoriesCtrl->GetRootItem() == m_categoriesCtrl->GetItemParent(event.GetTreeItemId()))
        {
            // Is category, not subcategory
            wxString category = data->GetUntranslatedLabel();
            GetSearchManager()->ActivateCategory(category, event.IsChecked());

            // (de)activate children

            wxTreeItemIdValue cookie;
            wxTreeItemId child = m_categoriesCtrl->GetFirstChild(event.GetTreeItemId(), cookie);
            while (child.IsOk())
            {
                wxCheckTreeItemData* childData = m_categoriesCtrl->GetData(child);
                wxString subcategory = childData->GetUntranslatedLabel();

                if (childData->GetChecked() != event.IsChecked())
                {
                    m_categoriesCtrl->CheckItem(child, event.IsChecked());
                    GetSearchManager()->ActivateSubcategory(category, subcategory, event.IsChecked());
                }

                child = m_categoriesCtrl->GetNextChild(event.GetTreeItemId(), cookie);
            }
        }
        else
        {
            // Is subcategory
            // Is category, not subcategory
            wxTreeItemId parentId = m_categoriesCtrl->GetItemParent(event.GetTreeItemId());
            wxCheckTreeItemData* categoryData = m_categoriesCtrl->GetData(parentId);

            wxString subcategory = data->GetUntranslatedLabel();
            wxString category = categoryData->GetUntranslatedLabel();
            GetSearchManager()->ActivateSubcategory(category, subcategory, event.IsChecked());

            // (de)activate parent

            if (event.IsChecked() && !categoryData->GetChecked())
            {
                m_categoriesCtrl->CheckItem(parentId, true);
                GetSearchManager()->ActivateCategory(category, true);
            }
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIHELPPANEL_DO_SEARCH
 */

void wxMultiHelpPanel::OnMultihelppanelDoSearchClick( wxCommandEvent& WXUNUSED(event) )
{
    DoSearch();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIHELPPANEL_OPTIONS
 */

void wxMultiHelpPanel::OnMultihelppanelOptionsClick( wxCommandEvent& WXUNUSED(event) )
{
    ShowOptions(!m_optionsShown);
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_MULTIHELPPANEL_MATCH_CASE
 */

void wxMultiHelpPanel::OnMultihelppanelMatchCaseClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_matchCaseCtrl->GetValue())
    {
        GetSearchManager()->SetSearchFlags(GetSearchManager()->GetSearchFlags() | wxMULTIHELP_SEARCH_MATCH_CASE);
    }
    else
    {
        GetSearchManager()->SetSearchFlags(GetSearchManager()->GetSearchFlags() & ~wxMULTIHELP_SEARCH_MATCH_CASE);
    }
}

#if wxMULTIHELP_USE_INFO_PANE

/*!
 * wxMultiHelpInfoPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMultiHelpInfoPanel, wxPanel )


/*!
 * wxMultiHelpInfoPanel event table definition
 */

BEGIN_EVENT_TABLE( wxMultiHelpInfoPanel, wxPanel )

END_EVENT_TABLE()


/*!
 * wxMultiHelpInfoPanel constructors
 */

wxMultiHelpInfoPanel::wxMultiHelpInfoPanel()
{
    Init();
}

wxMultiHelpInfoPanel::wxMultiHelpInfoPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

bool wxMultiHelpInfoPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}

wxMultiHelpInfoPanel::~wxMultiHelpInfoPanel()
{
}

void wxMultiHelpInfoPanel::Init()
{
    m_htmlWindow = NULL;
}

void wxMultiHelpInfoPanel::CreateControls()
{    
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 1, wxGROW, 5);

    m_htmlWindow = new wxMultiHelpHtmlWindow( this, wxID_ANY, wxDefaultPosition, wxSize(200, 30), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL|UIUtilities::GetControlBorderStyle() );
    itemBoxSizer4->Add(m_htmlWindow, 1, wxGROW, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer6, 0, wxALIGN_TOP, 5);
}

/*!
 * Should we show tooltips?
 */

bool wxMultiHelpInfoPanel::ShowToolTips()
{
    return true;
}
#endif
