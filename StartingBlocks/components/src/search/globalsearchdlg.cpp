/////////////////////////////////////////////////////////////////////////////
// Name:        globalsearchdlg.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     02/08/2007 11:23:55
// RCS-ID:
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if wxUSE_UXTHEME && defined(__WXMSW__)
#include "wx/msw/uxtheme.h"
#endif

#include "uiutils/checktreectrl.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"
#include "search/globalsearchdlg.h"
#include "wx/arrimpl.cpp"

// Default icon
//#include "search/bitmaps/notebook16x16.xpm"

////@begin XPM images
////@end XPM images

// Find the selection
static long wxListCtrlGetSelection(wxListCtrl& listCtrl)
{
    long n = listCtrl.GetItemCount();
    long i;
    for (i = 0; i < n; i++)
    {
        if (listCtrl.GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)
        {
            return i;
        }
    }
    return -1;
}

// Select the given item
static void wxListCtrlSelectItem(wxListCtrl& listCtrl, long sel, bool deselectOthers)
{
    long n = listCtrl.GetItemCount();
    long i;
    if (deselectOthers)
    {
        for (i = 0; i < n; i++)
        {
            if (listCtrl.GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)
            {
                listCtrl.SetItemState(i, 0, wxLIST_STATE_SELECTED);
            }
        }
    }
    listCtrl.SetItemState(sel, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
}

/// Get an appropriate control border style
static wxBorder wxGetControlBorderStyle()
{
#if wxCHECK_VERSION(2,9,0)
    return wxBORDER_THEME;
#else
#ifdef __WXMSW__
    return wxBORDER_SUNKEN;
#if wxUSE_UXTHEME
    if (wxUxThemeEngine::GetIfActive())
        return wxBORDER_THEME;
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
#endif
}

/*!
 * wxGlobalSearchDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxGlobalSearchDialog, wxDialog )

/*!
 * wxGlobalSearchDialog event table definition
 */

BEGIN_EVENT_TABLE( wxGlobalSearchDialog, wxDialog )
    EVT_MENU_RANGE(wxID_SEARCH_TAG_FIRST, wxID_SEARCH_TAG_LAST, wxGlobalSearchDialog::OnTagMenuCommand)
    EVT_MENU(wxID_SEARCH_TAG_CLEAR, wxGlobalSearchDialog::OnTagClear)
    EVT_MENU(wxID_SEARCH_TAG_ALL_TAGS, wxGlobalSearchDialog::OnTagMatchAllTags)

////@begin wxGlobalSearchDialog event table entries
    EVT_CLOSE( wxGlobalSearchDialog::OnCloseWindow )
    EVT_LIST_ITEM_ACTIVATED( ID_GLOBALSEARCHDIALOG_RESULTS, wxGlobalSearchDialog::OnGlobalsearchdialogResultsItemActivated )
    EVT_LIST_COL_CLICK( ID_GLOBALSEARCHDIALOG_RESULTS, wxGlobalSearchDialog::OnGlobalsearchdialogResultsColLeftClick )
    EVT_CHECKBOX( ID_GLOBALSEARCHDIALOG_MATCH_CASE, wxGlobalSearchDialog::OnGlobalsearchdialogMatchCaseClick )
    EVT_CHECKBOX( ID_GLOBALSEARCHDIALOG_MATCH_WHOLE_WORD, wxGlobalSearchDialog::OnGlobalsearchdialogMatchWholeWordClick )
    EVT_TEXT_ENTER( ID_GLOBALSEARCHDIALOG_SEARCH_TEXT, wxGlobalSearchDialog::OnGlobalsearchdialogSearchTextEnter )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_SEARCH, wxGlobalSearchDialog::OnGlobalsearchdialogSearchClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_SEARCH, wxGlobalSearchDialog::OnGlobalsearchdialogSearchUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_TAGS_BUTTON, wxGlobalSearchDialog::OnGlobalsearchdialogTagsButtonClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_TAGS_BUTTON, wxGlobalSearchDialog::OnGlobalsearchdialogTagsButtonUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_FIRST, wxGlobalSearchDialog::OnGlobalsearchdialogFirstClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_FIRST, wxGlobalSearchDialog::OnGlobalsearchdialogFirstUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_PREVIOUS, wxGlobalSearchDialog::OnGlobalsearchdialogPreviousClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_PREVIOUS, wxGlobalSearchDialog::OnGlobalsearchdialogPreviousUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_NEXT, wxGlobalSearchDialog::OnGlobalsearchdialogNextClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_NEXT, wxGlobalSearchDialog::OnGlobalsearchdialogNextUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_LAST, wxGlobalSearchDialog::OnGlobalsearchdialogLastClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_LAST, wxGlobalSearchDialog::OnGlobalsearchdialogLastUpdate )
    EVT_BUTTON( ID_GLOBALSEARCHDIALOG_GO, wxGlobalSearchDialog::OnGlobalsearchdialogGoClick )
    EVT_UPDATE_UI( ID_GLOBALSEARCHDIALOG_GO, wxGlobalSearchDialog::OnGlobalsearchdialogGoUpdate )
#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_CANCEL, wxGlobalSearchDialog::OnCancelClick )
#endif

#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_HELP, wxGlobalSearchDialog::OnHelp )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_HELP, wxGlobalSearchDialog::OnHelp )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_CANCEL, wxGlobalSearchDialog::OnCancelClick )
#endif

////@end wxGlobalSearchDialog event table entries

    EVT_CHECKTREECTRL_TOGGLED(ID_GLOBALSEARCHDIALOG_SEARCH_IN, wxGlobalSearchDialog::OnCategoryToggled)

END_EVENT_TABLE()


/*!
 * wxGlobalSearchDialog constructors
 */

wxGlobalSearchDialog::wxGlobalSearchDialog() /* : m_imageList(16, 16), m_imageListMapping(wxKEY_STRING) */
{
    Init();
}

wxGlobalSearchDialog::wxGlobalSearchDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
    /* : m_imageList(16, 16), m_imageListMapping(wxKEY_STRING) */
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wcSearchDialog creator
 */

bool wxGlobalSearchDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxGlobalSearchDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxGlobalSearchDialog creation

    m_lastRect = GetRect();

    return true;
}


/*!
 * wxGlobalSearchDialog destructor
 */

wxGlobalSearchDialog::~wxGlobalSearchDialog()
{
////@begin wxGlobalSearchDialog destruction
////@end wxGlobalSearchDialog destruction

    delete m_searchManager;
}


/*!
 * Member initialisation
 */

void wxGlobalSearchDialog::Init()
{
////@begin wxGlobalSearchDialog member initialisation
    m_bMatchCase = false;
    m_bMatchWholeWord = false;
    m_resultsReportStaticCtrl = NULL;
    m_searchResultsCtrl = NULL;
    m_searchInCtrl = NULL;
    m_matchCaseCtrl = NULL;
    m_matchWholeWordCtrl = NULL;
    m_buttonSizer = NULL;
    m_searchTextCtrl = NULL;
    m_tagsTextCtrl = NULL;
    m_searchButton = NULL;
    m_tagButton = NULL;
////@end wxGlobalSearchDialog member initialisation

    m_searchManager = NULL;
    m_bMatchAllTags = false;
    m_sortColumn = 0;
    m_optionsChanged = false;
}

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetIcon(wxSize(16,16), this)

/*!
 * Control creation for wcSearchDialog
 */

void wxGlobalSearchDialog::CreateControls()
{
    // Create search manager if necessary
    (void) GetSearchManager();

    UIUtilities::SetStandardWindowVariant(this);

////@begin wxGlobalSearchDialog content construction
    wxGlobalSearchDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Results:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer6->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_resultsReportStaticCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(m_resultsReportStaticCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_searchResultsCtrl = new wxListCtrl( itemDialog1, ID_GLOBALSEARCHDIALOG_RESULTS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, 135)), wxLC_REPORT|wxGetControlBorderStyle() );
    m_searchResultsCtrl->SetHelpText(_("Search results."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_searchResultsCtrl->SetToolTip(_("Search results."));
    itemBoxSizer5->Add(m_searchResultsCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer11, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("Search &in:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_searchInCtrl = new wxCheckTreeCtrl( itemDialog1, ID_GLOBALSEARCHDIALOG_SEARCH_IN, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 92)), wxTR_HIDE_ROOT|wxTR_SINGLE );
    m_searchInCtrl->SetHelpText(_("Check the areas to search."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_searchInCtrl->SetToolTip(_("Check the areas to search."));
    itemBoxSizer11->Add(m_searchInCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer11->Add(itemBoxSizer14, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchCaseCtrl = new wxCheckBox( itemDialog1, ID_GLOBALSEARCHDIALOG_MATCH_CASE, _("&Match case"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchCaseCtrl->SetValue(false);
    m_matchCaseCtrl->SetHelpText(_("Check to match case."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_matchCaseCtrl->SetToolTip(_("Check to match case."));
    itemBoxSizer14->Add(m_matchCaseCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_matchWholeWordCtrl = new wxCheckBox( itemDialog1, ID_GLOBALSEARCHDIALOG_MATCH_WHOLE_WORD, _("Match &whole word"), wxDefaultPosition, wxDefaultSize, 0 );
    m_matchWholeWordCtrl->SetValue(false);
    m_matchWholeWordCtrl->SetHelpText(_("Check to match whole words."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_matchWholeWordCtrl->SetToolTip(_("Check to match whole words."));
    itemBoxSizer14->Add(m_matchWholeWordCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_buttonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_searchTextCtrl = new wxSearchCtrl( itemDialog1, ID_GLOBALSEARCHDIALOG_SEARCH_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(100, -1)), wxTE_PROCESS_ENTER );
    m_searchTextCtrl->SetHelpText(_("The search text."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_searchTextCtrl->SetToolTip(_("The search text."));
    m_buttonSizer->Add(m_searchTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tagsTextCtrl = new wxTextCtrl( itemDialog1, ID_GLOBALSEARCHDIALOG_TAGS_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(33, -1)), 0 );
    m_tagsTextCtrl->SetHelpText(_("The tags to search for."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_tagsTextCtrl->SetToolTip(_("The tags to search for."));
    m_buttonSizer->Add(m_tagsTextCtrl, 1, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_searchButton = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_SEARCH, _("&Search"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_searchButton->SetHelpText(_("Click to search."));
    if (wxGlobalSearchDialog::ShowToolTips())
        m_searchButton->SetToolTip(_("Click to search."));
    m_buttonSizer->Add(m_searchButton, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tagButton = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_TAGS_BUTTON, _("T&ags"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_buttonSizer->Add(m_tagButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton22 = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_FIRST, _("|<"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton22->SetHelpText(_("Go to the first match."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Go to the first match."));
    m_buttonSizer->Add(itemButton22, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton23 = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_PREVIOUS, _("<<"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton23->SetHelpText(_("Go to the previous match."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Go to the previous match."));
    m_buttonSizer->Add(itemButton23, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton24 = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_NEXT, _(">>"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton24->SetHelpText(_("Go to the next match."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton24->SetToolTip(_("Go to the next match."));
    m_buttonSizer->Add(itemButton24, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton25 = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_LAST, _(">|"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton25->SetHelpText(_("Go to the last match."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Go to the last match."));
    m_buttonSizer->Add(itemButton25, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton26 = new wxButton( itemDialog1, ID_GLOBALSEARCHDIALOG_GO, _("&Go"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton26->SetHelpText(_("Show the selected match."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Show the selected match."));
    m_buttonSizer->Add(itemButton26, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine27 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine27, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(itemBoxSizer28, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__WXMSW__) || defined(__WXGTK__)
    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer28->Add(itemBoxSizer29, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer29->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Click to close this dialog."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton31->SetToolTip(_("Click to close this dialog."));
    itemBoxSizer29->Add(itemButton31, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Click for more help."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Click for more help."));
    itemBoxSizer29->Add(itemButton32, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

#if defined(__WXMAC__)
    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer28->Add(itemBoxSizer33, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton34 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Click for more help."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton34->SetToolTip(_("Click for more help."));
    itemBoxSizer33->Add(itemButton34, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer33->Add(wxDLG_UNIT(itemDialog1, wxSize(0, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton36 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton36->SetHelpText(_("Click to close this dialog."));
    if (wxGlobalSearchDialog::ShowToolTips())
        itemButton36->SetToolTip(_("Click to close this dialog."));
    itemBoxSizer33->Add(itemButton36, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    // Set validators
    m_matchCaseCtrl->SetValidator( wxGenericValidator(& m_bMatchCase) );
    m_matchWholeWordCtrl->SetValidator( wxGenericValidator(& m_bMatchWholeWord) );
////@end wxGlobalSearchDialog content construction

    //if (1) // wxGetDisplaySize().y <= 600)
    //    m_searchResultsCtrl->SetMinSize(wxSize(250, 250));

    // Create an image list of the appropriate size
    m_namedImageList.CreateImageList(GetImageListSize());

#if 1
    AddIcon(wxT("notebook"), ART_BITMAP(wxART_NORMAL_FILE));
#else
    AddIcon(wxT("notebook"), wxIcon(notebook16x16_xpm));
#endif

    m_searchResultsCtrl->SetImageList(m_namedImageList.GetImageList(), wxIMAGE_LIST_SMALL);

    // Ensure the first item at the current resolution is always available, since
    // we have only added the XPM above in 16x16 resolution.
    //m_namedImageList.FindIconIndex(wxT("notebook"));

    m_searchResultsCtrl->InsertColumn(0, _("Result"), wxLIST_FORMAT_RIGHT, HiDPI::Scale(60, m_searchResultsCtrl)); /* the sequential order */
    m_searchResultsCtrl->InsertColumn(1, _("Context"), wxLIST_FORMAT_LEFT, HiDPI::Scale(250, m_searchResultsCtrl)); /* e.g. the text at the relevant point */
    m_searchResultsCtrl->InsertColumn(2, _("Category"), wxLIST_FORMAT_LEFT, HiDPI::Scale(100, m_searchResultsCtrl)); /* e.g. Characters */
    m_searchResultsCtrl->InsertColumn(3, _("Subcategory"), wxLIST_FORMAT_LEFT, HiDPI::Scale(100, m_searchResultsCtrl)); /* e.g. Name */
//    m_searchResultsCtrl->InsertColumn(4, _("Created"), wxLIST_FORMAT_LEFT, HiDPI::Scale(80, m_searchResultsCtrl)); /* creation date, if any */

    FillCategories();

    if (!m_searchTerm.IsEmpty())
        m_searchTextCtrl->SetValue(m_searchTerm);

    m_buttonSizer->Show(m_tagsTextCtrl, false);
    if (!GetSearchManager()->SupportsTags())
    {
        m_buttonSizer->Show(m_tagButton, false);
    }
}

// Use DPI-appropriate size
wxSize wxGlobalSearchDialog::GetImageListSize() const
{
    return HiDPI::FindNearestStandardSize(HiDPI::Scale(wxSize(16,16), this));
}

void wxGlobalSearchDialog::SetSearchTerm(const wxString& term)
{
    m_searchTerm = term;
    if (m_searchTextCtrl)
        m_searchTextCtrl->SetValue(m_searchTerm);
}

// Set/get the tags specified
wxArrayString wxGlobalSearchDialog::GetTags() const
{
    return DataUtilities::StringToArray(m_tagsTextCtrl->GetValue(), wxT(","));
}

void wxGlobalSearchDialog::SetTags(const wxArrayString& tags)
{
    m_tagsTextCtrl->SetValue(DataUtilities::ArrayToString(tags, wxT(",")));
}

/// Fills in the categories tree
void wxGlobalSearchDialog::FillCategories()
{
    if (!GetSearchManager())
        return;

    // Need to initialize handlers before calling members that might rely on the dialog, for example
    size_t i;
    for (i = 0; i < GetSearchManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchManager()->GetSearchHandler(i);
        handler->SetDialog(this);
    }

    SaveOptions();

    // Now reset the internal structures in case things changed (subcategories can come and go)
    for (i = 0; i < GetSearchManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchManager()->GetSearchHandler(i);
        handler->Initialize(); /* set up structures */
    }

    LoadOptions();

    m_searchInCtrl->DeleteAllItems();

    wxTreeItemId rootId = m_searchInCtrl->AddRoot(_("Categories"));

    for (i = 0; i < GetSearchManager()->GetSearchHandlers().GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchManager()->GetSearchHandler(i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString categoryName = categories[j];

            wxTreeItemId id = m_searchInCtrl->AddCheckedItem(rootId, wxGetTranslation(categoryName), categoryName,
                handler->GetCategoryActive(categoryName));

            wxArrayString subcategories;
            handler->EnumerateSubcategories(categoryName, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategoryName = subcategories[k];

                m_searchInCtrl->AddCheckedItem(id, wxGetTranslation(subcategoryName), subcategoryName, handler->GetSubcategoryActive(categoryName, subcategoryName));
            }

            if (subcategories.GetCount() > 0)
                m_searchInCtrl->Expand(id);
        }
    }

    wxTreeItemIdValue cookie;
    wxTreeItemId childId = m_searchInCtrl->GetFirstChild(rootId, cookie);
    while (childId.IsOk())
    {
        m_searchInCtrl->Expand(childId);
        childId = m_searchInCtrl->GetNextChild(rootId, cookie);
    }
}

/// Fills the data items
void wxGlobalSearchDialog::FillData()
{
    m_searchResultsCtrl->DeleteAllItems();

    size_t i;
    for (i = 0; i < (size_t) GetSearchManager()->GetSearchItemCount(); i++)
    {
        wxGlobalSearchItem* item = GetSearchManager()->GetSearchItem(i);

        int imageIndex = 0;

        wxGlobalSearchHandler* handler = GetSearchManager()->FindSearchHandlerForCategory(item->GetCategory());
        if (handler)
        {
            if (handler->HasSubcategoryIcon(item->GetCategory(), item->GetSubcategory()))
            {
                int idx = FindIconIndex(item->GetCategory() + wxT("/") + item->GetSubcategory());
                if (idx > 0)
                {
                    imageIndex = idx;
                }
                else
                {
                    imageIndex = AddIcon(item->GetCategory() + wxT("/") + item->GetSubcategory(), handler->GetSubcategoryIconForSize(item->GetCategory(), item->GetSubcategory(), GetImageListSize()));
                }
            }
            else if (handler->HasCategoryIcon(item->GetCategory()))
            {
                int idx = FindIconIndex(item->GetCategory());
                if (idx > 0)
                {
                    imageIndex = idx;
                }
                else
                {
                    imageIndex = AddIcon(item->GetCategory(), handler->GetCategoryIconForSize(item->GetCategory(), GetImageListSize()));
                }
            }
        }

        wxString ordering;
        ordering << item->GetOrdering();

        wxListItem info;
        info.m_text = ordering;
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE | wxLIST_MASK_DATA;
        info.m_itemId = i;
        info.m_image = imageIndex;
        info.m_data = (long) item;

        /* long item = */ m_searchResultsCtrl->InsertItem(info);

        m_searchResultsCtrl->SetItem(i, 1, item->GetSummary());
        m_searchResultsCtrl->SetItem(i, 2, item->GetCategory());
        m_searchResultsCtrl->SetItem(i, 3, item->GetSubcategory());
#if 0
        if (item->GetCreationDate().IsValid())
            m_searchResultsCtrl->SetItem(i, 4, item->GetCreationDate().Format());
#endif

        item->SetDisplayIndex(i);
    }
}

/// Save options if necessary
void wxGlobalSearchDialog::SaveOptions()
{
    if (GetSearchManager() && GetOptionsChanged())
    {
        GetSearchManager()->SaveOptions();
        SetOptionsChanged(false);
    }
}

/// Load options
void wxGlobalSearchDialog::LoadOptions()
{
    if (GetSearchManager())
        GetSearchManager()->LoadOptions();
}


/// Set the focus to the search box
void wxGlobalSearchDialog::SetFocusToSearchBox()
{
    m_searchTextCtrl->SetFocus();
    m_searchTextCtrl->SelectAll();
}

/// Resets the display index after sorting
void wxGlobalSearchDialog::ResetDisplayIndices()
{
    int i;
    for (i = 0; i < m_searchResultsCtrl->GetItemCount(); i++)
    {
        wxGlobalSearchItem* item = (wxGlobalSearchItem*) m_searchResultsCtrl->GetItemData(i);
        item->SetDisplayIndex(i);
    }
}

// Sort function
#ifndef CALLBACK
#define CALLBACK
#endif

int CALLBACK wxGlobalSearchSortFunc(long data1, long data2, long data)
{
    wxGlobalSearchItem* searchData1 = (wxGlobalSearchItem*) data1;
    wxGlobalSearchItem* searchData2 = (wxGlobalSearchItem*) data2;

    if (searchData1 && searchData1)
    {
        wxString string1, string2;
        wxString* s1 = NULL;
        wxString* s2 = NULL;
        if (data == 0)
        {
            int result = 0;
            if (searchData1->GetOrdering() > searchData2->GetOrdering())
                result = 1;
            else if (searchData1->GetOrdering() < searchData2->GetOrdering())
                result = -1;
            return result;
        }
        else if (data == 1)
        {
            s1 = & searchData1->m_summary;
            s2 = & searchData2->m_summary;
        }
        else if (data == 2)
        {
            s1 = & searchData1->m_category;
            s2 = & searchData2->m_category;
        }
        else if (data == 3)
        {
            s1 = & searchData1->m_subcategory;
            s2 = & searchData2->m_subcategory;
        }
        else if (data == 4)
        {
            if (searchData1->m_creationDate.IsValid() && searchData2->m_creationDate.IsValid())
            {
                string1 = searchData1->m_creationDate.Format();
                string2 = searchData2->m_creationDate.Format();

                s1 = & string1;
                s2 = & string2;
            }
        }

        if (s1 && s2)
        {
            return wxStricmp(*s1, *s2);
        }
    }
    return 0;
}

/*!
 * wxEVT_COMMAND_LIST_ITEM_ACTIVATED event handler for ID_GLOBALSEARCHDIALOG_RESULTS
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogResultsItemActivated( wxListEvent& WXUNUSED(event) )
{
    GoToSelection();
}


/*!
 * wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_GLOBALSEARCHDIALOG_RESULTS
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogResultsColLeftClick( wxListEvent& event )
{
    wxBusyCursor busy;

    m_sortColumn = event.m_col;

    m_searchResultsCtrl->SortItems((wxListCtrlCompare) wxGlobalSearchSortFunc, (long) m_sortColumn);
    ResetDisplayIndices();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxGlobalSearchDialog::OnHelp( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP in wcSearchDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP in wcSearchDialog.
}

/*!
 * Should we show tooltips?
 */

bool wxGlobalSearchDialog::ShowToolTips()
{
    return true;
}

// Allows creation of custom search manager, e.g. that returns specific tag manager
wxGlobalSearchManager* wxGlobalSearchDialog::CreateSearchManager() const
{
    return new wxGlobalSearchManager;
}

// Gets the search manager
wxGlobalSearchManager* wxGlobalSearchDialog::GetSearchManager()
{
    if (!m_searchManager)
        m_searchManager = CreateSearchManager();
    return m_searchManager;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxGlobalSearchDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxGlobalSearchDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxGlobalSearchDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxGlobalSearchDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxGlobalSearchDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxGlobalSearchDialog icon retrieval
}

/// Data transfer
bool wxGlobalSearchDialog::TransferDataToWindow()
{
    if (GetSearchManager())
    {
        m_bMatchCase = (GetSearchManager()->GetSearchFlags() & wxGLOBAL_SEARCH_MATCH_CASE) != 0;
        m_bMatchWholeWord = (GetSearchManager()->GetSearchFlags() & wxGLOBAL_SEARCH_MATCH_WORD) != 0;
        m_bMatchAllTags = (GetSearchManager()->GetSearchFlags() & wxGLOBAL_SEARCH_MATCH_ALL_TAGS) != 0;
    }

    wxDialog::TransferDataToWindow();

    return true;
}

bool wxGlobalSearchDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    if (GetSearchManager())
    {
        int flags = 0;
        if (m_bMatchCase)
            flags |= wxGLOBAL_SEARCH_MATCH_CASE;
        if (m_bMatchWholeWord)
            flags |= wxGLOBAL_SEARCH_MATCH_WORD;
        if (m_bMatchAllTags)
            flags |= wxGLOBAL_SEARCH_MATCH_ALL_TAGS;
        if (!m_tagsTextCtrl->GetValue().IsEmpty())
            flags |= wxGLOBAL_SEARCH_TAGS;

        GetSearchManager()->SetSearchFlags(flags);
    }

    return true;
}

/// Adds a handler
void wxGlobalSearchDialog::AddSearchHandler(wxGlobalSearchHandler* handler)
{
    GetSearchManager()->AddSearchHandler(handler);
}

/// Perform the search
bool wxGlobalSearchDialog::Search()
{
    wxYield();
    Update();

    wxBusyCursor busy;

    // Get the search flags
    TransferDataFromWindow();

    wxString matchString = m_searchTextCtrl->GetValue();
    wxArrayString tags = DataUtilities::StringToArray(m_tagsTextCtrl->GetValue(), wxT(","));

    if (GetSearchManager())
    {
        bool success = GetSearchManager()->Search(matchString, tags, GetSearchManager()->GetSearchFlags(), this);

        if (success)
        {
            // display the results
            FillData();

            m_searchResultsCtrl->SortItems((wxListCtrlCompare) wxGlobalSearchSortFunc, (long) m_sortColumn);

            ResetDisplayIndices();

            wxString msg;

            if (GetSearchManager()->GetSearchItemCount() == 0)
                msg = _("No results found.");
            else if (GetSearchManager()->GetSearchItemCount() == 1)
                msg = wxString::Format(_("1 result found."));
            else
                msg = wxString::Format(_("%d results found."), GetSearchManager()->GetSearchItemCount());

            m_resultsReportStaticCtrl->SetLabel(msg);

            Layout();
        }

        return success;
    }
    else
    {
        return false;
    }

}

/// Gets the selected search item
wxGlobalSearchItem* wxGlobalSearchDialog::GetSelectedItem() const
{
    int idx = wxListCtrlGetSelection(* m_searchResultsCtrl);

    if (idx != -1)
    {
        wxGlobalSearchItem* item = (wxGlobalSearchItem*) m_searchResultsCtrl->GetItemData(idx);
        return item;
    }

    return NULL;
}


/// Go to the selected item
bool wxGlobalSearchDialog::GoToSelection()
{
    wxGlobalSearchItem* item = GetSelectedItem();
    if (item && GetSearchManager())
    {
        return GetSearchManager()->GotoMatch(* item);
    }

    return false;
}

void wxGlobalSearchDialog::OnCategoryToggled(wxCheckTreeEvent& event)
{
    SetOptionsChanged(true);

    wxCheckTreeItemData* data = event.GetData();
    if (data)
    {
        if (m_searchInCtrl->GetRootItem() == m_searchInCtrl->GetItemParent(event.GetTreeItemId()))
        {
            // Is category, not subcategory
            wxString category = data->GetUntranslatedLabel();
            GetSearchManager()->ActivateCategory(category, event.IsChecked());

            // (de)activate children

            wxTreeItemIdValue cookie;
            wxTreeItemId child = m_searchInCtrl->GetFirstChild(event.GetTreeItemId(), cookie);
            while (child.IsOk())
            {
                wxCheckTreeItemData* childData = m_searchInCtrl->GetData(child);
                wxString subcategory = childData->GetUntranslatedLabel();

                if (childData->GetChecked() != event.IsChecked())
                {
                    m_searchInCtrl->CheckItem(child, event.IsChecked());
                    GetSearchManager()->ActivateSubcategory(category, subcategory, event.IsChecked());
                }

                child = m_searchInCtrl->GetNextChild(event.GetTreeItemId(), cookie);
            }
        }
        else
        {
            // Is subcategory
            // Is category, not subcategory
            wxTreeItemId parentId = m_searchInCtrl->GetItemParent(event.GetTreeItemId());
            wxCheckTreeItemData* categoryData = m_searchInCtrl->GetData(parentId);

            wxString subcategory = data->GetUntranslatedLabel();
            wxString category = categoryData->GetUntranslatedLabel();
            GetSearchManager()->ActivateSubcategory(category, subcategory, event.IsChecked());

            // (de)activate parent

            if (event.IsChecked() && !categoryData->GetChecked())
            {
                m_searchInCtrl->CheckItem(parentId, true);
                GetSearchManager()->ActivateCategory(category, true);
            }
        }
    }
}

/*!
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_GLOBALSEARCHDIALOG_SEARCH_TEXT
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogSearchTextEnter( wxCommandEvent& WXUNUSED(event) )
{
    Search();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_SEARCH
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogSearchClick( wxCommandEvent& WXUNUSED(event) )
{
    Search();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_FIRST
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogFirstClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_searchResultsCtrl->GetItemCount() > 0)
    {
        int idx = 0;
        wxListCtrlSelectItem(* m_searchResultsCtrl, idx, true);

        GoToSelection();
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_FIRST
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogFirstUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_searchResultsCtrl->GetItemCount() > 0 );
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_PREVIOUS
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogPreviousClick( wxCommandEvent& WXUNUSED(event) )
{
    int sel = wxListCtrlGetSelection(* m_searchResultsCtrl);

    if (sel > 0)
    {
        sel --;
        wxListCtrlSelectItem(* m_searchResultsCtrl, sel, true);

        GoToSelection();
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_PREVIOUS
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogPreviousUpdate( wxUpdateUIEvent& event )
{
    event.Enable(wxListCtrlGetSelection(* m_searchResultsCtrl) > 0);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_NEXT
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogNextClick( wxCommandEvent& WXUNUSED(event) )
{
    int sel = wxListCtrlGetSelection(* m_searchResultsCtrl);

    if (sel >= 0 && sel < (m_searchResultsCtrl->GetItemCount()-1) )
    {
        sel ++;
        wxListCtrlSelectItem(* m_searchResultsCtrl, sel, true);

        GoToSelection();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_NEXT
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogNextUpdate( wxUpdateUIEvent& event )
{
    int sel = wxListCtrlGetSelection(* m_searchResultsCtrl);
    event.Enable( sel >= 0 && sel < (m_searchResultsCtrl->GetItemCount()-1) );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_LAST
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogLastClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_searchResultsCtrl->GetItemCount() > 0)
    {
        int idx = m_searchResultsCtrl->GetItemCount() - 1;
        wxListCtrlSelectItem(* m_searchResultsCtrl, idx, true);

        GoToSelection();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_LAST
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogLastUpdate( wxUpdateUIEvent& event )
{
    event.Enable( m_searchResultsCtrl->GetItemCount() > 0 );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_GO
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogGoClick( wxCommandEvent& WXUNUSED(event) )
{
    GoToSelection();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_GO
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogGoUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedItem() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxGlobalSearchDialog::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    if (IsVisible())
        m_lastRect = GetRect();

    wxWindow::SetFocus();

    Show(false);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_SEARCH
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogSearchUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_searchTextCtrl->GetValue().IsEmpty());
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_GLOBALSEARCHDIALOG_MATCH_CASE
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogMatchCaseClick( wxCommandEvent& WXUNUSED(event) )
{
    SetOptionsChanged(true);
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_GLOBALSEARCHDIALOG_MATCH_WHOLE_WORD
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogMatchWholeWordClick( wxCommandEvent& WXUNUSED(event) )
{
    SetOptionsChanged(true);
}

/*!
 * wxEVT_CLOSE_WINDOW event handler for ID_GLOBALSEARCHDIALOG
 */

void wxGlobalSearchDialog::OnCloseWindow( wxCloseEvent& WXUNUSED(event) )
{
    if (IsVisible())
        m_lastRect = GetRect();

    Show(false);
}

int wxGlobalSearchDialog::AddIcon(const wxString& name, const wxIcon& icon)
{
   m_namedImageList.AddIcon(name, icon);
   return FindIconIndex(name);
}

// Finds the index in the image list, from the given icon name.
int wxGlobalSearchDialog::FindIconIndex(const wxString& name)
{
    return m_namedImageList.FindIconIndex(name);
}

/// Config object to be used for saving option state
wxConfigBase* wxGlobalSearchDialog::GetConfig()
{
    if (GetSearchManager())
        return GetSearchManager()->GetConfig();
    else
        return NULL;
}

void wxGlobalSearchDialog::SetConfig(wxConfigBase* config)
{
    if (GetSearchManager())
        GetSearchManager()->SetConfig(config);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_GLOBALSEARCHDIALOG_TAGS_BUTTON
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogTagsButtonClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetSearchManager()->GetTagManager())
    {
        GetSearchManager()->GetTagManager()->Sort();
        wxMenu* menu = new wxMenu;
        menu->Append(wxID_SEARCH_TAG_CLEAR, _("&Clear All Tags"));
        menu->AppendCheckItem(wxID_SEARCH_TAG_ALL_TAGS, _("&Require All Tags"));
        menu->Check(wxID_SEARCH_TAG_ALL_TAGS, m_bMatchAllTags);
        
        //menu->Append(pxID_TAG_EDIT, _("&Edit Tags"));
        if (GetSearchManager()->GetTagManager()->GetTagTypes().GetCount() > 0)
            menu->AppendSeparator();
        size_t i;
        for (i = 0; i < GetSearchManager()->GetTagManager()->GetTagTypes().GetCount(); i++)
        {
            wxString tag = GetSearchManager()->GetTagManager()->GetTagTypes()[i].GetName();
            menu->Append(wxID_SEARCH_TAG_FIRST + i, tag);
        }

        wxPoint pt = m_tagButton->GetPosition();
        pt.y += m_tagButton->GetSize().y + 2;

        PopupMenu(menu, pt);
        
        delete menu;
    }
}

void wxGlobalSearchDialog::OnTagMenuCommand(wxCommandEvent& event)
{
    if (!GetSearchManager()->GetTagManager())
        return;

    if (event.GetId() >= wxID_SEARCH_TAG_FIRST && event.GetId() <= wxID_SEARCH_TAG_LAST)
    {
        wxString tag = GetSearchManager()->GetTagManager()->GetTagTypes()[event.GetId() - wxID_SEARCH_TAG_FIRST].GetName();
        wxArrayString tags = DataUtilities::StringToArray(m_tagsTextCtrl->GetValue(), wxT(","));
        if (tags.Index(tag) == wxNOT_FOUND)
            tags.Add(tag);
        else
            tags.Remove(tag);
        m_tagsTextCtrl->SetValue(DataUtilities::ArrayToString(tags, wxT(",")));

        if (!m_tagsTextCtrl->IsShown() && tags.GetCount() > 0)
        {
            m_buttonSizer->Show(m_tagsTextCtrl, true);
            Layout();
        }
        else if (m_tagsTextCtrl->IsShown() && tags.GetCount() == 0)
        {
            m_buttonSizer->Show(m_tagsTextCtrl, false);
            Layout();
        }
    }
}

void wxGlobalSearchDialog::OnTagClear(wxCommandEvent& WXUNUSED(event))
{
    m_tagsTextCtrl->SetValue(wxEmptyString);
    m_buttonSizer->Show(m_tagsTextCtrl, false);
    Layout();
}

void wxGlobalSearchDialog::OnTagMatchAllTags(wxCommandEvent& WXUNUSED(event))
{
    m_bMatchAllTags = !m_bMatchAllTags;
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_GLOBALSEARCHDIALOG_TAGS_BUTTON
 */

void wxGlobalSearchDialog::OnGlobalsearchdialogTagsButtonUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetSearchManager()->GetTagManager() != NULL);
}

WX_DEFINE_OBJARRAY(wxGlobalSearchCategories);
WX_DEFINE_OBJARRAY(wxGlobalSearchItems);

/*!
 * wxGlobalSearchItem
 */

/// Initialise
void wxGlobalSearchItem::Init()
{
    m_clientData = NULL;
    m_displayIndex = -1;
    m_matchFlags = 0;
    m_ordering = 0;
}

/// Copy
void wxGlobalSearchItem::Copy(const wxGlobalSearchItem& item)
{
    m_id = item.m_id;
    m_ordering = item.m_ordering;
    m_matchFlags = item.m_matchFlags;
    m_displayIndex = item.m_displayIndex;
    m_summary = item.m_summary;
    m_searchText = item.m_searchText;
    m_category = item.m_category;
    m_subcategory = item.m_subcategory;
    m_creationDate = item.m_creationDate;
    m_clientData = item.m_clientData;

}

/// Equality
bool wxGlobalSearchItem::operator== (const wxGlobalSearchItem& item) const
{
    return (m_id == item.m_id && m_matchFlags == item.m_matchFlags && m_ordering == item.m_ordering && m_summary == item.m_summary && m_searchText == item.m_searchText && m_subcategory == item.m_subcategory &&
        m_clientData == item.m_clientData);
}

/*!
 * wxGlobalSearchCategory
 */

/// Initialise
void wxGlobalSearchCategory::Init()
{
    m_active = true;
}

/// Copy
void wxGlobalSearchCategory::Copy(const wxGlobalSearchCategory& category)
{
    ClearSubcategories();

    m_active = category.m_active;
    m_name = category.m_name;
    m_subcategories = category.m_subcategories;
    m_subcategoriesActive = category.m_subcategoriesActive;
}

static bool wxArrayIntEq(const wxArrayInt& arr1, const wxArrayInt& arr2)
{
    if (arr1.GetCount() != arr2.GetCount())
        return false;
    for (size_t i = 0; i < arr1.GetCount(); i++)
    {
        if (arr1[i] != arr2[i])
            return false;
    }
    return true;
}

/// Equality
bool wxGlobalSearchCategory::operator ==(const wxGlobalSearchCategory& category) const
{
    return (m_active == category.m_active && m_name == category.m_name && m_subcategories == category.m_subcategories && wxArrayIntEq(m_subcategoriesActive, category.m_subcategoriesActive));
}

bool wxGlobalSearchCategory::GetSubcategoryActive(const wxString& name) const
{
    int idx = FindSubcategory(name);
    if (idx != -1)
        return (m_subcategoriesActive[idx] != 0);
    else
        return false;
}

/// Add a subcategory
void wxGlobalSearchCategory::AddSubcategory(const wxString& name, bool active)
{
    m_subcategories.Add(name);
    m_subcategoriesActive.Add(active ? 1 : 0);
}

/// Remove a subcategory
void wxGlobalSearchCategory::RemoveSubcategory(const wxString& name)
{
    int idx = FindSubcategory(name);
    if (idx != -1)
    {
        m_subcategories.RemoveAt(idx);
        m_subcategoriesActive.RemoveAt(idx);
    }
}

/// Clear subcategories
void wxGlobalSearchCategory::ClearSubcategories()
{
    m_subcategories.Clear();
    m_subcategoriesActive.Clear();
}

/// Find the index for the given category name
int wxGlobalSearchCategory::FindSubcategory(const wxString& name) const
{
    int i;
    for (i = 0; i < (int) m_subcategories.GetCount(); i++)
    {
        if (m_subcategories[i] == name)
            return i;
    }
    return -1;
}

/*!
 * wxGlobalSearchHandler
 */

/// Initialise
void wxGlobalSearchHandler::Init()
{
    m_dialog = NULL;
}

/// Initialize the handler categories etc. according to the current data. This might be called
/// just before showing the dialog, for example, or if the application indicates that a refresh
/// is in order. By default, the categories/subcategories are filled by enumerating them.
void wxGlobalSearchHandler::Initialize()
{
    ClearCategories();

    wxArrayString categories;
    EnumerateCategories(categories);

    int i;
    for (i = 0; i < (int) categories.GetCount(); i++)
    {
        wxArrayString subcategories;
        EnumerateSubcategories(categories[i], subcategories);

        wxGlobalSearchCategory category(categories[i]);
        int j;
        for (j = 0; j < (int) subcategories.GetCount(); j++)
        {
            category.AddSubcategory(subcategories[j], true);
        }

        AddCategory(category);
    }
}

wxGlobalSearchCategory* wxGlobalSearchHandler::FindCategory(const wxString& categoryName) const
{
    int i;
    for (i = 0; i < (int) m_categories.GetCount(); i++)
    {
        if (m_categories[i].GetName() == categoryName)
            return & m_categories[i];
    }
    return NULL;
}

/// Activate/deactive the given category (e.g. Name in the Characters table).
bool wxGlobalSearchHandler::ActivateCategory(const wxString& categoryName, bool active)
{
    wxGlobalSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        category->SetActive(active);
        return true;
    }
    else
        return false;

}

/// Activate/deactive given subcategory (e.g. Name in the Characters table).
/// By default it'll change the m_subcategories array
bool wxGlobalSearchHandler::ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool active)
{
    wxGlobalSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        int idx = category->FindSubcategory(subcategoryName);
        if (idx != -1)
        {
            category->SetSubcategoryActive((size_t) idx, active);
            return true;
        }
    }
    return false;
}

/// Get the active status of the given category
bool wxGlobalSearchHandler::GetCategoryActive(const wxString& categoryName)
{
    wxGlobalSearchCategory* category = FindCategory(categoryName);
    if (category)
        return category->GetActive();
    else
        return false;
}

/// Get the active status of the given category + subcategory
bool wxGlobalSearchHandler::GetSubcategoryActive(const wxString& categoryName, const wxString& subcategoryName)
{
    wxGlobalSearchCategory* category = FindCategory(categoryName);
    if (category)
    {
        int idx = category->FindSubcategory(subcategoryName);
        if (idx != -1)
        {
            return category->GetSubcategoryActive((size_t) idx);
        }
    }
    return false;
}

// Tag-related helper - returns true if tagsToSearch contains some or all of matchTags, depending
// on the value of flags.
bool wxGlobalSearchHandler::MatchTags(const wxArrayString& matchTags, const wxArrayString& tagsToSearch, int flags)
{
    // If we don't need to search tags, return true so we continue searching this document.
    if ((flags & wxGLOBAL_SEARCH_TAGS) == 0)
        return true;

    int matched = 0;
    size_t i;
    for (i = 0; i < matchTags.GetCount(); i++)
    {
        if (tagsToSearch.Index(matchTags[i]) != wxNOT_FOUND)
            matched ++;
    }

    if (flags & wxGLOBAL_SEARCH_MATCH_ALL_TAGS)
        return matched == (int) matchTags.GetCount();
    else
        return matched > 0;
}

// Replacement functions for above, taking a size parameter.
// Get a subcategory icon
wxIcon wxGlobalSearchHandler::GetSubcategoryIconForSize(const wxString& category, const wxString& subcategory, const wxSize& sz)
{
    return GetSubcategoryIcon(category, subcategory);
}

// Get a category icon
wxIcon wxGlobalSearchHandler::GetCategoryIconForSize(const wxString& category, const wxSize& sz)
{
    return GetCategoryIcon(category);
}

/*!
 * wxGlobalSearchManager
 */

void wxGlobalSearchManager::Init()
{
    m_searchFlags = 0;
    m_config = NULL;
    m_optionsPath = wxT("GlobalSearchOptions");
    m_enableTagSearching = false;
}

/// Find search handler
wxGlobalSearchHandler* wxGlobalSearchManager::FindSearchHandler(const wxString& name)
{
    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchHandler(i);
        if (handler->GetName() == name)
            return handler;
    }

    return NULL;
}

/// Find search handler that handles the given category
wxGlobalSearchHandler* wxGlobalSearchManager::FindSearchHandlerForCategory(const wxString& categoryName)
{
    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchHandler(i);
        if (handler->Handles(categoryName))
            return handler;
    }

    return NULL;
}


/// Clear search handlers
void wxGlobalSearchManager::ClearSearchHandlers()
{
    m_searchHandlers.DeleteContents(true);
    m_searchHandlers.Clear();
    m_searchHandlers.DeleteContents(false);
}

/// Activate/deactivate the given category.
bool wxGlobalSearchManager::ActivateCategory(const wxString& categoryName, bool activate)
{
    wxGlobalSearchHandler* handler = FindSearchHandlerForCategory(categoryName);
    if (handler)
    {
        handler->ActivateCategory(categoryName, activate);
        return true;
    }
    else
        return false;
}

/// Activate/deactivate the given subcategory.
bool wxGlobalSearchManager::ActivateSubcategory(const wxString& categoryName, const wxString& subcategoryName, bool activate)
{
    wxGlobalSearchHandler* handler = FindSearchHandlerForCategory(categoryName);
    if (handler)
    {
        handler->ActivateSubcategory(categoryName, subcategoryName, activate);
        return true;
    }
    else
        return false;
}

/// Find search item by id
wxGlobalSearchItem* wxGlobalSearchManager::FindSearchItem(const wxString& id)
{
    int i;
    for (i = 0; i < (int) m_searchItems.GetCount(); i++)
    {
        wxGlobalSearchItem* item = GetSearchItem(i);
        if (item->GetId() == id)
            return item;
    }

    return NULL;
}

/// Clear search items
void wxGlobalSearchManager::ClearSearchItems()
{
    m_searchItems.DeleteContents(true);
    m_searchItems.Clear();
    m_searchItems.DeleteContents(false);
}

/// Do search
/// TODO: a way of updating the dialog so the user knows something's happening.
/// Maybe send an event to the dialog.
bool wxGlobalSearchManager::Search(const wxString& matchString, const wxArrayString& tags, int flags, wxGlobalSearchDialog* dialog)
{
    ClearSearchItems();

    int count = 1;

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchHandler(i);
        handler->SetDialog(dialog);

        wxGlobalSearchItem* item = handler->CreateSearchItem();
        item->SetSearchText(matchString);
        item->SetMatchFlags(flags);

        if (handler->StartSearch())
        {
            while (handler->GetNextMatch(matchString, tags, flags, *item))
            {
                item->SetOrdering(count);

                // TODO: send event to the dialog here
                AddSearchItem(item->Clone());

                count ++;
            }
        }

        delete item;
    }

    return true;
}

/// Go to item
bool wxGlobalSearchManager::GotoMatch(const wxGlobalSearchItem& item)
{
    wxGlobalSearchHandler* handler = FindSearchHandlerForCategory(item.GetCategory());
    if (handler)
        return handler->GotoMatch(item);
    else
        return false;
}

/// Save/load search options
bool wxGlobalSearchManager::LoadOptions()
{
    if (!m_config)
        return false;

    m_config->SetPath(m_optionsPath);

    m_searchFlags = 0;

    bool wholeWord = false;
    bool matchCase = false;

    m_config->Read(wxT("MatchWholeWord"), & wholeWord);
    m_config->Read(wxT("MatchCase"), & matchCase);

    if (wholeWord)
        m_searchFlags |= wxGLOBAL_SEARCH_MATCH_WORD;

    if (matchCase)
        m_searchFlags |= wxGLOBAL_SEARCH_MATCH_CASE;

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchHandler(i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString category = categories[j];

            bool categoryActive = true;
            if (m_config->Read(category, & categoryActive))
                handler->ActivateCategory(category, categoryActive);

            wxArrayString subcategories;
            handler->EnumerateSubcategories(category, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategory = subcategories[k];

                wxString combinedName = category + wxT("_") + subcategory;

                bool subcategoryActive = true;
                if (m_config->Read(combinedName, & subcategoryActive))
                    handler->ActivateSubcategory(category, subcategory, subcategoryActive);
            }
        }
    }

    m_config->SetPath(wxT(".."));

    return true;
}

bool wxGlobalSearchManager::SaveOptions()
{
    if (!m_config)
        return false;

    m_config->SetPath(m_optionsPath);

    bool wholeWord = (GetSearchFlags() & wxGLOBAL_SEARCH_MATCH_WORD) != 0;
    bool matchCase = (GetSearchFlags() & wxGLOBAL_SEARCH_MATCH_CASE) != 0;

    m_config->Write(wxT("MatchWholeWord"), (bool) wholeWord);
    m_config->Write(wxT("MatchCase"), (bool) matchCase);

    int i;
    for (i = 0; i < (int) m_searchHandlers.GetCount(); i++)
    {
        wxGlobalSearchHandler* handler = GetSearchHandler(i);

        wxArrayString categories;
        handler->EnumerateCategories(categories);

        size_t j;
        for (j = 0; j < categories.GetCount(); j++)
        {
            wxString category = categories[j];
            m_config->Write(category, handler->GetCategoryActive(category));

            wxArrayString subcategories;
            handler->EnumerateSubcategories(category, subcategories);

            size_t k;
            for (k = 0; k < subcategories.GetCount(); k++)
            {
                wxString subcategory = subcategories[k];

                wxString combinedName = category + wxT("_") + subcategory;

                m_config->Write(combinedName, handler->GetSubcategoryActive(category, subcategory));
            }
        }
    }

    m_config->SetPath(wxT(".."));

    return true;
}
