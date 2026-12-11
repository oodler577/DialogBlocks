/////////////////////////////////////////////////////////////////////////////
// Name:        richtextinspectorpalette.cpp
// Purpose:     A generic palette class for implementing HTML list-base
//              inspectors.
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-20
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "ctype.h"
#include "wx/arrimpl.cpp"
#include "wx/srchctrl.h"
#include "wx/richtext/richtextctrl.h"
#include "richtextutils/richtextinspectorpalette.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextcontainer.h"
#include "datautils/datautils.h"
#include "uiutils/fixedsearchctrl.h"
#include "uiutils/uiutils.h"
#include "uiutils/htmlwindowenh.h"
#include "uiutils/htmlchecklistbox.h"
#include "uiutils/externalcontrollerbook.h"

#include "core/wxcompat.h"

#include "richtextutils/bitmaps/smallarrowleft.xpm"
#include "richtextutils/bitmaps/smallarrowright.xpm"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

WX_DEFINE_OBJARRAY(wxRichTextInspectorPaletteItemArray)

void wxRichTextInspectorPaletteItem::Init()
{
    m_documentId = -1;
    m_objectIndex = 0;
    m_richTextRange = wxRichTextRange(-1, -1);
    m_footnoteRichTextRange = wxRichTextRange(-1, -1);
    m_order = 0;
    m_displayOptions = 0;
}

void wxRichTextInspectorPaletteItem::Copy(const wxRichTextInspectorPaletteItem& item)
{
    m_kind = item.m_kind;
    m_name = item.m_name;
    m_html = item.m_html;
    m_id = item.m_id;
    m_description = item.m_description;
    m_details = item.m_details;
    m_objectAddress = item.m_objectAddress;
    m_footnoteObjectAddress = item.m_footnoteObjectAddress;
    m_documentId = item.m_documentId;
    m_projectId = item.m_projectId;
    m_order = item.m_order;
    m_objectIndex = item.m_objectIndex;
    m_richTextRange = item.m_richTextRange;
    m_footnoteRichTextRange = item.m_footnoteRichTextRange;
    m_customString1 = item.m_customString1;
    m_customString2 = item.m_customString2;
    m_customString3 = item.m_customString3;
    m_customString4 = item.m_customString4;
    m_nameFormatString = item.m_nameFormatString;
    m_displayOptions = item.m_displayOptions;
}

bool wxRichTextInspectorPaletteItem::operator==(const wxRichTextInspectorPaletteItem& item) const
{
    return (
    m_kind == item.m_kind &&
    m_name == item.m_name &&
    m_id == item.m_id &&
    m_html == item.m_html &&
    m_details == item.m_details &&
    m_description == item.m_description &&
    m_documentId == item.m_documentId &&
    m_projectId == item.m_projectId &&
    m_order == item.m_order &&
    m_objectIndex == item.m_objectIndex &&
    m_richTextRange == item.m_richTextRange &&
    m_footnoteRichTextRange == item.m_footnoteRichTextRange &&
    m_customString1 == item.m_customString1 &&
    m_customString2 == item.m_customString2 &&
    m_customString3 == item.m_customString3 &&
    m_customString4 == item.m_customString4 &&
    m_nameFormatString == item.m_nameFormatString &&
    m_displayOptions == item.m_displayOptions &&
    DataUtilities::Eq(m_objectAddress.GetAddress(), item.m_objectAddress.GetAddress()) &&
    DataUtilities::Eq(m_footnoteObjectAddress.GetAddress(), item.m_footnoteObjectAddress.GetAddress())
    );
}

void wxRichTextInspectorPaletteItem::MakeDescriptionConsistent()
{
    if (m_description.Length() > 0)
    {
        if (m_description[m_description.Length()-1] == wxT('.'))
            m_description = m_description.Mid(0, m_description.Length()-1);
    }
}

// Make and set a unique id from the document id, object index, and object address.
wxString wxRichTextInspectorPaletteItem::MakeUniqueId(const wxString& projectId, long docId, int objectIdx, const wxRichTextObjectAddress& address, const wxRichTextRange& range, const wxRichTextObjectAddress& footnoteAddress, const wxRichTextRange& footnoteRange)
{
    wxString id;

    id << projectId << wxT(".");
    id << docId << wxT(".") << objectIdx;

    for (size_t i = 0; i < address.GetAddress().GetCount(); i++)
    {
        id << wxT(".") << address.GetAddress()[i];
    }
    if (!(range.GetStart() == -1 && range.GetEnd() == -1))
    {
        id << wxT(".") << range.GetStart() << wxT(".") << range.GetEnd();
    }

    if (!(footnoteRange.GetStart() == -1 && footnoteRange.GetEnd() == -1))
    {
        for (size_t i = 0; i < footnoteAddress.GetAddress().GetCount(); i++)
        {
            id << wxT(".") << footnoteAddress.GetAddress()[i];
        }
        id << wxT(".") << footnoteRange.GetStart() << wxT(".") << footnoteRange.GetEnd();
    }

    return id;
}

// Initialize
void wxRichTextInspectorPaletteList::Init()
{
}

// Copy
void wxRichTextInspectorPaletteList::Copy(const wxRichTextInspectorPaletteList& reg)
{
    m_items = reg.m_items;
    m_type = reg.m_type;
}

// Find the index for a name
int wxRichTextInspectorPaletteList::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

// Find the index for an id and document id
int wxRichTextInspectorPaletteList::FindById(const wxString& id, long docId) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (((docId == -1) || (m_items[i].GetDocumentId() == docId)) && m_items[i].GetId() == id)
            return (int) i;
    }
    return -1;
}

// Find item by name
wxRichTextInspectorPaletteItem* wxRichTextInspectorPaletteList::FindObjectByName(const wxString& name) const
{
    int idx = Find(name);
    if (idx != -1)
        return & m_items[idx];
    else
        return NULL;
}

static wxRichTextInspectorPaletteList* s_palette = NULL;
static int wxCMPFUNC_CONV wxRichTextInspectorPaletteSortComparison(wxRichTextInspectorPaletteItem** item1, wxRichTextInspectorPaletteItem** item2)
{
    if (s_palette)
        return s_palette->SortComparison(**item1, **item2);
    else
        return 0;
}

/// Sort the results
void wxRichTextInspectorPaletteList::Sort()
{
    s_palette = this;
    m_items.Sort(wxRichTextInspectorPaletteSortComparison);
    s_palette = NULL;
}

// Compare two items
int wxRichTextInspectorPaletteList::SortComparison(wxRichTextInspectorPaletteItem& item1, wxRichTextInspectorPaletteItem& item2)
{
    return wxStricmp(item1.GetName(), item2.GetName());
}

// Renumber items that have format strings
void wxRichTextInspectorPaletteList::Renumber(wxRichTextInspectorHandler* handler)
{
    int i;
    for (i = 1; i <= (int) m_items.GetCount(); i++)
    {
        wxRichTextInspectorPaletteItem& item(m_items[i-1]);
        if (!item.GetNameFormatString().IsEmpty())
        {
            wxString newName(wxRichTextInspectorHandler::FormatName(item.GetNameFormatString(), i));
            if (item.GetName() != newName)
            {
                item.SetName(newName);
                handler->SetHtml(item);
            }
        }
    }
}

/*!
 * wxRichTextInspectorPaletteListBox class
 */

IMPLEMENT_CLASS(wxRichTextInspectorPaletteListBox, wxHtmlListBoxEx)

BEGIN_EVENT_TABLE(wxRichTextInspectorPaletteListBox, wxHtmlListBoxEx)
    EVT_CHAR(wxRichTextInspectorPaletteListBox::OnChar)
END_EVENT_TABLE()

wxRichTextInspectorPaletteListBox::wxRichTextInspectorPaletteListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
        wxHtmlListBoxEx(parent, id, pos, size, style)
{
    m_paletteList = NULL;
    SetMargins(2, 2);

    wxColour newBg;
    if (UIUtilities::UsingDarkTheme())
        newBg = UIUtilities::GetGreySelectionBackgroundDarkTheme();
    else
        newBg = UIUtilities::GetGreySelectionBackground();
    SetSelectionBackground(newBg);
}

wxRichTextInspectorPaletteListBox::~wxRichTextInspectorPaletteListBox()
{
}

/// Returns the HTML for this item
wxString wxRichTextInspectorPaletteListBox::OnGetItem(size_t n) const
{
    wxString str;
    if (m_paletteList && (n < (size_t) m_paletteList->GetCount()))
    {
        wxRichTextInspectorPaletteItem& item = m_paletteList->GetItem(n);
        str = item.GetItemHtml();
    }
    return str;
}

/// Updates the list, for example if the results changed
void wxRichTextInspectorPaletteListBox::UpdateView()
{
    if (m_paletteList)
        SetItemCount(m_paletteList->GetCount());
    else
        SetItemCount(0);
    RefreshAll();
}

void wxRichTextInspectorPaletteListBox::OnChar(wxKeyEvent& event)
{
    if (isascii(event.GetKeyCode()) && event.GetKeyCode() != wxT('\t'))
    {
        wxRichTextInspectorPalettePanel* panel = wxDynamicCast(GetParent(), wxRichTextInspectorPalettePanel);
        if (panel)
        {
            wxString str;
            str += event.GetKeyCode();

            panel->m_searchCtrl->SetFocus();
            panel->m_searchCtrl->SetValue(str);
            panel->m_searchCtrl->SetSelection(-1, -1);
            panel->m_searchCtrl->SetInsertionPointEnd();
        }
    }
    else
        event.Skip();
}

// The panel containing the object list and other controls.

IMPLEMENT_CLASS(wxRichTextInspectorPalettePanel, wxPanel)

BEGIN_EVENT_TABLE(wxRichTextInspectorPalettePanel, wxPanel)
#if wxUSE_CHOICE_FOR_TYPE_CTRL
    EVT_CHOICE(wxID_RICHTEXT_INSPECTOR_PALETTE_CHOICES, wxRichTextInspectorPalettePanel::OnChoice)
#else
    EVT_COMBOBOX(wxID_RICHTEXT_INSPECTOR_PALETTE_CHOICES, wxRichTextInspectorPalettePanel::OnChoice)
#endif
    EVT_LISTBOX_DCLICK(wxID_RICHTEXT_INSPECTOR_PALETTE, wxRichTextInspectorPalettePanel::OnDoubleClickList)
    EVT_LISTBOX(wxID_RICHTEXT_INSPECTOR_PALETTE, wxRichTextInspectorPalettePanel::OnSelect)
    EVT_CONTEXT_MENU(wxRichTextInspectorPalettePanel::OnContextMenu)
    EVT_IDLE(wxRichTextInspectorPalettePanel::OnIdle)
    EVT_HTML_LINK_CLICKED(wxID_ANY, wxRichTextInspectorPalettePanel::OnURLClick)

    EVT_TEXT(wxID_RICHTEXT_INSPECTOR_PALETTE_SEARCH, wxRichTextInspectorPalettePanel::OnSearchTextUpdated)
    EVT_TEXT_ENTER(wxID_RICHTEXT_INSPECTOR_PALETTE_SEARCH, wxRichTextInspectorPalettePanel::OnSearchEnter)
    EVT_BUTTON(wxID_RICHTEXT_INSPECTOR_PALETTE_PREVIOUS_RESULT, wxRichTextInspectorPalettePanel::OnPreviousClick)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSPECTOR_PALETTE_PREVIOUS_RESULT, wxRichTextInspectorPalettePanel::OnSearchPreviousUpdate)
    EVT_BUTTON(wxID_RICHTEXT_INSPECTOR_PALETTE_NEXT_RESULT, wxRichTextInspectorPalettePanel::OnSearchNextClick )
    EVT_UPDATE_UI(wxID_RICHTEXT_INSPECTOR_PALETTE_NEXT_RESULT, wxRichTextInspectorPalettePanel::OnSearchNextUpdate )

    EVT_BUTTON(wxID_RICHTEXT_INSPECTOR_PALETTE_REFRESH, wxRichTextInspectorPalettePanel::OnRefresh)

#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    EVT_BUTTON(wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON, wxRichTextInspectorPalettePanel::OnMenuButton)
    EVT_MENU(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, wxRichTextInspectorPalettePanel::OnSearchAllDocuments)
#endif
    EVT_MENU(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, wxRichTextInspectorPalettePanel::OnSearchAllDocuments)
    EVT_MENU(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS, wxRichTextInspectorPalettePanel::OnSearchAllProjects)
    EVT_MENU(wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT, wxRichTextInspectorPalettePanel::OnSearchSingleDocument)

    EVT_CHECKLISTBOX(wxID_ANY, wxRichTextInspectorPalettePanel::OnToggleOption)

END_EVENT_TABLE()

wxRichTextInspectorHandlerPtrArray wxRichTextInspectorPalettePanel::sm_handlers;

bool wxRichTextInspectorPalettePanel::sm_suppressSelectionReset = false;
//wxString wxRichTextInspectorPalettePanel::m_currentType;

wxRichTextInspectorPalettePanel::wxRichTextInspectorPalettePanel(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    Init();

    Create(parent, id, pos, size, style);
}

static wxBitmap wxArtBitmap(const wxString& name, wxWindow* win)
{
    return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
}

static wxBitmap wxArtBitmapSmall(const wxString& name, wxWindow* win)
{
    if (HiDPI::GetHQArtwork())
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
    }
    else
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, wxSize(9,10)).GetBitmap(wxSize(9,10), win);
    }
}

#define ART_BITMAP(name) wxArtBitmap(name, this)
#define ART_BITMAP_SMALL(name) wxArtBitmapSmall(name, this)

bool wxRichTextInspectorPalettePanel::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    wxPanel::Create(parent, id, pos, size, style|wxBORDER_NONE);

    wxBitmap leftArrow = ART_BITMAP_SMALL(wxART_LEFT_ARROW);
    wxBitmap rightArrow = ART_BITMAP_SMALL(wxART_RIGHT_ARROW);
    if (!leftArrow.IsOk())
        leftArrow = wxBitmap(smallarrowleft_xpm);
    if (!rightArrow.IsOk())
        rightArrow = wxBitmap(smallarrowright_xpm);

    m_listBox = new wxRichTextInspectorPaletteListBox(this, wxID_RICHTEXT_INSPECTOR_PALETTE, wxDefaultPosition, wxDefaultSize, UIUtilities::GetControlBorderStyle());

    // Absolute top sizer
    wxSizer* rootTopSizer = new wxBoxSizer(wxVERTICAL);

    // A horizontal sizer that allows the potential for other controls alongside the
    // usual ones.
    wxSizer* parentHorizontalSizer = new wxBoxSizer(wxHORIZONTAL);
    rootTopSizer->Add(parentHorizontalSizer, 1, wxEXPAND, 0);

    // The top of the usual controls, but not top of the whole thing
    wxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    m_controlTopSizer = topSizer;
    parentHorizontalSizer->Add(topSizer, 1, wxEXPAND, 0);

    wxSizer* horizSizer = new wxBoxSizer(wxHORIZONTAL);
    topSizer->Add(horizSizer, 0, wxALL|wxEXPAND, 0);
#if wxUSE_CHOICE_FOR_TYPE_CTRL
    m_typeChoiceCtrl = new wxChoice(this, wxID_RICHTEXT_INSPECTOR_PALETTE_CHOICES, wxDefaultPosition, wxDefaultSize, m_displayNames);
#else
    m_typeChoiceCtrl = new wxComboBox(this, wxID_RICHTEXT_INSPECTOR_PALETTE_CHOICES, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_displayNames, wxCB_READONLY);
#endif
    horizSizer->Add(m_typeChoiceCtrl, 1, wxTOP|wxLEFT|wxRIGHT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_countCtrl = new wxStaticText(this, wxID_ANY, wxT("XXXXX"), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE|wxST_NO_AUTORESIZE);
    horizSizer->Add(m_countCtrl, 0, wxTOP|wxRIGHT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(this, wxSize(3, -1)).x);
    m_countCtrl->SetInitialSize(m_countCtrl->GetSize());
    m_countCtrl->SetLabel(wxEmptyString);

    wxButton* refreshButton = new wxButton( this, wxID_RICHTEXT_INSPECTOR_PALETTE_REFRESH, _("Refresh"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    horizSizer->Add(refreshButton, 0, wxTOP|wxRIGHT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(this, wxSize(3, -1)).x);
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    if (GetUseBitmapMenuButton())
    {
#if 1
        m_menuButton = new wxBitmapButton(this, wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON, ART_BITMAP(wxART_RICHTEXT_ELLIPSIS_ICON), wxDefaultPosition, wxDefaultSize);
#else
        if (UIUtilities::UsingDarkTheme())
        {
            m_menuButton = new wxBitmapButton(this, wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON, ART_BITMAP(wxART_RICHTEXT_HAMBURGER_INVERSE_ICON), wxDefaultPosition, wxDefaultSize);
        }
        else
        {
            m_menuButton = new wxBitmapButton(this, wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON, ART_BITMAP(wxART_RICHTEXT_HAMBURGER_ICON), wxDefaultPosition, wxDefaultSize);
        }
#endif
    }
    else
    {
        m_menuButton = new wxButton(this, wxID_RICHTEXT_INSPECTOR_PALETTE_MENU_BUTTON, wxT("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
    }
    horizSizer->Add(m_menuButton, 0, wxTOP|wxRIGHT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(this, wxSize(3, -1)).x);
#endif

    topSizer->Add(m_listBox, 5, wxTOP|wxLEFT|wxRIGHT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_customPanelBookCtrl = new wxExternalControllerBook(this, wxID_ANY, wxDefaultPosition, wxSize(200, 20), UIUtilities::GetControlBorderStyle());
    topSizer->Add(m_customPanelBookCtrl, 0, wxTOP|wxLEFT|wxRIGHT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_informationHTMLCtrl = new wxEnhancedHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(200, 20), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL|UIUtilities::GetControlBorderStyle());
    m_informationHTMLCtrl->SetBorders(4);
    topSizer->Add(m_informationHTMLCtrl, 1, wxTOP|wxLEFT|wxRIGHT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_optionsCheckListCtrl = new wxHtmlCheckListBox(this, wxID_ANY, wxDefaultPosition, wxSize(200, 20));
    topSizer->Add(m_optionsCheckListCtrl, 2, wxTOP|wxLEFT|wxRIGHT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);

    /// Allow custom controls
    AddFurtherControls(parentHorizontalSizer, topSizer);

    SetSizer(rootTopSizer);

    topSizer->Show(m_customPanelBookCtrl, false);
    topSizer->Show(m_informationHTMLCtrl, false);
    topSizer->Show(m_optionsCheckListCtrl, false);

    wxBoxSizer* searchSizer = new wxBoxSizer(wxHORIZONTAL);
    topSizer->Add(searchSizer, 0, wxGROW, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_searchCtrl = new wxFixedSearchCtrl( this, wxID_RICHTEXT_INSPECTOR_PALETTE_SEARCH, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
    m_searchCtrl->SetHelpText(_("Searches for an object."));
    if (IsUsingTooltips())
        m_searchCtrl->SetToolTip(_("Searches for an object."));
    searchSizer->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_previousButton = new wxBitmapButton( this, wxID_RICHTEXT_INSPECTOR_PALETTE_PREVIOUS_RESULT, leftArrow, wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    m_previousButton->SetHelpText(_("Shows the previous search result."));
    if (IsUsingTooltips())
        m_previousButton->SetToolTip(_("Shows the previous search result."));
    searchSizer->Add(m_previousButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(this, wxSize(3, -1)).x);

    m_nextButton = new wxBitmapButton( this, wxID_RICHTEXT_INSPECTOR_PALETTE_NEXT_RESULT, rightArrow, wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    m_nextButton->SetHelpText(_("Shows the next search result."));
    if (IsUsingTooltips())
        m_nextButton->SetToolTip(_("Shows the next search result."));
    searchSizer->Add(m_nextButton, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(this, wxSize(3, -1)).x);

    if (m_searchCtrl->FindTextCtrl())
        m_searchCtrl->FindTextCtrl()->PushEventHandler(new wxRichTextInspectorPaletteSearchCtrlEventHandler(this));

    return true;
}

wxRichTextInspectorPalettePanel::~wxRichTextInspectorPalettePanel()
{
    if (m_searchCtrl->FindTextCtrl())
        m_searchCtrl->FindTextCtrl()->PopEventHandler(true);
}

void wxRichTextInspectorPalettePanel::Init()
{
    m_usingTooltips = true;
    m_currentResult = -1;
    m_listBox = NULL;
    m_richTextCtrl = NULL;
    m_currentDocumentId = -1;
    m_typeChoiceCtrl = NULL;
    m_searchCtrl = NULL;
    m_countCtrl = NULL;
    m_informationHTMLCtrl = NULL;
    m_globalSearchDone = false;
    m_searchedProject = wxEmptyString;
    m_optionsCheckListCtrl = NULL;
    m_customPanelBookCtrl = NULL;
    m_controlTopSizer = NULL;

    m_enableContextMenu = true;
    m_enableDoubleClick = true;
    m_doubleClickEndsDialog = false;
    m_timeModified = 0;
    m_handlerOnIdleTimeModified = 0;
    //m_sourceIsModified = false;
    m_refreshRequestStatus = RefreshRequest_None;
    m_showImmediately = false;
    m_config = NULL;
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    m_menuButton = NULL;
    m_searchAllDocuments = false;
#endif
    m_disableSelection = false;
    m_previousButton = NULL;
    m_nextButton = NULL;
    m_freezeCount = 0;
    m_notificationSuppressionCount = 0;
    m_useBitmapMenuButton = false;
    // Allowing means putting it on a menu.
    m_allowMultiProjectSearch = false;
    // Whether all project search is actually enabled.
    m_searchAllProjects = false;
}

// Call from editor to notify that a change has occurred. Won't result in immediate update
void wxRichTextInspectorPalettePanel::NotifyModified(long docId)
{
    if (SuppressingNotification())
        return;

    if (docId != -1)
    {
        if (m_refreshRequestStatus != RefreshRequest_All)
        {
            m_refreshRequestStatus = RefreshRequest_SpecifiedDocuments;
            if (m_modifiedDocuments.Index(docId) == wxNOT_FOUND)
                m_modifiedDocuments.Add(docId);
        }
    }
    else
    {
        m_refreshRequestStatus = RefreshRequest_All;
        m_modifiedDocuments.Clear();
    }

    //m_sourceIsModified = true;
    m_timeModified = wxGetLocalTime();
}

// Gets the selected item, if any
wxRichTextInspectorPaletteItem* wxRichTextInspectorPalettePanel::GetSelection()
{
    int idx = GetListBox()->GetSelection();
    if (idx != -1 && (idx < (int) m_items.GetCount()))
        return & m_items.GetItem(idx);
    return NULL;
}

// Set the selection and do the selection action
void wxRichTextInspectorPalettePanel::SetSelection(int idx, bool ensureVisible)
{
    if (/* idx >= 0 && */ idx < (int) m_items.GetCount())
    {
        // Ensure we show the position by actually changing the selection here,
        // or vlbox may not think it needs to scroll into position
        if (ensureVisible && !GetListBox()->IsVisible(idx))
            GetListBox()->SetSelection(-1);

        GetListBox()->SetSelection(idx);
        if (!m_currentType.IsEmpty() && idx >= 0 && idx < int(m_items.GetCount()))
        {
            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                wxRichTextInspectorPaletteItem& item = m_items.GetItem(idx);
                handler->OnSelect(m_currentType, m_items, item, this, GetRichTextCtrl());

                if (handler->ShowsCustomPanel(m_currentType))
                    handler->ShowCustomPanel(m_currentType, this);
            }
        }
    }
}

// Is this window or one of its child controls focused?
bool wxRichTextInspectorPalettePanel::IsWindowFocused() const
{
    wxWindow* focusWindow = wxWindow::FindFocus();
    wxTextCtrl* searchTextCtrl = GetSearchCtrl() ? GetSearchCtrl()->FindTextCtrl() : NULL;
    return (focusWindow == this || focusWindow == GetListBox() || focusWindow == searchTextCtrl ||
        focusWindow == m_nextButton || focusWindow == m_previousButton || focusWindow == m_menuButton);
}

void wxRichTextInspectorPalettePanel::SetConfig(wxConfigBase* config)
{
    m_config = config;
#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
    if (m_config)
    {
        m_config->Read(wxT("Inspector/AllDocuments"), & m_searchAllDocuments);
        m_config->Read(wxT("Inspector/AllProjects"), & m_searchAllProjects);
    }
#endif
}

void wxRichTextInspectorPalettePanel::OnIdle(wxIdleEvent& event)
{
    static bool s_InOnIdle = false;

    if (s_InOnIdle)
        return;

    if (IsInspectorFrozen())
        return;

    s_InOnIdle = true;

    // Won't be updated if not shown, e.g. because another tab is showing.
    if (IsModified() && IsShownOnScreen())
    {
        const int delayBeforeUpdate = 2;
        if (m_showImmediately || (wxGetLocalTime() > (m_timeModified + delayBeforeUpdate)))
        {
            //m_sourceIsModified = false;
            m_showImmediately = false;
            m_timeModified = wxGetLocalTime();
            RefreshInspector();
            SetRefreshRequestStatus(RefreshRequest_None);
            GetModifiedDocuments().Clear();
        }
    }
    if (IsShownOnScreen())
    {
        const int delayBeforeUpdate = 2;
        if (wxGetLocalTime() > (m_handlerOnIdleTimeModified + delayBeforeUpdate))
        {
            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                handler->OnIdle(m_currentType, m_items, this, GetRichTextCtrl());

                m_handlerOnIdleTimeModified = wxGetLocalTime();
            }
        }
    }

    s_InOnIdle = false;

    event.Skip();
}

void wxRichTextInspectorPalettePanel::OnDoubleClickList(wxCommandEvent& event)
{
    DoDefaultAction();
}

void wxRichTextInspectorPalettePanel::DoDefaultAction()
{
    if (m_doubleClickEndsDialog)
    {
        wxDialog* dialog = wxDynamicCast(wxGetTopLevelParent(this), wxDialog);
        if (dialog && dialog->IsModal())
        {
            dialog->EndModal(wxID_OK);
            return;
        }
    }
    else if (!m_enableDoubleClick)
        return;
        
    wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
    if (handler)
    {
        int idx = m_listBox->GetSelection();
        if (idx != -1 && (idx < (int) m_items.GetCount()))
        {
            wxRichTextInspectorPaletteItem& item = m_items.GetItem(idx);
            handler->OnActivate(m_currentType, m_items, item, this, GetRichTextCtrl());
        }
    }
}

void wxRichTextInspectorPalettePanel::OnSelect(wxCommandEvent& event)
{
    if (GetDisableSelection())
        return;

    int idx = event.GetSelection();
    if (idx != -1 && !m_currentType.IsEmpty())
    {
        wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
        if (handler)
        {
            if (idx != -1 && (idx < (int) m_items.GetCount()))
            {
                wxRichTextInspectorPaletteItem& item = m_items.GetItem(idx);
                handler->OnSelect(m_currentType, m_items, item, this, GetRichTextCtrl());

            }

            if (handler->ShowsCustomPanel(m_currentType))
                handler->ShowCustomPanel(m_currentType, this);
        }
    }
}

void wxRichTextInspectorPalettePanel::OnChoice(wxCommandEvent& event)
{
    if (event.GetSelection() != -1)
    {
        m_currentType = m_types[event.GetSelection()];
        if (GetRichTextCtrl())
        {
            // Give handler or panel a chance to do something e.g. show a dialog
            // before we do the search. E.g. for Find to show a dialog if there is no data yet.

            SelectingType(m_currentType);

            RefreshInspector(true /* force all */);
        }
    }
}

// Clicks on HTML window
void wxRichTextInspectorPalettePanel::OnURLClick(wxHtmlLinkEvent& event)
{
    if (GetRichTextCtrl())
    {
        if (!m_currentType.IsEmpty())
        {
            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                wxString url = event.GetLinkInfo().GetHref();
                if (handler->OnURLClick(this, m_listBox->GetPaletteList(), GetRichTextCtrl(), m_currentType, url))
                    return;
            }
        }
    }
    event.Skip();
}

void wxRichTextInspectorPalettePanel::RefreshInspector(bool forceRefreshAll)
{
    if (IsInspectorFrozen())
        return;

    if (forceRefreshAll)
    {
        SetRefreshRequestStatus(RefreshRequest_All);
        GetModifiedDocuments().Clear();
    }

    if (!GetRichTextCtrl())
    {
        m_items.Clear();
        if (!GetSuppressSelectionReset())
            m_listBox->SetSelection(-1);

        m_listBox->SetPaletteList(& m_items);
        m_listBox->UpdateView();
        //m_sourceIsModified = false;
        m_refreshRequestStatus = RefreshRequest_None;
        m_modifiedDocuments.Clear();
        ClearItemCount();
        m_controlTopSizer->Show(m_informationHTMLCtrl, false);
        m_controlTopSizer->Show(m_optionsCheckListCtrl, false);
        m_controlTopSizer->Show(m_customPanelBookCtrl, false);
        SetGlobalSearchDone(false);
        SetSearchedProject(wxEmptyString);
    }
    else
    {
        if (!m_currentType.IsEmpty())
        {
            int lastSelectedIdx = m_listBox->GetSelection();
            if ((m_currentType != m_lastDisplayedType) || forceRefreshAll)
                lastSelectedIdx = -1;

            wxString lastSelectedItemId;
            if (!forceRefreshAll && m_listBox->GetSelection() != -1 && m_listBox->GetSelection() < (int) m_items.GetCount() && m_listBox->GetSelection() >= 0)
                lastSelectedItemId = m_items.GetItem(m_listBox->GetSelection()).GetId();

            if (!GetSuppressSelectionReset())
                m_listBox->SetSelection(-1);

            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                // Try to get display to refresh before a potentially long operation
                Update();
                if (wxTheApp->GetTopWindow())
                    wxTheApp->GetTopWindow()->Update();

                // Enable the handler to set up optimisations if appropriate
                handler->PreSearch(this, m_currentType);

#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
                if (GetSearchAllDocuments() && CanSearchAllDocuments())
                {
                    handler->FillListAllDocuments(this, m_currentType, m_items, GetCurrentDocumentId());
                    SetGlobalSearchDone(true);
                }
                else
#endif
                {
                    m_items.Clear();
                    handler->FillList(this, m_currentType, m_items, GetRichTextCtrl()->GetBuffer(), GetCurrentDocumentId(),
                        GetCurrentObjectIndex());
                    SetGlobalSearchDone(false);
                }

                SetSearchedProject(handler->GetProjectName(GetCurrentDocumentId()));

                m_items.SetType(m_currentType);
                m_listBox->SetPaletteList(& m_items);
                m_listBox->UpdateView();
                ShowItemCount();

                bool infoIsShown = m_informationHTMLCtrl->IsShown();
                bool optionsAreShown = m_optionsCheckListCtrl->IsShown();
                bool customPanelIsShown = m_customPanelBookCtrl->IsShown();

                if (handler->ShowsInformationPane(m_currentType))
                {
                    handler->ShowInformation(m_currentType, m_informationHTMLCtrl);
                    m_controlTopSizer->Show(m_informationHTMLCtrl, true);
                }
                else
                    m_controlTopSizer->Show(m_informationHTMLCtrl, false);

                // Optimization: only initialise if showing for the first time
                if (m_lastDisplayedType != m_currentType)
                {
                    if (handler->ShowsOptionsList(m_currentType))
                    {
                        handler->ShowOptions(m_currentType, m_optionsCheckListCtrl);
                        m_controlTopSizer->Show(m_optionsCheckListCtrl, true);
                    }
                    else
                        m_controlTopSizer->Show(m_optionsCheckListCtrl, false);

                    if (handler->ShowsCustomPanel(m_currentType))
                    {
                        // Create custom panel if not done yet
                        int idx = m_customPanelBookCtrl->FindPage(m_currentType);
                        if (idx == wxNOT_FOUND)
                            handler->CreateCustomPanel(m_currentType, m_customPanelBookCtrl);

                        handler->ShowCustomPanel(m_currentType, this);

                        // Seems to be needed to get sizing to work - hide, then show
                        m_controlTopSizer->Show(m_customPanelBookCtrl, false);
                        Layout();
                        customPanelIsShown = false;

                        idx = m_customPanelBookCtrl->FindPage(m_currentType);
                        if (idx != wxNOT_FOUND)
                            m_customPanelBookCtrl->SetSelection(idx);

                        wxWindow* currentPage = m_customPanelBookCtrl->GetCurrentPage();

                        wxSize sz = handler->GetCustomPanelSize(m_currentType, m_customPanelBookCtrl);

                        if (currentPage)
                        {
                            if (sz == wxDefaultSize)
                            {
                                sz = currentPage->GetBestSize();

                                sz += m_customPanelBookCtrl->GetSize() - m_customPanelBookCtrl->GetClientSize();
                            }

                            // Should be a small minimum size
                            sz.x = 40;
                            //sz.x = m_listBox->GetSize().x;
#if 0
                            size_t i;
                            for (i = 0; i < m_customPanelBookCtrl->GetPageCount(); i++)
                            {
                                wxWindow* w = m_customPanelBookCtrl->GetPage(i);
                                w->SetMinSize(sz);
                            }
#endif
                            m_customPanelBookCtrl->SetMinSize(sz);
                        }

                        m_controlTopSizer->Show(m_customPanelBookCtrl, true);
                    }
                    else
                        m_controlTopSizer->Show(m_customPanelBookCtrl, false);
                }

                if (infoIsShown != m_informationHTMLCtrl->IsShown() ||
                    optionsAreShown != m_optionsCheckListCtrl->IsShown() ||
                    customPanelIsShown != m_customPanelBookCtrl->IsShown())
                {
                    Layout();
                }

                if (!GetSuppressSelectionReset() && !lastSelectedItemId.IsEmpty() && m_currentType == m_items.GetType())
                {
                    // Select the old item if possible
                    int idx = m_items.FindById(lastSelectedItemId, -1);
                    if (idx == wxNOT_FOUND && lastSelectedIdx != wxNOT_FOUND)
                    {
                        idx = lastSelectedIdx;

                         while (idx >= (int) m_items.GetCount())
                             idx --;
                    }

                    if (idx != wxNOT_FOUND)
                    {
                        m_listBox->SetSelection(idx);
                    }
                }

                m_refreshRequestStatus = RefreshRequest_None;
                m_modifiedDocuments.Clear();
                
                if (handler->ShowsCustomPanel(m_currentType))
                    handler->ShowCustomPanel(m_currentType, this);

                if (m_listBox->GetSelection() == wxNOT_FOUND && m_items.GetCount() > 0 && handler->HasInitialSection(GetCurrentType()))
                    SetSelection(0);

                DoSearch();
            }
            m_lastDisplayedType = m_currentType;
        }
    }
}

// Refresh just the existing items and item count. And the custom
// panel, if any
void wxRichTextInspectorPalettePanel::UpdateInspectorView()
{
    GetListBox()->UpdateView();
    ShowItemCount();

    wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
    if (handler)
    {
        if (handler->ShowsCustomPanel(m_currentType))
            handler->ShowCustomPanel(m_currentType, this);
    }
}

// Clear the list
void wxRichTextInspectorPalettePanel::ClearInspector()
{
    m_items.Clear();
    m_listBox->SetPaletteList(& m_items);
    m_listBox->UpdateView();
    m_richTextCtrl = NULL;
    //m_sourceIsModified = false;
    m_refreshRequestStatus = RefreshRequest_None;
    m_modifiedDocuments.Clear();
    m_showImmediately = false;
    SetGlobalSearchDone(false);
    SetSearchedProject(wxEmptyString);
    ClearItemCount();
}

void wxRichTextInspectorPalettePanel::ClearInspectorList()
{
    m_items.Clear();
    m_listBox->SetPaletteList(& m_items);
    m_listBox->UpdateView();
    ClearItemCount();
    Update();
}

// Shows the custom panel
void wxRichTextInspectorPalettePanel::ShowCustomPanel()
{
    wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
    if (handler)
    {
        handler->ShowCustomPanel(m_currentType, this);
    }
}

// Set the item count display
void wxRichTextInspectorPalettePanel::ShowItemCount(bool update)
{
    m_countCtrl->SetLabel(wxString::Format(wxT("%d"), (int) m_items.GetCount()));
    if (update)
    {
        Update();
        //m_countCtrl->Update();
    }
}

// Clear the item count display
void wxRichTextInspectorPalettePanel::ClearItemCount()
{
    m_countCtrl->SetLabel(wxEmptyString);
}

void wxRichTextInspectorPalettePanel::OnContextMenu(wxContextMenuEvent& event)
{
    if (!m_enableContextMenu)
    {
        event.Skip();
    }

    if (!ShowContextMenu(true /* show at the item position */, event.GetPosition(), this))
        event.Skip();
}

// Shows a menu
bool wxRichTextInspectorPalettePanel::ShowContextMenu(bool showAtItemPosition, const wxPoint& pos, wxWindow* eventSource)
{
    if (m_currentType.IsEmpty())
        return false;

    wxRichTextInspectorDisabler disabler(this);

    int idx = wxNOT_FOUND;
    if (pos == wxDefaultPosition)
    {
        idx = GetListBox()->GetSelection();
    }
    else
    {
        wxSize sz = GetListBox()->GetClientSize();
        wxPoint clientPos = GetListBox()->ScreenToClient(pos);
        if (clientPos.x >= 0 && clientPos.y >= 0 && clientPos.x < sz.x && clientPos.y < sz.y)
#if wxCHECK_VERSION(2,9,0)
            idx = GetListBox()->VirtualHitTest(clientPos.y);
#else
            idx = GetListBox()->HitTest(clientPos);
#endif
    }

    // Leave it to the handle to decide whether to do this
#if 0
    if (idx != wxNOT_FOUND)
    {
        GetListBox()->SetFocus();
        GetListBox()->SetSelection(idx);
    }
#endif

    wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
    if (handler)
    {
#if 0
        wxRichTextInspectorPaletteItem* item = NULL;
        if (idx != -1 && (idx < (int) m_items.GetCount()))
        {
            item = & m_items.GetItem(idx);
        }
#endif
        return handler->OnContextMenu(this, m_currentType, idx, pos);
    }

    return false;
}

void wxRichTextInspectorPalettePanel::ShowCurrentResult(bool doSelectionAction)
{
    if (m_currentResult != -1 && (m_currentResult < (int) m_searchResults.GetCount()))
    {
        int idx = m_searchResults[m_currentResult];
        if (doSelectionAction)
            SetSelection(idx);
        else if (idx >= 0 && (idx < (int) m_items.GetCount()))
        {
            m_listBox->SetSelection(idx);
        }
    }
}

void wxRichTextInspectorPalettePanel::DoSearch()
{
    m_currentResult = -1;

    wxString searchText = m_searchCtrl->GetValue().Lower();
    m_searchResults.Clear();

    if (!searchText.IsEmpty())
    {
        size_t i;
        for (i = 0; i < m_items.GetCount(); i++)
        {
            wxRichTextInspectorPaletteItem& thisItem = m_items.GetItem(i);
            // Changed to accept any substring, not just at the start
            if ((thisItem.GetName().Lower().Find(searchText) != wxNOT_FOUND) ||
                ((thisItem.GetDescription().Lower().Find(searchText) != -1) || (thisItem.GetDetails().Lower().Find(searchText) != -1)))
                m_searchResults.Add(i);
        }
    }

    if (m_searchResults.GetCount() > 0)
    {
        m_currentResult = 0;
        ShowCurrentResult(false /* no selection action */);
    }
}

void wxRichTextInspectorPalettePanel::OnSearchTextUpdated(wxCommandEvent& event)
{
    DoSearch();
}

void wxRichTextInspectorPalettePanel::OnSearchEnter(wxCommandEvent& event)
{
    DoDefaultAction();
}

void wxRichTextInspectorPalettePanel::OnPreviousClick(wxCommandEvent& event)
{
    if (m_currentResult > 0)
    {
        m_currentResult --;
        ShowCurrentResult();
#if 0
        if (!m_currentType.IsEmpty())
        {
            int idx = m_searchResults[m_currentResult];
            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                if (idx != -1 && (idx < (int) m_items.GetCount()))
                {
                    wxRichTextInspectorPaletteItem& item = m_items.GetItem(idx);
                    handler->OnSelect(m_currentType, m_items, item, this, GetRichTextCtrl());
                }
            }
        }
#endif
    }
}

void wxRichTextInspectorPalettePanel::OnSearchPreviousUpdate(wxUpdateUIEvent& event)
{
    event.Enable((m_searchResults.GetCount() > 0) && (m_currentResult > 0));
}

void wxRichTextInspectorPalettePanel::OnSearchNextClick(wxCommandEvent& event)
{
    if (m_currentResult < (int) (m_searchResults.GetCount()-1))
    {
        m_currentResult ++;
        ShowCurrentResult();

#if 0
        if (!m_currentType.IsEmpty())
        {
            int idx = m_searchResults[m_currentResult];
            wxRichTextInspectorHandler* handler = FindHandlerByType(m_currentType);
            if (handler)
            {
                if (idx != -1 && (idx < (int) m_items.GetCount()))
                {
                    wxRichTextInspectorPaletteItem& item = m_items.GetItem(idx);
                    handler->OnSelect(m_currentType, m_items, item, this, GetRichTextCtrl());
                }
            }
        }
#endif
    }
}

void wxRichTextInspectorPalettePanel::OnSearchNextUpdate(wxUpdateUIEvent& event)
{
    event.Enable((m_searchResults.GetCount() > 0) && (m_currentResult < (int) (m_searchResults.GetCount()-1)));
}

void wxRichTextInspectorPalettePanel::OnRefresh(wxCommandEvent& event)
{
    RefreshInspector(true /* force all */);
}

#if wxUSE_RICHTEXTINSPECTOR_MENU_BUTTON
void wxRichTextInspectorPalettePanel::OnMenuButton(wxCommandEvent& event)
{
    wxRichTextInspectorHandler* handler = FindHandlerByType(GetCurrentType());
    if (handler)
        handler->ShowMoreMenu(this, GetCurrentType());
}

void wxRichTextInspectorPalettePanel::OnSearchAllDocuments(wxCommandEvent& event)
{
    if (GetAllowMultiProjectSearch())
    {
        if (event.IsChecked())
        {
            m_searchAllDocuments = true;
            m_searchAllProjects = false;
        }
        else
        {
            // ??
            m_searchAllDocuments = false;
            m_searchAllProjects = false;
        }
        m_config->Write(wxT("Inspector/AllDocuments"), m_searchAllDocuments);
        m_config->Write(wxT("Inspector/AllProjects"), m_searchAllProjects);
    }
    else
    {
        // Behaviour if using only All Documents
        m_searchAllDocuments = !m_searchAllDocuments;

        if (m_config)
        {
            m_config->Write(wxT("Inspector/AllDocuments"), m_searchAllDocuments);
        }
    }

    RefreshInspector(true /* force all */);
}

void wxRichTextInspectorPalettePanel::OnSearchAllProjects(wxCommandEvent& event)
{
    if (GetAllowMultiProjectSearch())
    {
        if (event.IsChecked())
        {
            m_searchAllProjects = true;
            m_searchAllDocuments = true;
        }
        else
        {
            m_searchAllProjects = false;
            m_searchAllDocuments = true;
        }
    }

    if (m_config)
    {
        m_config->Write(wxT("Inspector/AllProjects"), m_searchAllProjects);
        m_config->Write(wxT("Inspector/AllDocuments"), m_searchAllDocuments);
    }

    RefreshInspector(true /* force all */);
}

void wxRichTextInspectorPalettePanel::OnSearchSingleDocument(wxCommandEvent& event)
{
    if (event.IsChecked())
    {
        m_searchAllProjects = false;
        m_searchAllDocuments = false;
    }
    else
    {
        // ??
        m_searchAllProjects = false;
        m_searchAllDocuments = true;
    }

    if (m_config)
    {
        m_config->Write(wxT("Inspector/AllDocuments"), m_searchAllProjects);
        m_config->Write(wxT("Inspector/AllProjects"), m_searchAllProjects);
    }

    RefreshInspector(true /* force all */);
}

#endif

void wxRichTextInspectorPalettePanel::OnToggleOption(wxCommandEvent& event)
{
    if (m_optionsCheckListCtrl && m_optionsCheckListCtrl->GetId() == event.GetId())
    {
        wxRichTextInspectorHandler* handler = FindHandlerByType(GetCurrentType());
        if (handler)
        {
            int idx = event.GetInt();
            bool value = m_optionsCheckListCtrl->IsChecked(idx);
            handler->OptionToggled(GetCurrentType(), m_optionsCheckListCtrl, idx, value);

            // Will cause results to be updated
            NotifyModified();
        }
    }
    else
        event.Skip();
}

void wxRichTextInspectorPalettePanel::ClearHandlers()
{
    size_t i;
    for (i = 0; i < sm_handlers.GetCount(); i++)
    {
        delete sm_handlers[i];
    }
    sm_handlers.clear();
}

// Get the display name for the type
wxString wxRichTextInspectorPalettePanel::GetDisplayNameForType(const wxString& inspectorType) const
{
    int idx = m_types.Index(inspectorType);
    if (idx != wxNOT_FOUND)
        return m_displayNames[idx];
    else
        return inspectorType;
}

// Initialise by querying handlers and enumerating types and names
bool wxRichTextInspectorPalettePanel::InitialiseTypes()
{
    m_types.Clear();
    m_displayNames.Clear();
    size_t i;
    for (i = 0; i < sm_handlers.GetCount(); i++)
    {
        sm_handlers[i]->EnumerateSupportedTypes(m_types, m_displayNames);
    }
    
    if (m_typeChoiceCtrl && m_displayNames.GetCount() > 0)
    {
        m_typeChoiceCtrl->Freeze();
        m_typeChoiceCtrl->Append(m_displayNames);
        m_typeChoiceCtrl->Thaw();
        int idx = 0;
        if (!m_currentType.IsEmpty())
        {
            idx = m_types.Index(m_currentType);
            if (idx == wxNOT_FOUND)
                idx = 0;
        }
        m_typeChoiceCtrl->SetSelection(idx);
        m_currentType = m_types[idx];
    }
    return true;
}

// Set the type and show the search results
bool wxRichTextInspectorPalettePanel::ShowType(const wxString& typeName)
{
    int idx = m_types.Index(typeName);
    if (idx == wxNOT_FOUND)
        return false;

    m_currentType = typeName;
    m_typeChoiceCtrl->SetSelection(idx);

    RefreshInspector(true /* force all */);

    return true;
}

wxRichTextInspectorHandler* wxRichTextInspectorPalettePanel::FindHandlerByType(const wxString& type)
{
    size_t i;
    for (i = 0; i < sm_handlers.GetCount(); i++)
    {
        if (sm_handlers[i]->Handles(type))
            return sm_handlers[i];
    }
    return NULL;
}

// Get a help topic
int wxRichTextInspectorPalettePanel::GetHelpTopic()
{
    wxRichTextInspectorHandler* handler = FindHandlerByType(GetCurrentType());
    if (handler)
        return handler->GetHelpTopic(GetCurrentType());
    else
        return -1;
}

BEGIN_EVENT_TABLE(wxRichTextInspectorPaletteSearchCtrlEventHandler, wxEvtHandler)
    EVT_KEY_DOWN(wxRichTextInspectorPaletteSearchCtrlEventHandler::OnKeyDown)
END_EVENT_TABLE()

IMPLEMENT_CLASS(wxRichTextInspectorHandler, wxEvtHandler)

void wxRichTextInspectorPaletteSearchCtrlEventHandler::OnKeyDown(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_UP)
    {
        int sel = m_panel->m_listBox->GetSelection();
        if (sel > 0)
        {
            sel --;
            m_panel->m_listBox->SetSelection(sel);
        }
        m_panel->m_listBox->SetFocus();
    }
    else if (event.GetKeyCode() == WXK_DOWN)
    {
        int sel = m_panel->m_listBox->GetSelection();
        if (sel < (int)(m_panel->m_items.GetCount()-1))
        {
            sel ++;
            m_panel->m_listBox->SetSelection(sel);
        }
        m_panel->m_listBox->SetFocus();
    }
    else
        event.Skip();
}

wxRichTextInspectorPaletteItem& wxRichTextInspectorHandler::AddItem(const wxString& name, const wxString& descr, const wxString& details,
    wxRichTextObject* obj, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
    long documentId, int objectIndex, int flags, const wxString& id, const wxRichTextRange& range,
    wxRichTextObject* footnoteObj, const wxRichTextRange& footnoteRange)
{
    wxRichTextObjectAddress objAddress, footnoteObjAddress;

    if (obj)
        objAddress.Create(& buffer, obj);

    if (footnoteObj && footnoteObj->GetBuffer())
        footnoteObjAddress.Create(footnoteObj->GetBuffer(), footnoteObj);

    return AddItem(name, descr, details, objAddress, type, list, buffer, documentId, objectIndex, flags, id, range, footnoteObjAddress, footnoteRange);
}

/// Helper function for handlers
wxRichTextInspectorPaletteItem& wxRichTextInspectorHandler::AddItem(const wxString& name, const wxString& descr, const wxString& details,
    const wxRichTextObjectAddress& objAddress, const wxString& type, wxRichTextInspectorPaletteList& list, wxRichTextBuffer& buffer,
    long documentId, int objectIndex, int flags, const wxString& id, const wxRichTextRange& range,
    const wxRichTextObjectAddress& footnoteObjAddress, const wxRichTextRange& footnoteRange)
{
    wxRichTextInspectorPaletteItem item(name);
    item.SetId(id);
    item.SetDescription(descr);
    item.SetDetails(details);
    item.SetDocumentId(documentId);
    item.SetObjectIndex(objectIndex);
    item.SetRange(range);
    item.SetFootnoteRange(footnoteRange);
    item.SetOrder((int) list.GetCount());
    item.SetDisplayOptions(flags);
    item.SetObjectAddress(objAddress);
    item.SetFootnoteObjectAddress(footnoteObjAddress);
    item.SetKind(type);

    SetHtml(item);

    list.AddObject(item);
    return list.GetItems()[list.GetItems().GetCount()-1];
}

static bool ContainsHTML(const wxString& html)
{
    return (html.Find(wxT("<a href")) != wxNOT_FOUND || html.Find(wxT("<br>")) != wxNOT_FOUND || html.Find(wxT("<p>")) != wxNOT_FOUND || html.Find(wxT("<img")) != wxNOT_FOUND || html.Find(wxT("&amp;")) != wxNOT_FOUND);
}

void wxRichTextInspectorHandler::SetHtml(wxRichTextInspectorPaletteItem& item)
{
    int maxLength = 100;
    wxString html;

    html << wxT("<html><head><meta charset=\"UTF-8\"></head><body leftmargin=5 topmargin=5 rightmargin=5 bottommargin=5");
    html << wxT(">");

    html << wxT("<p>");
    html << wxT("<font color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"") << wxHtmlListBoxEx::GetFontSizeSpec() << wxT(">");

    wxString summary(item.GetName());

    // Don't do conversion to HTML if there's a link - assume we have already converted it if necessary
    if (item.GetDisplayOptions() == HTMLConversion_Auto)
    {
        if (!ContainsHTML(summary))
            DataUtilities::ConvertTextToHTML(summary);
    }
    else if (item.GetDisplayOptions() == HTMLConversion_Convert)
        DataUtilities::ConvertTextToHTML(summary);

    html << summary;

    if (!item.GetDescription().IsEmpty())
    {
        if (item.GetDescription().Find(wxT("<br>")) != 0)
            html << wxT("<br>");

        html << wxT("<font size=-1 color=\"");
        if (UIUtilities::UsingDarkTheme())
            html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
        else
            html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
        html << wxT("\">");

        wxString descr(item.GetDescription());
        descr.Replace(wxT("\n"), wxT(" "));

        if ((0 == (item.GetDisplayOptions() & HTMLConversion_DoNotTruncateDescription)) && maxLength != -1 && (int) descr.Length() > maxLength)
            descr = descr.Left(maxLength) + wxT("...");

        // Compatibility with previous behaviour (always convert)
        if ((item.GetDisplayOptions() == HTMLConversion_Auto && !ContainsHTML(descr)) || item.GetDisplayOptions() == HTMLConversion_Convert)
            DataUtilities::ConvertTextToHTML(descr);

        html << descr;
        html << wxT("</font>");
    }
    if (!item.GetDetails().IsEmpty())
    {
        html << wxT("<br>");
        html << wxT("<font size=-1");

        if (UIUtilities::UsingDarkTheme())
            html << wxT(" color=\"") << UIUtilities::GetWindowText3DarkTheme().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
        else
            html << wxT(" color=\"") << UIUtilities::GetWindowText3().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");

        html << wxT(">");
        wxString text = item.GetDetails();
        // Compatibility with previous behaviour (always convert)
        if ((item.GetDisplayOptions() == HTMLConversion_Auto && !ContainsHTML(text)) || item.GetDisplayOptions() == HTMLConversion_Convert)
            DataUtilities::ConvertTextToHTML(text);
        html << text;
        html << wxT("</font>");
    }

    html << wxT("</font>");
    html << wxT("</p>");
    html << wxT("</body></html>");
    item.SetItemHtml(html);
}

// Helper for formatting a name with a number
wxString wxRichTextInspectorHandler::FormatName(const wxString& formatStr, int n)
{
    wxString str(formatStr);
    wxString nStr;
    nStr << n;
    str.Replace(wxT("%NUM%"), nStr);

    return str;
}

// Add All Documents/All Projects menu items
void wxRichTextInspectorHandler::AddSearchAllOptions(wxRichTextInspectorPalettePanel* panel, wxMenu* menu)
{
    if (panel->GetAllowMultiProjectSearch())
    {
        menu->AppendRadioItem(wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT, _("Current Document"));
        menu->AppendRadioItem(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, _("All Documents"));
        menu->AppendRadioItem(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS, _("All Projects"));

        if (panel->GetSearchAllProjects())
        {
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT, false);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS, true);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, false);
        }
        else if (panel->GetSearchAllDocuments())
        {
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT, false);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS, false);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, true);
        }
        else
        {
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_SINGLE_DOCUMENT, true);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_PROJECTS, false);
            menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, false);
        }
    }
    else
    {
        menu->AppendCheckItem(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, _("All Documents"));

        menu->Check(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, panel->GetSearchAllDocuments());
        if (!panel->CanSearchAllDocuments())
            menu->Enable(wxID_RICHTEXT_INSPECTOR_PALETTE_ALL_DOCUMENTS, false);
    }
}

// Show a menu for the "..." button.
bool wxRichTextInspectorHandler::ShowMoreMenu(wxRichTextInspectorPalettePanel* panel, const wxString& type)
{
    wxMenu* menu = new wxMenu;

    AddSearchAllOptions(panel, menu);

    menu->AppendSeparator();
    menu->Append(wxID_RICHTEXT_INSPECTOR_PALETTE_HELP, _("Help"));
    panel->PopupMenu(menu);

    delete menu;

    return true;
}

wxRichTextInspectorDisabler::~wxRichTextInspectorDisabler()
{
#if 0
    if (wxWindow::FindFocus() != m_inspector->GetRichTextCtrl())
        m_inspector->GetListBox()->SetFocus();
#endif

    m_inspector->SetDisableSelection(false);
}

#endif
    // wxHAVE_RICHTEXT2

