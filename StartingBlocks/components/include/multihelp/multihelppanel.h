/////////////////////////////////////////////////////////////////////////////
// Name:        multihelppanel.h
// Purpose:     The UI for the multi-source help system
// Author:      
// Modified by: 
// Created:     05/04/2013 11:58:58
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTIHELPPANEL_H_
#define _MULTIHELPPANEL_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/srchctrl.h"
#include "wx/htmllbox.h"
#include "wx/treectrl.h"
////@end includes

#include "wx/imaglist.h"

#include "multihelp/multihelp.h"
#include "uiutils/externalcontrollerbook.h"
#include "uiutils/htmlwindowenh.h"
#include "uiutils/htmllistboxex.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFixedSearchCtrl;
class wxMultiHelpSearchButton;
class wxMultiHelpListBox;
class wxExternalControllerBook;
class wxCheckTreeCtrl;
////@end forward declarations

class wxMultiHelpInfoPanel;
class wxCheckTreeEvent;

/*!
    @class wxMultiHelpListBox
 */

class wxMultiHelpListBox: public wxHtmlListBoxEx
{
    DECLARE_CLASS(wxMultiHelpListBox)
    DECLARE_EVENT_TABLE()

public:
    wxMultiHelpListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxMultiHelpListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    wxMultiHelpSearchResults* GetSearchResults() const { return m_searchResults; }
    void SetSearchResults(wxMultiHelpSearchResults* results) { m_searchResults = results; }

    /// Updates the list, for example if the results changed
    void UpdateResults();

protected:

    wxMultiHelpSearchResults*   m_searchResults;
};

/*!
    @class wxMultiHelpHtmlWindow
    Interprets special URLs. Actually we leave this to the panel,
    but we may wish to add special customisation here.
 */

class wxMultiHelpHtmlWindow: public wxEnhancedHtmlWindow
{
public:
    wxMultiHelpHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);
protected:
};

/*!
    @class wxMultiHelpSearchButton
    A button with no focus, to allow tab to land on the list immediately.
 */

class wxMultiHelpSearchButton: public wxButton
{
public:
    wxMultiHelpSearchButton(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition,
        const wxSize& sz = wxDefaultSize, long style = 0):
            wxButton(parent, id, label, pos, sz, style)
    { }

 	virtual bool AcceptsFocusFromKeyboard() const { return false; }
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_MULTIHELPPANEL 30000
#define ID_MULTIHELPPANEL_SEARCH 30004
#define ID_MULTIHELPPANEL_DO_SEARCH 30006
#define ID_MULTIHELPPANEL_OPTIONS 30007
#define ID_MULTIHELPPANEL_RESULTS 30001
#define ID_MULTIHELPPANEL_DESCRIPTION 30002
#define ID_MULTIHELPPANEL_CATEGORIES 30003
#define ID_MULTIHELPPANEL_MATCH_CASE 30005
#define SYMBOL_WXMULTIHELPPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WXMULTIHELPPANEL_TITLE wxEmptyString
#define SYMBOL_WXMULTIHELPPANEL_IDNAME ID_MULTIHELPPANEL
#define SYMBOL_WXMULTIHELPPANEL_SIZE wxSize(267, 185)
#define SYMBOL_WXMULTIHELPPANEL_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxMultiHelpPanel class declaration
 */

class wxMultiHelpPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxMultiHelpPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMultiHelpPanel();
    wxMultiHelpPanel( wxWindow* parent, wxWindowID id = SYMBOL_WXMULTIHELPPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXMULTIHELPPANEL_POSITION, const wxSize& size = SYMBOL_WXMULTIHELPPANEL_SIZE, long style = SYMBOL_WXMULTIHELPPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXMULTIHELPPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXMULTIHELPPANEL_POSITION, const wxSize& size = SYMBOL_WXMULTIHELPPANEL_SIZE, long style = SYMBOL_WXMULTIHELPPANEL_STYLE );

    /// Destructor
    ~wxMultiHelpPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Returns the list results
    wxMultiHelpSearchResults& GetSearchResults() { return m_searchResults; }
    const wxMultiHelpSearchResults& GetSearchResults() const { return m_searchResults; }
    
    /// Respond to result selection
    void OnSelectResult(wxCommandEvent& event);

    /// Show result
    void ShowResult(int n, bool selectItem = true);

#if wxMULTIHELP_USE_INFO_PANE
    /// Show info page
    void ShowInfo(const wxString& text);
    void ShowInfo();
#endif

    /// Do search
    virtual bool DoSearch();

    /// Set search field and do search 
    virtual bool Search(const wxString& searchText);

    /// Fills in the categories tree
    virtual void FillCategories();

    /// Save options if necessary
    virtual void SaveOptions();

    /// Load options
    virtual void LoadOptions();

    /// Respond to URL. If it returns false, try default behaviour.
    virtual bool OnExecuteURL(const wxString& WXUNUSED(url)) { return false; }

    /// Did we change an option?
    bool GetOptionsChanged() const { return m_optionsChanged; }
    void SetOptionsChanged(bool changed) { m_optionsChanged = true; }

    /// Adds an icon for the given category
    //int AddIcon(const wxString& name, const wxIcon& icon);

    /// Finds the index in the image list, from the given icon name.
    //int FindIconIndex(const wxString& name) const;

    /// Toggle category
    void OnCategoryToggled(wxCheckTreeEvent& event);

    /// Action to execute/edit/whatever... the item.
    void OnDoubleClickList(wxCommandEvent& event);

    /// Goes to the selected item's target (or edits value, or whatever)
    /// id is not currently used but might be an identifier used in a URL.
    void GotoMatch(const wxString& id = wxEmptyString);

    /// Clicks on HTML window
    void OnURLClick(wxHtmlLinkEvent& event);

    /// Get the search manager
    wxMultiHelpManager* GetSearchManager() const;

    /// Transfer data
    virtual bool TransferDataToWindow();

    /// The results control
    wxMultiHelpListBox* GetResultsListBox() const { return m_resultsCtrl; }

    /// The current item
    wxMultiHelpSearchItem* GetCurrentItem() const;

    /// Helper for child windows to get the help panel
    static wxMultiHelpPanel* GetMultiHelpPanel(const wxWindow* win);
    
    /// Show options
    void ShowOptions(bool show);
    bool GetOptionsShown() const { return m_optionsShown; }

////@begin wxMultiHelpPanel event handler declarations

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_MULTIHELPPANEL_SEARCH
    void OnMultihelppanelSearchEnter( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIHELPPANEL_DO_SEARCH
    void OnMultihelppanelDoSearchClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIHELPPANEL_OPTIONS
    void OnMultihelppanelOptionsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_MULTIHELPPANEL_MATCH_CASE
    void OnMultihelppanelMatchCaseClick( wxCommandEvent& event );

////@end wxMultiHelpPanel event handler declarations

////@begin wxMultiHelpPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxMultiHelpPanel member function declarations

    /// Should we show tooltips?
    virtual bool ShowToolTips();

////@begin wxMultiHelpPanel member variables
    wxBoxSizer* m_topSizer;
    wxStaticText* m_label;
    wxFixedSearchCtrl* m_searchCtrl;
    wxMultiHelpSearchButton* m_searchButton;
    wxMultiHelpSearchButton* m_optionsButton;
    wxMultiHelpListBox* m_resultsCtrl;
#if defined(MULTIHELP_USE_INFO_PANE)
    wxExternalControllerBook* m_descriptionCtrl;
#endif
    wxBoxSizer* m_optionsSizer;
    wxCheckTreeCtrl* m_categoriesCtrl;
    wxCheckBox* m_matchCaseCtrl;
////@end wxMultiHelpPanel member variables

    wxMultiHelpSearchResults    m_searchResults;
    bool                        m_ignoreUpdates;
    wxMultiHelpInfoPanel*       m_infoPanel;
    bool                        m_optionsChanged;
    bool                        m_optionsShown;
};

#if wxMULTIHELP_USE_INFO_PANE
/*
    @class wxMultiHelpInfoPanel
    The default page for the information area
 */

class wxMultiHelpInfoPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxMultiHelpInfoPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMultiHelpInfoPanel();
    wxMultiHelpInfoPanel( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL|wxNO_BORDER );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL|wxNO_BORDER );

    /// Destructor
    ~wxMultiHelpInfoPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Should we show tooltips?
    static bool ShowToolTips();

    wxMultiHelpHtmlWindow* m_htmlWindow;
};
#endif

#endif
    // _MULTIHELPPANEL_H_
