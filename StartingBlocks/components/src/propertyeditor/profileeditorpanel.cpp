/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/profileeditorpanel.cpp
// Purpose:     A generic editor panel for a profile.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-12
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "wx/choicdlg.h"
#include "wx/propgrid/propgrid.h"
#include "propertyeditor/profileeditorpanel.h"
#include "propertyeditor/newprofiledialog.h"
#include "uiutils/textanddescriptiondialog.h"
#include "uiutils/multiplechoicedlg.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "richtextutils/richtextcontainer.h"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

////@begin XPM images
#include "../../include/propertyeditor/bitmaps/smallarrowup.xpm"
#include "../../include/propertyeditor/bitmaps/smallarrowdown.xpm"
#include "../../include/propertyeditor/bitmaps/smallarrowleft.xpm"
#include "../../include/propertyeditor/bitmaps/smallarrowright.xpm"
////@end XPM images

/*!
 * wxProfileEditorPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxProfileEditorPanel, wxPanel )

/*!
 * wxProfileEditorPanel event table definition
 */

BEGIN_EVENT_TABLE( wxProfileEditorPanel, wxPanel )

    EVT_PG_SELECTED( wxID_ANY, wxProfileEditorPanel::OnSelectProperty )
    EVT_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED( wxID_ANY, wxProfileEditorPanel::OnPropertyChanged )
    EVT_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED(wxID_ANY, wxProfileEditorPanel::OnPropertyGridChange)

    EVT_MENU( ID_PROFILEPANEL_ADD, wxProfileEditorPanel::OnProfilepanelAddClick )
    EVT_MENU( ID_PROFILEPANEL_DELETE, wxProfileEditorPanel::OnProfilepanelDeleteClick )
    EVT_MENU( ID_PROFILEPANEL_RENAME, wxProfileEditorPanel::OnProfilepanelRenameClick )
    EVT_MENU( ID_PROFILEPANEL_LOAD, wxProfileEditorPanel::OnProfilepanelLoadClick )
    EVT_MENU( ID_PROFILEPANEL_SAVE, wxProfileEditorPanel::OnProfilepanelSaveClick )
    EVT_MENU( ID_PROFILEPANEL_MOVE_UP, wxProfileEditorPanel::OnProfilepanelMoveUpClick )
    EVT_MENU( ID_PROFILEPANEL_MOVE_DOWN, wxProfileEditorPanel::OnProfilepanelMoveDownClick )

////@begin wxProfileEditorPanel event table entries
    EVT_LISTBOX( ID_PROFILEPANEL_LISTBOX, wxProfileEditorPanel::OnProfilepanelListboxSelected )
    EVT_UPDATE_UI( ID_PROFILEPANEL_LISTBOX, wxProfileEditorPanel::OnProfilepanelListboxUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_MENU, wxProfileEditorPanel::OnProfilepanelMenuClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_MENU, wxProfileEditorPanel::OnProfilepanelMenuUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_ADD, wxProfileEditorPanel::OnProfilepanelAddClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_ADD, wxProfileEditorPanel::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_PROFILEPANEL_RENAME, wxProfileEditorPanel::OnProfilepanelRenameClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_RENAME, wxProfileEditorPanel::OnProfilepanelRenameUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_DELETE, wxProfileEditorPanel::OnProfilepanelDeleteClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_DELETE, wxProfileEditorPanel::OnProfilepanelDeleteUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_LOAD, wxProfileEditorPanel::OnProfilepanelLoadClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_LOAD, wxProfileEditorPanel::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_PROFILEPANEL_SAVE, wxProfileEditorPanel::OnProfilepanelSaveClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_SAVE, wxProfileEditorPanel::OnProfilepanelSaveUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_MOVE_UP, wxProfileEditorPanel::OnProfilepanelMoveUpClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_MOVE_UP, wxProfileEditorPanel::OnProfilepanelMoveUpUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_MOVE_DOWN, wxProfileEditorPanel::OnProfilepanelMoveDownClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_MOVE_DOWN, wxProfileEditorPanel::OnProfilepanelMoveDownUpdate )
    EVT_TEXT( ID_PROFILEPANEL_PROPERTY_SEARCH, wxProfileEditorPanel::OnProfilepanelPropertySearchTextUpdated )
    EVT_TEXT_ENTER( ID_PROFILEPANEL_PROPERTY_SEARCH, wxProfileEditorPanel::OnProfilepanelPropertySearchEnter )
    EVT_BUTTON( ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS, wxProfileEditorPanel::OnProfilepanelPropertySearchPreviousClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS, wxProfileEditorPanel::OnProfilepanelPropertySearchPreviousUpdate )
    EVT_BUTTON( ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT, wxProfileEditorPanel::OnProfilepanelPropertySearchNextClick )
    EVT_UPDATE_UI( ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT, wxProfileEditorPanel::OnProfilepanelPropertySearchNextUpdate )
////@end wxProfileEditorPanel event table entries

END_EVENT_TABLE()


/*!
 * wxProfileEditorPanel constructors
 */

wxProfileEditorPanel::wxProfileEditorPanel()
{
    Init();
}

wxProfileEditorPanel::wxProfileEditorPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * joProfilePanel creator
 */

bool wxProfileEditorPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    style |= wxTAB_TRAVERSAL;

////@begin wxProfileEditorPanel creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxProfileEditorPanel creation
    return true;
}

/*!
 * wxProfileEditorPanel destructor
 */

wxProfileEditorPanel::~wxProfileEditorPanel()
{
////@begin wxProfileEditorPanel destruction
////@end wxProfileEditorPanel destruction
}

/*!
 * Member initialisation
 */

void wxProfileEditorPanel::Init()
{
    m_currentProfile = NULL;
    m_profiles = NULL;
    m_currentSearchIndex = -1;
    m_profileListHeight = 90;
    m_useBitmapMenuButton = false;

////@begin wxProfileEditorPanel member initialisation
    m_innerSizer = NULL;
    m_profileListBox = NULL;
    m_controlsSizer = NULL;
    m_menuCtrl = NULL;
    m_bitmapMenuCtrl = NULL;
    m_addCtrl = NULL;
    m_editCtrl = NULL;
    m_deleteCtrl = NULL;
    m_loadCtrl = NULL;
    m_saveCtrl = NULL;
    m_upDownSizer = NULL;
    m_configDescriptionCtrl = NULL;
    m_propertyEditor = NULL;
    m_propertyDescriptionCtrl = NULL;
    m_searchCtrl = NULL;
////@end wxProfileEditorPanel member initialisation
}

/*!
 * Control creation for joProfilePanel
 */

void wxProfileEditorPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxProfileEditorPanel content construction
    wxProfileEditorPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Profiles:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer5->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_profileListBoxStrings;
    m_profileListBox = new wxListBox( itemPanel1, ID_PROFILEPANEL_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, 80)), m_profileListBoxStrings, wxLB_SINGLE );
    m_profileListBox->SetHelpText(_("The available profiles."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_profileListBox->SetToolTip(_("The available profiles."));
    itemBoxSizer7->Add(m_profileListBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_controlsSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(m_controlsSizer, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_menuCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_MENU, _("&More"), wxDefaultPosition, wxDefaultSize, 0 );
    m_menuCtrl->SetHelpText(_("Shows further commands."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_menuCtrl->SetToolTip(_("Shows further commands."));
    m_controlsSizer->Add(m_menuCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_bitmapMenuCtrl = new wxBitmapButton( itemPanel1, ID_PROFILEPANEL_MENU, itemPanel1->GetBitmapResource(wxT("../../include/propertyeditor/bitmaps/ellipsis_16x16.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    m_bitmapMenuCtrl->SetHelpText(_("Shows further commands."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_bitmapMenuCtrl->SetToolTip(_("Shows further commands."));
    m_controlsSizer->Add(m_bitmapMenuCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_addCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    m_addCtrl->SetHelpText(_("Adds a new profile."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_addCtrl->SetToolTip(_("Adds a new profile."));
    m_controlsSizer->Add(m_addCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_editCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_RENAME, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    m_editCtrl->SetHelpText(_("Renames the selected item."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_editCtrl->SetToolTip(_("Renames the selected item."));
    m_controlsSizer->Add(m_editCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_deleteCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    m_deleteCtrl->SetHelpText(_("Deletes the selected item."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_deleteCtrl->SetToolTip(_("Deletes the selected item."));
    m_controlsSizer->Add(m_deleteCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_loadCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_LOAD, _("&Load"), wxDefaultPosition, wxDefaultSize, 0 );
    m_loadCtrl->SetHelpText(_("Imports profiles from a file."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_loadCtrl->SetToolTip(_("Imports profiles from a file."));
    m_controlsSizer->Add(m_loadCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_saveCtrl = new wxButton( itemPanel1, ID_PROFILEPANEL_SAVE, _("&Save"), wxDefaultPosition, wxDefaultSize, 0 );
    m_saveCtrl->SetHelpText(_("Saves profiles to a file."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_saveCtrl->SetToolTip(_("Saves profiles to a file."));
    m_controlsSizer->Add(m_saveCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_upDownSizer = new wxBoxSizer(wxHORIZONTAL);
    m_controlsSizer->Add(m_upDownSizer, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton17 = new wxBitmapButton( itemPanel1, ID_PROFILEPANEL_MOVE_UP, itemPanel1->GetBitmapResource(wxT("../../include/propertyeditor/bitmaps/smallarrowup.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton17->SetHelpText(_("Moves the selected item up."));
    if (wxProfileEditorPanel::ShowToolTips())
        itemBitmapButton17->SetToolTip(_("Moves the selected item up."));
    m_upDownSizer->Add(itemBitmapButton17, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton18 = new wxBitmapButton( itemPanel1, ID_PROFILEPANEL_MOVE_DOWN, itemPanel1->GetBitmapResource(wxT("../../include/propertyeditor/bitmaps/smallarrowdown.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton18->SetHelpText(_("Moves the selected item down."));
    if (wxProfileEditorPanel::ShowToolTips())
        itemBitmapButton18->SetToolTip(_("Moves the selected item down."));
    m_upDownSizer->Add(itemBitmapButton18, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_configDescriptionCtrl = new wxStaticText( itemPanel1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(m_configDescriptionCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_propertyEditor = new wxPropertyEditorCtrl( itemPanel1, ID_PROFILEPANEL_PROPCTRL, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, 114)), wxNO_BORDER|wxTAB_TRAVERSAL|wxPE_FLAT_CATEGORIES );
    m_innerSizer->Add(m_propertyEditor, 1, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_propertyDescriptionCtrl = new wxTextCtrl( itemPanel1, ID_PROFILEPANEL_PROPERTY_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, 31)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    if (wxProfileEditorPanel::ShowToolTips())
        m_propertyDescriptionCtrl->SetToolTip(_("Shows a description for the selected property."));
    m_innerSizer->Add(m_propertyDescriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer22, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_searchCtrl = new wxFixedSearchCtrl( itemPanel1, ID_PROFILEPANEL_PROPERTY_SEARCH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, -1)), wxTE_PROCESS_ENTER );
    m_searchCtrl->SetHelpText(_("Searches for a property."));
    if (wxProfileEditorPanel::ShowToolTips())
        m_searchCtrl->SetToolTip(_("Searches for a property."));
    itemBoxSizer22->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton24 = new wxBitmapButton( itemPanel1, ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS, itemPanel1->GetBitmapResource(wxT("../../include/propertyeditor/bitmaps/smallarrowleft.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton24->SetHelpText(_("Shows the previous search result."));
    if (wxProfileEditorPanel::ShowToolTips())
        itemBitmapButton24->SetToolTip(_("Shows the previous search result."));
    itemBoxSizer22->Add(itemBitmapButton24, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton25 = new wxBitmapButton( itemPanel1, ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT, itemPanel1->GetBitmapResource(wxT("../../include/propertyeditor/bitmaps/smallarrowright.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton25->SetHelpText(_("Shows the next search result."));
    if (wxProfileEditorPanel::ShowToolTips())
        itemBitmapButton25->SetToolTip(_("Shows the next search result."));
    itemBoxSizer22->Add(itemBitmapButton25, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end wxProfileEditorPanel content construction

    if (GetWindowStyle() & wxPROFILE_EDITOR_PANEL_NO_DESCRIPTION)
    {
        m_innerSizer->Show(m_configDescriptionCtrl, false);
    }

    //m_profileListBox->SetSize(m_profileListBox->GetSize().x, m_profileListHeight);

    int profileListHeight = HiDPI::Scale(wxSize(-1, m_profileListHeight), this).y;

    m_profileListBox->SetInitialSize(wxSize(m_profileListBox->GetSize().x, profileListHeight));
    
    if (GetWindowStyle() & wxPROFILE_EDITOR_PANEL_MENU_BUTTON)
    {
        if (GetUseBitmapMenuButton())
        {
            // On Mac, bitmap button doesn't work well, so
            // simulate it with text
#ifdef __WXMAC__
            m_controlsSizer->Detach(m_bitmapMenuCtrl);
            delete m_bitmapMenuCtrl;
            m_bitmapMenuCtrl = NULL;
            m_menuCtrl->SetLabel(wxT("..."));
#else
            m_controlsSizer->Detach(m_menuCtrl);
            delete m_menuCtrl;
            m_menuCtrl = NULL;
#endif
        }
        else
        {
            m_controlsSizer->Detach(m_bitmapMenuCtrl);
            delete m_bitmapMenuCtrl;
            m_bitmapMenuCtrl = NULL;
        }
        
        m_controlsSizer->Show(m_addCtrl, false);
        m_controlsSizer->Show(m_deleteCtrl, false);
        m_controlsSizer->Show(m_editCtrl, false);
        m_controlsSizer->Show(m_saveCtrl, false);
        m_controlsSizer->Show(m_loadCtrl, false);
        m_controlsSizer->Show(m_upDownSizer, false);
    }
    else
    {
        m_controlsSizer->Show(m_menuCtrl, false);
        m_controlsSizer->Show(m_bitmapMenuCtrl, false);
    }
}

// Sets the height of the profile listbox
void wxProfileEditorPanel::SetProfileListHeight(int height)
{
    m_profileListHeight = height;
    if (m_profileListBox)
    {
        int profileListHeight = HiDPI::Scale(wxSize(-1, m_profileListHeight), m_profileListBox).y;
        m_profileListBox->SetInitialSize(wxSize(m_profileListBox->GetSize().x, profileListHeight));
    }
}

/*!
 * Should we show tooltips?
 */

bool wxProfileEditorPanel::ShowToolTips()
{
    // TODO
    return true;
    //return wxGetApp().UsingTooltips();
}

/*!
 * Get bitmap resources
 */

static wxBitmap wxArtBitmapLeftRight(const wxString& name, wxWindow* win)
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

static wxBitmap wxArtBitmapUpDown(const wxString& name, wxWindow* win)
{
    if (HiDPI::GetHQArtwork())
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
    }
    else
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, wxSize(10,9)).GetBitmap(wxSize(10,9), win);
    }
}

static wxBitmap wxArtBitmap(const wxString& name, wxWindow* win)
{
    return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
}

#define ART_BITMAP(name) wxArtBitmap(name, this)
#define ART_BITMAP_UP_DOWN(name) wxArtBitmapUpDown(name, this)
#define ART_BITMAP_LEFT_RIGHT(name) wxArtBitmapLeftRight(name, this)

wxBitmap wxProfileEditorPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
//// *** @begin wxProfileEditorPanel bitmap retrieval
#if 0
#if wxCHECK_VERSION(3,0,0)
    wxBitmap bitmap;
    if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowup.xpm"))
    {
        bitmap = wxBitmapPack(wxART_MOVE_UP, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16, 16), this);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowdown.xpm"))
    {
        bitmap = wxBitmapPack(wxART_MOVE_DOWN, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16, 16), this);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowleft.xpm"))
    {
        bitmap = wxBitmapPack(wxART_LEFT_ARROW, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16, 16), this);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowright.xpm"))
    {
        bitmap = wxBitmapPack(wxART_RIGHT_ARROW, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16, 16), this);
    }
    if (bitmap.IsOk())
        return bitmap;
#endif
#endif
    wxBitmap bitmap;
    if (name == wxT("../../include/propertyeditor/bitmaps/ellipsis_16x16.png"))
    {
        bitmap = ART_BITMAP(wxART_RICHTEXT_ELLIPSIS_ICON);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowup.xpm"))
    {
        bitmap = ART_BITMAP_UP_DOWN(wxART_MOVE_UP);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowdown.xpm"))
    {
        bitmap = ART_BITMAP_UP_DOWN(wxART_MOVE_DOWN);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowleft.xpm"))
    {
        bitmap = ART_BITMAP_LEFT_RIGHT(wxART_LEFT_ARROW);
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowright.xpm"))
    {
        bitmap = ART_BITMAP_LEFT_RIGHT(wxART_RIGHT_ARROW);
    }
    if (bitmap.IsOk())
        return bitmap;

    wxUnusedVar(name);
    if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowup.xpm"))
    {
        wxBitmap bitmap(smallarrowup_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowdown.xpm"))
    {
        wxBitmap bitmap(smallarrowdown_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowleft.xpm"))
    {
        wxBitmap bitmap(smallarrowleft_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/propertyeditor/bitmaps/smallarrowright.xpm"))
    {
        wxBitmap bitmap(smallarrowright_xpm);
        return bitmap;
    }
    return wxNullBitmap;
//// *** @end wxProfileEditorPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxProfileEditorPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxProfileEditorPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxProfileEditorPanel icon retrieval
}

bool wxProfileEditorPanel::TransferDataToWindow()
{
    bool success = wxPanel::TransferDataToWindow();
    if (!m_initialPropertyName.IsEmpty())
    {
        SelectProperty(m_initialPropertyName);
        m_initialPropertyName = wxEmptyString;
    }
    return success;
}

bool wxProfileEditorPanel::TransferDataFromWindow()
{
    m_propertyEditor->SaveCurrentValue();

    return wxPanel::TransferDataFromWindow();
}

bool wxProfileEditorPanel::ShowProfile(wxProfileDocument* profile, bool setFocus, bool isReadOnly)
{
    m_propertyEditor->SaveCurrentValue();
    m_propertyDescriptionCtrl->SetValue(wxEmptyString);
    m_propertyEditor->SetReadOnly(isReadOnly);

    if (profile)
    {
        if (m_profiles)
        {
            m_currentProfile = profile;

            // Updates the choices for certain properties
            m_profiles->UpdateOptions(profile);

            m_currentProfile->GetData().SetProfiles(m_profiles);
            m_propertyEditor->ShowData(& m_currentProfile->GetData());
            m_propertyDescriptionCtrl->SetLabel(m_currentProfile->GetDescription());
            //m_propertyDescriptionCtrl->SetValue(m_currentProfile->GetNotes());
            if (setFocus)
                m_searchCtrl->SetFocus();
        }
    }
    else
    {
        m_currentProfile = NULL;
        m_propertyEditor->ShowData(NULL);
        m_propertyDescriptionCtrl->SetLabel(wxEmptyString);
        m_propertyDescriptionCtrl->SetValue(wxEmptyString);
    }

    return true;
}

bool wxProfileEditorPanel::ShowProfile(int i, bool setFocus)
{
    m_propertyEditor->SaveCurrentValue();
    m_propertyDescriptionCtrl->SetValue(wxEmptyString);

    if (i != -1)
    {
        if (m_profiles)
        {
            ShowProfile(m_profiles->GetProfile(i), setFocus);
        }
    }
    else
    {
        m_currentProfile = NULL;
        m_propertyEditor->ShowData(NULL);
    }

    return true;
}

// Refresh the current profile, e.g. if something changed on another panel
void wxProfileEditorPanel::RefreshPanel()
{
    if (m_currentProfile)
    {
        TransferDataFromWindow();

        PopulateList(NULL);
        ShowProfile(m_currentProfile, false);
    }
    else
    {
        ShowProfile((wxProfileDocument*) NULL, false);
    }
}

// Get text for the listbox
wxString wxProfileEditorPanel::GetProfileNameForListBox(int profileIdx)
{
    return m_profiles->GetProfile(profileIdx)->GetName();
}

void wxProfileEditorPanel::PopulateList(wxProfileDocument* initialProfile)
{
    int oldSel = m_profileListBox->GetSelection();
    m_profileListBox->Clear();
    int sel = -1;
    if (m_profiles)
    {
        size_t i;
        for (i = 0; i < m_profiles->GetCount(); i++)
        {
            wxString name = GetProfileNameForListBox(i);
            m_profileListBox->Append(name);

            if (initialProfile == m_profiles->GetProfile(i))
            {
                sel = i;
            }
        }
    }

    if (sel == -1 && oldSel != -1 && oldSel < (int) m_profileListBox->GetCount())
        sel = oldSel;

    if (sel != -1)
    {
        m_profileListBox->SetSelection(sel);
        ShowProfile(sel, false);
    }
}

// Initialise the panel with the given profiles
void wxProfileEditorPanel::InitPanel(wxProfileDocuments* profiles, wxProfileDocument* initialProfile, const wxString& propName)
{
    SetProfileDocuments(profiles);

    PopulateList(initialProfile);

    if (!initialProfile && m_profiles && m_profiles->GetCount() > 0)
    {
        m_profileListBox->SetSelection(0);
        ShowProfile((int) 0, false);
    }
    else if (!m_profiles)
        ShowProfile((wxProfileDocument*) NULL, false);

    m_initialPropertyName = propName;
#if 0
    if (!propName.IsEmpty())
        SelectProperty(propName);
#endif
}

/// Intercept property selection event.
void wxProfileEditorPanel::OnSelectProperty(wxPropertyGridEvent& event)
{
    int sel = m_profileListBox->GetSelection();
    if (sel != -1)
    {
        wxProfileDocument* profile = m_profiles->GetProfile(sel);
        if (profile)
        {
            wxPGProperty* id = event.GetProperty();
            if (id)
            {
                wxString name = m_propertyEditor->GetAttributeEditorGrid()->GetPropertyName(id);
                wbProperty* prop = profile->GetData().GetProperties().FindPropertyByDisplayName(name);
                if (prop && !prop->GetDescription().IsEmpty())
                    m_propertyDescriptionCtrl->SetValue(wxGetTranslation(prop->GetDescription()));
                else
                    m_propertyDescriptionCtrl->SetValue(wxEmptyString);
            }
        }
    }
}

void wxProfileEditorPanel::OnPropertyChanged(wxPropertyEditorCtrlEvent& event)
{
    int sel = m_profileListBox->GetSelection();
    if (sel != -1)
    {
        wxProfileDocument* profile = m_profiles->GetProfile(sel);
        if (profile)
        {
            wbProperty* prop = event.GetProperty();

            size_t i;
            for (i = 0; i < profile->GetData().GetProperties().GetCount(); i++)
            {
                wbProperty* p = profile->GetData().GetProperties().GetProperty(i);
                if (prop->GetName() != p->GetName())
                {
                    // Check if any choices need to be updated. Pass both the active properties
                    // being edited, and the original properties for the object not all of which
                    // may be edited but which may be important in determining choices.
                    wxArrayString choices;
                    if (m_profiles->ProvidePropertyChoices(profile, p->GetName(), choices))
                    {
                        p->SetChoices(choices);
                        wxPGProperty* id = m_propertyEditor->GetAttributeEditorGrid()->GetPropertyByName(p->GetDisplayName());
                        if (id)
                        {
                            wxString value = id->GetValueAsString();
                            id->SetChoices(choices);
                            // Reset it back because we don't want SetChoices to reinitialise the value.
                            id->SetValueFromString(value);
                        }
                    }
                }
            }
        }
    }
}

void wxProfileEditorPanel::OnPropertyGridChange(wxPropertyEditorCtrlEvent& event)
{
#if 0
    const wxString& name = event.GetPropertyName();
    if (name == _("Style sheet") && m_currentProfile)
    {
        wxString profileName = m_currentProfile->GetName();
        joProjectPropertiesDialog::Get()->AddEditedProfile(profileName);
    }
#endif

    event.Skip();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_ADD
 */

void wxProfileEditorPanel::OnProfilepanelAddClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    wxArrayString availableProfiles;
    //availableProfiles.Add(_("(default)"));
    size_t i;
    for (i = 0; i < m_profiles->GetCount(); i++)
        availableProfiles.Add(m_profiles->GetProfile(i)->GetName());

    wxArrayString formats;
    m_profiles->GetProfileVariantNames(formats);
    
    wxNewProfileData data;
    data.SetFormats(formats);
    data.SetBaseOnChoices(availableProfiles);
    wxNewProfileDialog dialog;
    dialog.Create(data, wxGetTopLevelParent(this), wxID_ANY, _("New Profile"));
    if (dialog.ShowModal() == wxID_OK)
    {
        data = dialog.GetData();
        wxString ans = data.GetNameText();
        wxString baseOn = data.GetBaseOnSelection();
        wxString formatName = data.GetFormatSelection();
        wxString description = data.GetDescriptionText();
        wxProfileDocument* c = m_profiles->FindProfile(ans);
        if (c)
        {
            wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxICON_EXCLAMATION|wxOK, wxGetTopLevelParent(this));
            return;
        }

        BeforeOperation();

        wxProfileDocument profile(ans, description);
        m_profiles->CreateProfileProperties(& profile);

        if (data.GetUseExisting() && !baseOn.IsEmpty())
        {
            c = m_profiles->FindProfile(baseOn);
            if (c)
            {
                profile = (*c);
                profile.SetName(ans);
                if (!description.IsEmpty())
                    profile.SetDescription(description);
            }
        }
        else if (data.GetUseFormat() && !formatName.IsEmpty())
        {
            m_profiles->ApplyInitialProfileProperties(& profile, formatName);

            profile.SetName(ans);

            if (!description.IsEmpty())
                profile.SetDescription(description);
        }
        else
        {
            profile.SetName(ans);

            if (!description.IsEmpty())
                profile.SetDescription(description);
        }
        
        m_profiles->Add(profile);
        m_profileListBox->Append(ans);

        m_profileListBox->SetSelection(m_profiles->GetCount()-1);
        ShowProfile(m_profiles->GetProfile(m_profiles->GetCount()-1));
        m_profiles->ModifyProfile(m_profiles->GetProfile(m_profiles->GetCount()-1));
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_DELETE
 */

void wxProfileEditorPanel::OnProfilepanelDeleteClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    int sel = m_profileListBox->GetSelection();
    if (sel != -1)
    {
        wxString name = m_profiles->GetProfile(sel)->GetName();
        int ans = wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()),
            wxTheApp->GetAppName(), wxICON_QUESTION|wxYES_NO, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            BeforeOperation();

            ShowProfile(-1);

            m_profileListBox->Delete(sel);
            m_profiles->Delete(sel);
            if (m_profiles->GetCount() > 0)
            {
                m_profileListBox->SetSelection(0);
                ShowProfile(0);
            }

            m_profiles->ModifyProfile(NULL);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_DELETE
 */

void wxProfileEditorPanel::OnProfilepanelDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles && m_profileListBox->GetSelection() != -1 && m_profileListBox->GetCount() > 1 && m_propertyEditor && !m_propertyEditor->IsReadOnly());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_RENAME
 */

void wxProfileEditorPanel::OnProfilepanelRenameClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    int sel = m_profileListBox->GetSelection();
    if (sel != -1)
    {
        wxString name = m_profiles->GetProfile(sel)->GetName();
        wxString originalDescr = m_profiles->GetProfile(sel)->GetDescription();

        wxTextAndDescriptionData data;
        data.SetNameLabel(_("Profile name:"));
        data.SetNameText(name);
        data.SetDescriptionText(originalDescr);

        wxTextAndDescriptionDialog dialog(data, wxGetTopLevelParent(this), wxID_ANY, _("Profile Properties"));
        if (dialog.ShowModal() == wxID_OK && !dialog.GetData().GetNameText().IsEmpty())
        {
            wxString ans = dialog.GetData().GetNameText();
            wxString description = dialog.GetData().GetDescriptionText();
            bool calledBeforeOperation = false;
            
            if (ans != name)
            {
                wxProfileDocument* c = m_profiles->FindProfile(ans);
                if (c)
                {
                    wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxICON_EXCLAMATION|wxOK, wxGetTopLevelParent(this));
                    return;
                }
                else
                {
                    BeforeOperation();
                    calledBeforeOperation = true;

                    m_profileListBox->SetString(sel, ans);
                    m_profiles->GetProfile(sel)->SetName(ans);
                    m_profiles->ModifyProfile(m_profiles->GetProfile(sel));
                }
            }
            if (description != originalDescr)
            {
                if (!calledBeforeOperation)
                    BeforeOperation();

                m_profiles->GetProfile(sel)->SetDescription(description);
                m_profiles->ModifyProfile(m_profiles->GetProfile(sel));
                m_propertyDescriptionCtrl->SetLabel(description);
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_RENAME
 */

void wxProfileEditorPanel::OnProfilepanelRenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles && m_profileListBox->GetSelection() != -1 && m_propertyEditor && !m_propertyEditor->IsReadOnly());
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CONFIGURATIONPANEL_LISTBOX
 */

void wxProfileEditorPanel::OnProfilepanelListboxSelected( wxCommandEvent& event )
{
    ShowProfile(event.GetSelection(), true);
    DoSearch();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_SAVE
 */

void wxProfileEditorPanel::OnProfilepanelSaveClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    wxArrayString choices;
    size_t i;
    for (i = 0; i < m_profiles->GetCount(); i++)
    {
        wxProfileDocument* profile = m_profiles->GetProfile(i);
        choices.Add(profile->GetName());
    }
    
    wxArrayInt selections;

    bool success = false;

    {
        wxMultipleChoiceDialog multiChoice(wxGetTopLevelParent(this), _("Profiles you wish to save:"),
            _("Save Profiles"), choices);
        
        multiChoice.SelectAll();
        success = (multiChoice.ShowModal() == wxID_OK && multiChoice.GetSelections().GetCount() > 0);
        if (success)
            selections = multiChoice.GetSelections();
    }

    if (success)
    {
        wxString defaultDir; // = wxGetApp().GetSettings().GetTemplatesFolder();
        wxString defaultFilename;
        wxString wildcard(_("Profiles (*.profiles)|*.profiles"));
        wxFileDialog fileDialog(wxGetTopLevelParent(this), _("Choose a profiles file"),
            defaultDir, defaultFilename, wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        if (fileDialog.ShowModal() == wxID_OK)
        {
            wxString path = fileDialog.GetPath();
            wxString ext = FileUtilities::GetExtension(path);
            if (ext.IsEmpty())
                path += wxT(".profiles");

            wxProfileDocuments profiles;
            for (i = 0; i < selections.GetCount(); i++)
            {
                int j = selections[i];
                wxProfileDocument* profile = m_profiles->GetProfile(j);
                profiles.Add(* profile);
            }

            if (!profiles.Save(path))
            {
                wxMessageBox(_("Sorry, there was a problem saving this file."), wxTheApp->GetAppName(), wxICON_EXCLAMATION|wxOK, wxGetTopLevelParent(this));
            }
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_LOAD
 */

void wxProfileEditorPanel::OnProfilepanelLoadClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    wxString defaultDir; // = wxGetApp().GetSettings().GetTemplatesFolder();
    wxString defaultFilename;
    wxString wildcard(_("Profiles (*.profiles)|*.profiles"));
    wxFileDialog fileDialog(wxGetTopLevelParent(this), _("Choose a profiles file"),
        defaultDir, defaultFilename, wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    if (fileDialog.ShowModal() == wxID_OK)
    {
        wxString path = fileDialog.GetPath();
        wxProfileDocuments profiles;
        if (!profiles.Load(path))
        {
            wxMessageBox(_("Sorry, could not open file."), wxTheApp->GetAppName(), wxICON_EXCLAMATION|wxOK, wxGetTopLevelParent(this));
            return;
        }

        BeforeOperation();

        int currentProfileSel = m_profileListBox->GetSelection();

        ShowProfile((wxProfileDocument*) NULL);
        size_t i;
        for (i = 0; i < profiles.GetCount(); i++)
        {
            wxProfileDocument* profile = m_profiles->FindProfile(profiles.GetProfile(i)->GetName());
            if (profile)
                * profile = * profiles.GetProfile(i);
            else
                m_profiles->Add(* profiles.GetProfile(i));
        }
        PopulateList();

        if (m_profiles->GetCount() > 0)
        {
            int sel = currentProfileSel;
            if (sel == -1 || sel >= (int) m_profiles->GetCount())
                sel = 0;

            m_profileListBox->SetSelection(sel);
            ShowProfile(m_profiles->GetProfile(sel));
            m_profiles->ModifyProfile(m_profiles->GetProfile(sel));
        }
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_ADD
 */

void wxProfileEditorPanel::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles && m_propertyEditor && !m_propertyEditor->IsReadOnly());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_MOVE_DOWN
 */

void wxProfileEditorPanel::OnProfilepanelMoveDownClick( wxCommandEvent& WXUNUSED(event) )
{
    int sel = m_profileListBox->GetSelection();
    if (sel != -1 && sel < (int) (m_profileListBox->GetCount()-1))
    {
        ShowProfile(-1);
        
        BeforeOperation();

        wxProfileDocument savedProfile = (*m_profiles->GetProfile(sel+1));
        (*m_profiles->GetProfile(sel+1)) = (*m_profiles->GetProfile(sel));
        (*m_profiles->GetProfile(sel)) = savedProfile;
        PopulateList();
        
        ShowProfile(sel+1);
        m_profileListBox->SetSelection(sel+1);
        m_profiles->ModifyProfile(NULL);
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_MOVE_DOWN
 */

void wxProfileEditorPanel::OnProfilepanelMoveDownUpdate( wxUpdateUIEvent& event )
{
    int sel = m_profileListBox->GetSelection();
    event.Enable(m_profiles && m_propertyEditor && !m_propertyEditor->IsReadOnly() && sel != -1 && sel < ((int) m_profileListBox->GetCount()-1));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_MOVE_UP
 */

void wxProfileEditorPanel::OnProfilepanelMoveUpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_profiles)
        return;

    int sel = m_profileListBox->GetSelection();
    if (sel != -1 && sel > 0)
    {
        ShowProfile(-1);

        BeforeOperation();
        
        wxProfileDocument savedProfile = (*m_profiles->GetProfile(sel-1));
        (*m_profiles->GetProfile(sel-1)) = (*m_profiles->GetProfile(sel));
        (*m_profiles->GetProfile(sel)) = savedProfile;
        PopulateList();
        
        ShowProfile(sel-1);
        m_profileListBox->SetSelection(sel-1);
        m_profiles->ModifyProfile(NULL);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_MOVE_UP
 */

void wxProfileEditorPanel::OnProfilepanelMoveUpUpdate( wxUpdateUIEvent& event )
{
    int sel = m_profileListBox->GetSelection();
    event.Enable(m_profiles && m_propertyEditor && !m_propertyEditor->IsReadOnly() && sel != -1 && sel > 0);
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchTextUpdated( wxCommandEvent& event )
{
    DoSearch();
}


/*!
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchEnter( wxCommandEvent& event )
{
    m_propertyEditor->SetFocus();
}

/// Do search
void wxProfileEditorPanel::DoSearch()
{
    if (!m_profiles)
        return;

    m_searchResults.Clear();
    m_currentSearchIndex = -1;
    wxString text = m_searchCtrl->GetValue().Lower();
    if (!text.IsEmpty() && m_currentProfile)
    {
        size_t i;
        for (i = 0; i < m_currentProfile->GetData().GetProperties().GetCount(); i++)
        {
            wbProperty* prop = m_currentProfile->GetData().GetProperties().GetNth(i);
            wxString name = prop->GetName().Lower();
            wxString translatedName = prop->GetTranslatedName().Lower();
            if (translatedName.Find(text) != -1 || DataUtilities::MatchesWild(translatedName, text))
            {
                m_searchResults.Add(prop->GetTranslatedName());
            }
        }
    }
    if (m_searchResults.GetCount() > 0)
    {
        m_currentSearchIndex = 0;
        SelectProperty(m_searchResults[0]);
    }
}
    
/// Select the given property
void wxProfileEditorPanel::SelectProperty(const wxString& propertyName, bool setFocus)
{
    m_propertyEditor->SetSelection(propertyName, setFocus);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH_PREVIOUS
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchPreviousClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_profiles && m_currentProfile && m_currentSearchIndex > 0)
    {
        m_currentSearchIndex --;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH_PREVIOUS
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchPreviousUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles && m_currentProfile && m_currentSearchIndex > 0);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH_NEXT
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchNextClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_profiles && m_currentProfile && m_currentSearchIndex < int(m_searchResults.GetCount()-1))
    {
        m_currentSearchIndex ++;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_PROPERTY_SEARCH_NEXT
 */

void wxProfileEditorPanel::OnProfilepanelPropertySearchNextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles && m_currentProfile && m_currentSearchIndex < int(m_searchResults.GetCount()-1));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_MENU
 */

void wxProfileEditorPanel::OnProfilepanelMenuClick( wxCommandEvent& event )
{
    wxMenu* menu = new wxMenu;
    menu->Append(ID_PROFILEPANEL_ADD, wxT("&Add"));
    menu->Append(ID_PROFILEPANEL_RENAME, wxT("&Edit"));
    menu->Append(ID_PROFILEPANEL_DELETE, wxT("&Delete"));
    menu->AppendSeparator();
    menu->Append(ID_PROFILEPANEL_LOAD, wxT("&Load"));
    menu->Append(ID_PROFILEPANEL_SAVE, wxT("&Save"));
    menu->AppendSeparator();
    menu->Append(ID_PROFILEPANEL_MOVE_UP, wxT("Move &Up"));
    menu->Append(ID_PROFILEPANEL_MOVE_DOWN, wxT("Move D&own"));
    
    AddCustomMenuCommands(menu);

    PopupMenu(menu);
    delete menu;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_MENU
 */

void wxProfileEditorPanel::OnProfilepanelMenuUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles != NULL);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_SAVE
 */

void wxProfileEditorPanel::OnProfilepanelSaveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles != NULL);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_LISTBOX
 */

void wxProfileEditorPanel::OnProfilepanelListboxUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_profiles != NULL);
}

