/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetmanagerpanel.cpp
// Purpose:     Find preset management
// Author:      Julian Smart
// Modified by: 
// Created:     12/17/17 20:30:04
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#if wxHAVE_RICHTEXT2

#include "richtextutils/richtextadvancedfindpresetmanagerpanel.h"
#include "richtextutils/richtextadvancedfindpresetdialog.h"
#include "richtextutils/richtextadvancedfindexceptiondialog.h"
#include "wx/choicdlg.h"
#include "uiutils/multiplechoicedlg.h"
#include "uiutils/uiutils.h"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

////@begin XPM images
#include "../../include/richtextutils/bitmaps/add.xpm"
#include "../../include/richtextutils/bitmaps/delete.xpm"
#include "../../include/richtextutils/bitmaps/rename16x16.xpm"
#include "../../include/richtextutils/bitmaps/open16x16.xpm"
#include "../../include/richtextutils/bitmaps/save16x16.xpm"
#include "../../include/richtextutils/bitmaps/smallarrowup.xpm"
#include "../../include/richtextutils/bitmaps/smallarrowdown.xpm"
////@end XPM images

wxRichTextAdvancedFindPresetManagerListBox::wxRichTextAdvancedFindPresetManagerListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
    wxRichTextAdvancedFindPresetListBox(parent, id, pos, size, style)
{
    m_presets = NULL;
}

wxRichTextAdvancedFindPresetManagerExceptionListBox::wxRichTextAdvancedFindPresetManagerExceptionListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style):
    wxRichTextAdvancedFindExceptionListBox(parent, id, pos, size, style)
{
    m_presets = NULL;
}

/*
 * wxRichTextAdvancedFindPresetManagerPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetManagerPanel, wxPanel )

/*
 * wxRichTextAdvancedFindPresetManagerPanel event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedFindPresetManagerPanel, wxPanel )

////@begin wxRichTextAdvancedFindPresetManagerPanel event table entries
    EVT_LISTBOX( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_LIBRARIES, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsLibrariesSelected )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnUpdateAddPresets )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelRenamePresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelRenamePresetsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelLoadPresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnUpdateLoadPresets )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSavePresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSavePresetsUpdate )
    EVT_LISTBOX( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsSelected )
    EVT_LISTBOX_DCLICK( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsDoubleClicked )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditPresetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditPresetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortPresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortPresetsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearPresetsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearPresetsUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelUpPresetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelUpPresetUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDownPresetClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDownPresetUpdate )
    EVT_LISTBOX( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelExceptionsSelected )
    EVT_LISTBOX_DCLICK( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelExceptionsDoubleClicked )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddExceptionClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddExceptionUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditExceptionClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditExceptionUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortExceptionClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortExceptionUpdate )
    EVT_BUTTON( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearExceptionsClick )
    EVT_UPDATE_UI( ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS, wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearExceptionsUpdate )
////@end wxRichTextAdvancedFindPresetManagerPanel event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextAdvancedFindPresetManagerPanel::sm_uiCustomization = NULL;

wxString wxRichTextAdvancedFindPresetManagerPanel::sm_initialLibrary;
bool wxRichTextAdvancedFindPresetManagerPanel::sm_initialShowExceptions = false;

/*
 * wxRichTextAdvancedFindPresetManagerPanel constructors
 */

wxRichTextAdvancedFindPresetManagerPanel::wxRichTextAdvancedFindPresetManagerPanel()
{
    Init();
}

wxRichTextAdvancedFindPresetManagerPanel::wxRichTextAdvancedFindPresetManagerPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxRichTextAdvancedFindPresetManagerPanel creator
 */

bool wxRichTextAdvancedFindPresetManagerPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedFindPresetManagerPanel creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedFindPresetManagerPanel creation
    return true;
}

/*
 * wxRichTextAdvancedFindPresetManagerPanel destructor
 */

wxRichTextAdvancedFindPresetManagerPanel::~wxRichTextAdvancedFindPresetManagerPanel()
{
////@begin wxRichTextAdvancedFindPresetManagerPanel destruction
////@end wxRichTextAdvancedFindPresetManagerPanel destruction
}

/*
 * Member initialisation
 */

void wxRichTextAdvancedFindPresetManagerPanel::Init()
{
    m_source = NULL;
    m_presets = NULL;
    m_readOnly = false;
    m_edited = false;
    m_disableUpdates = false;
    m_currentLibrary = -1;
    m_selectionMode = false;

////@begin wxRichTextAdvancedFindPresetManagerPanel member initialisation
    m_presetsLibraryListBox = NULL;
    m_notebook = NULL;
    m_presetsCtrl = NULL;
    m_exceptionsCtrl = NULL;
////@end wxRichTextAdvancedFindPresetManagerPanel member initialisation
}

/*
 * Control creation for wxRichTextAdvancedFindPresetManagerPanel
 */

void wxRichTextAdvancedFindPresetManagerPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextAdvancedFindPresetManagerPanel content construction
    wxRichTextAdvancedFindPresetManagerPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Preset libraries:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_presetsLibraryListBoxStrings;
    m_presetsLibraryListBox = new wxListBox( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_LIBRARIES, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(173, 50)), m_presetsLibraryListBoxStrings, wxLB_SINGLE );
    itemBoxSizer5->Add(m_presetsLibraryListBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer8, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton9 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/add.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton9->SetHelpText(_("Adds a preset library."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton9->SetToolTip(_("Adds a preset library."));
    itemBoxSizer8->Add(itemBitmapButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton10 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/delete.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton10->SetHelpText(_("Deletes a preset library."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton10->SetToolTip(_("Deletes a preset library."));
    itemBoxSizer8->Add(itemBitmapButton10, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer8->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton12 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/rename16x16.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton12->SetHelpText(_("Renames a preset library."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton12->SetToolTip(_("Renames a preset library."));
    itemBoxSizer8->Add(itemBitmapButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer8->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton14 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/open16x16.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton14->SetHelpText(_("Imports a preset library from a file."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton14->SetToolTip(_("Imports a preset library from a file."));
    itemBoxSizer8->Add(itemBitmapButton14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton15 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/save16x16.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton15->SetHelpText(_("Saves preset library to a file."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton15->SetToolTip(_("Saves preset library to a file."));
    itemBoxSizer8->Add(itemBitmapButton15, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

#if defined(__NONE__)
    itemBoxSizer7->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

#endif

#if defined(__NONE__)
    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer17, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton18 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_UP, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowup.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton18->SetHelpText(_("Moves the selected library up."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton18->SetToolTip(_("Moves the selected library up."));
    itemBoxSizer17->Add(itemBitmapButton18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton19 = new wxBitmapButton( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_DOWN, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowdown.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton19->SetHelpText(_("Moves the selected library down."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton19->SetToolTip(_("Moves the selected library down."));
    itemBoxSizer17->Add(itemBitmapButton19, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

#endif

    m_notebook = new wxNotebook( itemPanel1, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel21 = new wxPanel( m_notebook, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel21->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemPanel21->SetSizer(itemBoxSizer22);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer23, 1, wxGROW, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);
    m_presetsCtrl = new wxRichTextAdvancedFindPresetManagerListBox( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS, wxDefaultPosition, wxDLG_UNIT(itemPanel21, wxSize(180, 100)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer23->Add(m_presetsCtrl, 1, wxGROW|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer25, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);
    wxButton* itemButton26 = new wxButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Adds a new item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton26->SetToolTip(_("Adds a new item."));
    itemBoxSizer25->Add(itemButton26, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxButton* itemButton27 = new wxButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton27->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer25->Add(itemButton27, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxButton* itemButton28 = new wxButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton28->SetHelpText(_("Edits the selected item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton28->SetToolTip(_("Edits the selected item."));
    itemBoxSizer25->Add(itemButton28, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    itemBoxSizer25->Add(wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel21, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxRIGHT, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxButton* itemButton32 = new wxButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS, _("&Sort"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Sorts the items."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton32->SetToolTip(_("Sorts the items."));
    itemBoxSizer25->Add(itemButton32, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxButton* itemButton5 = new wxButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetHelpText(_("Deletes all items."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton5->SetToolTip(_("Deletes all items."));
    itemBoxSizer25->Add(itemButton5, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer25->Add(itemBoxSizer1, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);
    wxBitmapButton* itemBitmapButton2 = new wxBitmapButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowup.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton2->SetHelpText(_("Moves the selected item up."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton2->SetToolTip(_("Moves the selected item up."));
    itemBoxSizer1->Add(itemBitmapButton2, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    wxBitmapButton* itemBitmapButton3 = new wxBitmapButton( itemPanel21, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET, itemPanel1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowdown.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton3->SetHelpText(_("Moves the selected item down."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemBitmapButton3->SetToolTip(_("Moves the selected item down."));
    itemBoxSizer1->Add(itemBitmapButton3, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel21, wxSize(3, -1)).x);

    m_notebook->AddPage(itemPanel21, _("Presets"));

    wxPanel* itemPanel33 = new wxPanel( m_notebook, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel33->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxVERTICAL);
    itemPanel33->SetSizer(itemBoxSizer34);

    wxBoxSizer* itemBoxSizer35 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer34->Add(itemBoxSizer35, 1, wxGROW, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);
    m_exceptionsCtrl = new wxRichTextAdvancedFindPresetManagerExceptionListBox( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS, wxDefaultPosition, wxDLG_UNIT(itemPanel33, wxSize(180, 100)), UIUtilities::GetControlBorderStyle() );
    itemBoxSizer35->Add(m_exceptionsCtrl, 1, wxGROW|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer37 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer35->Add(itemBoxSizer37, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);
    wxButton* itemButton38 = new wxButton( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton38->SetHelpText(_("Adds a new item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton38->SetToolTip(_("Adds a new item."));
    itemBoxSizer37->Add(itemButton38, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    wxButton* itemButton39 = new wxButton( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton39->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton39->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer37->Add(itemButton39, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    wxButton* itemButton40 = new wxButton( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton40->SetHelpText(_("Edits the selected item."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton40->SetToolTip(_("Edits the selected item."));
    itemBoxSizer37->Add(itemButton40, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    itemBoxSizer37->Add(wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel33, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxRIGHT, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    wxButton* itemButton42 = new wxButton( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION, _("&Sort"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton42->SetHelpText(_("Sorts the items."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton42->SetToolTip(_("Sorts the items."));
    itemBoxSizer37->Add(itemButton42, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    wxButton* itemButton43 = new wxButton( itemPanel33, ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton43->SetHelpText(_("Deletes all items."));
    if (wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips())
        itemButton43->SetToolTip(_("Deletes all items."));
    itemBoxSizer37->Add(itemButton43, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel33, wxSize(3, -1)).x);

    m_notebook->AddPage(itemPanel33, _("Exceptions"));

    itemBoxSizer3->Add(m_notebook, 1, wxGROW|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end wxRichTextAdvancedFindPresetManagerPanel content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedFindPresetManagerPanel::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

// Fills the libraries listbox
void wxRichTextAdvancedFindPresetManagerPanel::FillLibraries(wxRichTextAdvancedFindPresets* libraryToSelect)
{
    m_disableUpdates = true;

    m_presets = m_source->FillLibraries(m_presetsLibraryListBox, libraryToSelect);

    if (!sm_initialLibrary.IsEmpty())
    {
        int idx = m_presetsLibraryListBox->FindString(sm_initialLibrary);
        if (idx != -1)
        {
            m_presetsLibraryListBox->SetSelection(idx);
            m_presets = FindLibrary(idx);
        }
        sm_initialLibrary = wxEmptyString;
    }

    FillPresets();
    FillExceptions();

    if (sm_initialShowExceptions)
    {
        m_notebook->SetSelection(1);
        sm_initialShowExceptions = false;
    }

    m_disableUpdates = false;
}    

// Fills the presets listbox
void wxRichTextAdvancedFindPresetManagerPanel::FillPresets()
{
    m_disableUpdates = true;
    
    m_presetsCtrl->SetPresets(m_presets);
    m_presetsCtrl->UpdateView();

    m_disableUpdates = false;
}

// Fills the exceptions listbox
void wxRichTextAdvancedFindPresetManagerPanel::FillExceptions()
{
    m_disableUpdates = true;
    
    m_exceptionsCtrl->SetPresets(m_presets);
    m_exceptionsCtrl->UpdateView();

    m_disableUpdates = false;
}

// Find the collection and library indices for the given overall library number
bool wxRichTextAdvancedFindPresetManagerPanel::GetCollectionAndLibrary(int overallLibrary, int& collection, int& library) const
{
    if (!m_source)
        return false;

    return m_source->GetCollectionAndLibrary(overallLibrary, collection, library);
}    

// Find the overall listbox index for the given collection and library indices
int wxRichTextAdvancedFindPresetManagerPanel::GetOverallLibraryIdx(int collection, int library) const
{
    if (!m_source)
        return false;

    return m_source->GetOverallLibraryIdx(collection, library);
}

// Find the library for the given selection
wxRichTextAdvancedFindPresets* wxRichTextAdvancedFindPresetManagerPanel::FindLibrary(int overallLibrary) const
{
    if (!m_source)
        return NULL;

    return m_source->FindLibrary(overallLibrary);
}   

// Mark the current library as modified, via the source object
void wxRichTextAdvancedFindPresetManagerPanel::MarkLibraryModified()
{
    if (GetSource())
    {
        int sel = m_presetsLibraryListBox->GetSelection();
        if (sel != wxNOT_FOUND)
        {
            int collection, library;
            if (GetSource()->GetCollectionAndLibrary(sel, collection, library))
            {
                GetSource()->LibraryModified(collection, library);
            }
        }
    }
}

bool wxRichTextAdvancedFindPresetManagerPanel::IsSelectedCollectionReadOnly() const
{
    int sel = m_presetsLibraryListBox->GetSelection();
    if (sel != wxNOT_FOUND)
    {
        int collection, library;
        if (GetSource()->GetCollectionAndLibrary(sel, collection, library) && GetSource()->IsReadOnly(collection))
            return true;
        return false;
    }
    else
        return true;
}

// Data transfer
bool wxRichTextAdvancedFindPresetManagerPanel::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();
    
    FillLibraries();
    
    return true;
}

bool wxRichTextAdvancedFindPresetManagerPanel::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();
    
    return true;
}

// Get the selected preset, if any
wxRichTextAdvancedFindPreset* wxRichTextAdvancedFindPresetManagerPanel::GetSelectedPreset() const
{
    if (m_presets && m_presetsCtrl->GetSelection() != wxNOT_FOUND)
        return & m_presets->GetPresets()[m_presetsCtrl->GetSelection()];
    else
        return NULL;
}
    
/*
 * Get bitmap resources
 */

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this)

wxBitmap wxRichTextAdvancedFindPresetManagerPanel::GetBitmapResource( const wxString& name )
{
    wxUnusedVar(name);
    wxBitmap bitmap;
    if (name == wxT("../../include/richtextutils/bitmaps/add.png"))
    {
        bitmap = ART_BITMAP(wxART_PLUS);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/delete.png"))
    {
        bitmap = ART_BITMAP(wxART_DELETE);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/rename16x16.xpm"))
    {
        bitmap = ART_BITMAP(wxART_EDIT_PROPERTIES);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/open16x16.xpm"))
    {
        bitmap = ART_BITMAP(wxART_FILE_OPEN);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/save16x16.xpm"))
    {
        bitmap = ART_BITMAP(wxART_FILE_SAVE);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowup.png"))
    {
        bitmap = ART_BITMAP(wxART_MOVE_UP);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowdown.png"))
    {
        bitmap = ART_BITMAP(wxART_MOVE_DOWN);
    }
    if (bitmap.IsOk())
        return bitmap;

    // Bitmap retrieval
////@begin wxRichTextAdvancedFindPresetManagerPanel bitmap retrieval
    wxUnusedVar(name);
    if (name == wxT("../../include/richtextutils/bitmaps/add.png"))
    {
        wxBitmap bitmap(add_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/delete.png"))
    {
        wxBitmap bitmap(delete_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/rename16x16.xpm"))
    {
        wxBitmap bitmap(image0004_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/open16x16.xpm"))
    {
        wxBitmap bitmap(image0003_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/save16x16.xpm"))
    {
        wxBitmap bitmap(image0005_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowup.png"))
    {
        wxBitmap bitmap(smallarrowup_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowdown.png"))
    {
        wxBitmap bitmap(smallarrowdown_xpm);
        return bitmap;
    }
    return wxNullBitmap;
////@end wxRichTextAdvancedFindPresetManagerPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedFindPresetManagerPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedFindPresetManagerPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedFindPresetManagerPanel icon retrieval
}

/*
 * wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsDoubleClicked( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_presetsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
    {
        if (GetSelectionMode())
        {
            wxDialog* dialog = wxDynamicCast(GetParent(), wxDialog);
            if (dialog && dialog->IsModal())
            {
                dialog->EndModal(wxID_OK);
            }
        }
        else
        {
            wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[sel]);
            wxRichTextAdvancedFindPresetDialog dialog;
            dialog.SetPreset(preset);
            if (GetSource())
                dialog.AddStyleNames(GetSource()->GetStyleSheet());
            dialog.Create(this);
            if (dialog.ShowModal() == wxID_OK)
            {
                preset = dialog.GetPreset();
                SetEdited(true);
                FillPresets();
                m_presetsCtrl->SetSelection(sel);
#if wxCHECK_VERSION(3,0,0)
                m_presetsCtrl->ScrollToRow(sel);
#else
                m_presetsCtrl->ScrollToLine(sel);
#endif
            }
        }
    }
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_LIBRARIES
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsLibrariesSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;

    if (event.GetSelection() != wxNOT_FOUND)
    {
        m_presets = FindLibrary(event.GetSelection());
        FillPresets();
        FillExceptions();
    }
}

#if 0
/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsToggled( wxCommandEvent& event )
{
    if (m_disableUpdates || !m_presets)
        return;

    int sel = event.GetSelection();
    bool value = m_presetsCtrl->IsChecked(sel);
    if (sel != wxNOT_FOUND)
    {
        wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[sel]);
        preset.SetEnabled(value);
        MarkLibraryModified();
    }
}
#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
    if (IsSelectedCollectionReadOnly())
        return;
        
    wxRichTextAdvancedFindPresetDialog dialog;
    dialog.Create(this);
    if (GetSource())
        dialog.AddStyleNames(GetSource()->GetStyleSheet());
    if (dialog.ShowModal() == wxID_OK)
    {
        m_presets->GetPresets().Add(dialog.GetPreset());
        MarkLibraryModified();
        SetEdited(true);
        FillPresets();
        m_presetsCtrl->SetSelection(m_presets->GetPresets().GetCount()-1);
#if wxCHECK_VERSION(3,0,0)
        m_presetsCtrl->ScrollToRow(m_presets->GetPresets().GetCount()-1);
#else
        m_presetsCtrl->ScrollToLine(m_presets->GetPresets().GetCount()-1);
#endif
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_presetsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
    {
        const wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[sel]);
        wxString name(preset.GetEffectiveName());
        int ans = wxMessageBox(wxString::Format(_("Delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            m_presets->GetPresets().RemoveAt(sel);
            MarkLibraryModified();
            SetEdited(true);
            FillPresets();

            int newSel = sel;
            if (newSel >= (int) m_presets->GetPresets().GetCount())
                newSel --;
            if (newSel >= 0)
            {
                m_presetsCtrl->SetSelection(newSel);
#if wxCHECK_VERSION(3,0,0)
                m_presetsCtrl->ScrollToRow(newSel);
#else
                m_presetsCtrl->ScrollToLine(newSel);
#endif
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_presetsCtrl->GetSelection() != wxNOT_FOUND && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditPresetClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_presetsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
    {
        wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[sel]);
        wxRichTextAdvancedFindPresetDialog dialog;
        dialog.SetPreset(preset);
        if (GetSource())
            dialog.AddStyleNames(GetSource()->GetStyleSheet());
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            preset = dialog.GetPreset();

            MarkLibraryModified();
            SetEdited(true);
            FillPresets();
            m_presetsCtrl->SetSelection(sel);
#if wxCHECK_VERSION(3,0,0)
            m_presetsCtrl->ScrollToRow(sel);
#else
            m_presetsCtrl->ScrollToLine(sel);
#endif
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditPresetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_presetsCtrl->GetSelection() != wxNOT_FOUND && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelUpPresetClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_presetsCtrl->GetSelection();
    int count = m_presets->GetPresets().GetCount();
    if (sel > 0 && count > 0)
    {
        wxRichTextAdvancedFindPreset& preset1(m_presets->GetPresets()[sel-1]);
        wxRichTextAdvancedFindPreset& preset2(m_presets->GetPresets()[sel]);

        wxRichTextAdvancedFindPreset tmp(preset1);
        preset1 = preset2;
        preset2 = tmp;

        MarkLibraryModified();
        SetEdited(true);
        FillPresets();
        m_presetsCtrl->SetSelection(sel-1);
#if wxCHECK_VERSION(3,0,0)
        m_presetsCtrl->ScrollToRow(sel-1);
#else
        m_presetsCtrl->ScrollToLine(sel-1);
#endif
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelUpPresetUpdate( wxUpdateUIEvent& event )
{
    int sel = m_presetsCtrl->GetSelection();
    event.Enable(!IsReadOnly() && !IsSelectedCollectionReadOnly() && m_presets && sel > 0);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDownPresetClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_presetsCtrl->GetSelection();
    int count = (int) m_presets->GetPresets().GetCount();
    if (sel != wxNOT_FOUND && (sel < (count-1)))
    {
        wxRichTextAdvancedFindPreset& preset1(m_presets->GetPresets()[sel]);
        wxRichTextAdvancedFindPreset& preset2(m_presets->GetPresets()[sel+1]);

        wxRichTextAdvancedFindPreset tmp(preset2);
        preset2 = preset1;
        preset1 = tmp;

        MarkLibraryModified();
        SetEdited(true);
        FillPresets();
        m_presetsCtrl->SetSelection(sel+1);
#if wxCHECK_VERSION(3,0,0)
        m_presetsCtrl->ScrollToRow(sel+1);
#else
        m_presetsCtrl->ScrollToLine(sel+1);
#endif
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDownPresetUpdate( wxUpdateUIEvent& event )
{
    int sel = m_presetsCtrl->GetSelection();
    int count = m_presets ? (int) m_presets->GetPresets().GetCount() : 0;
    event.Enable(!IsReadOnly() && !IsSelectedCollectionReadOnly() && m_presets && sel != wxNOT_FOUND && (sel < (count-1)));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortPresetsClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    m_presets->Sort();
    MarkLibraryModified();
    SetEdited(true);
    FillPresets();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortPresetsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsSelectedCollectionReadOnly() && m_presets && m_presets->GetPresets().GetCount() > 0);
}

#if 0
/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CHECK_ALL
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelCheckAllClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    m_disableUpdates = true;
    
    size_t i;
    for (i = 0; i < m_presets->GetPresets().GetCount(); i++)
    {
        wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[i]);
        preset.SetEnabled(true);
        m_presetsCtrl->Check(i, true);        
        MarkLibraryModified();
    }
    
    m_disableUpdates = false;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CHECK_ALL
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelCheckAllUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_presets && m_presetsCtrl->GetCount() > 0);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_ALL
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearAllClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    m_disableUpdates = true;
    
    size_t i;
    for (i = 0; i < m_presets->GetPresets().GetCount(); i++)
    {
        wxRichTextAdvancedFindPreset& preset(m_presets->GetPresets()[i]);
        preset.SetEnabled(false);
        m_presetsCtrl->Check(i, false);        
        MarkLibraryModified();
    }
    
    m_disableUpdates = false;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_ALL
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearAllUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_presets && m_presetsCtrl->GetCount() > 0);
}
#endif

#define JUTOHFINDPRESETSFILTER _("Jutoh Find Presets (*.jfpresets)|*.jfpresets")

#if 0
/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelLoadClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    wxString wildcard = JUTOHFINDPRESETSFILTER;
    wildcard << wxT("|");
    wildcard << _("All Files (*.*)|*.*");
    wxString filename = wxEmptyString;
    wxString path = wxEmptyString;
        
    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Choose a preset file"),
        path, filename,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();
        if (wxFileExists(filename))
        {
            m_presets->Read(filename);
            MarkLibraryModified();
            SetEdited(true);
            FillPresets();
            FillExceptions();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelLoadUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_MERGE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelMergeClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    if (IsSelectedCollectionReadOnly())
        return;
        
    wxString wildcard = JUTOHFINDPRESETSFILTER;
    wildcard << wxT("|");
    wildcard << _("All Files (*.*)|*.*");
    wxString filename = wxEmptyString;
    wxString path = wxEmptyString;
        
    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Choose a preset file"),
        path, filename,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();
        if (wxFileExists(filename))
        {
            m_presets->Merge(filename);
            MarkLibraryModified();
            SetEdited(true);
            FillPresets();
            FillExceptions();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_MERGE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelMergeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSaveClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    wxString wildcard = JUTOHFINDPRESETSFILTER;
    wildcard << wxT("|");
    wildcard << _("All Files (*.*)|*.*");
    wxString filename = wxEmptyString;
    wxString path = wxEmptyString;
        
    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Choose a preset file"),
        path, filename,
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();
        m_presets->Write(filename);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSaveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_presets->GetPresets().GetCount() > 0);
}

#endif

/*
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_DELETE
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsSelectedCollectionReadOnly() && m_presetsLibraryListBox->GetSelection() != wxNOT_FOUND);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_CONFIGURATIONPANEL_RENAME
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelRenamePresetsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && !IsSelectedCollectionReadOnly() && m_presetsLibraryListBox->GetSelection() != wxNOT_FOUND);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddPresetsClick( wxCommandEvent& event )
{
    if (GetSource())
    {
        int collection = 0;
        if (GetSource()->GetCollectionCount() == 1)
            collection = 0;
        else
        {
            wxArrayString categories = GetSource()->GetAvailableCategories();
            wxSingleChoiceDialog dialog(wxGetTopLevelParent(this), _("Choose a category"), wxTheApp->GetAppName(), categories);
            if (dialog.ShowModal() == wxID_OK)
            {
                collection = dialog.GetSelection();
            }
            else
                return;
        }
        
        if (GetSource()->IsReadOnly(collection))
        {
            wxMessageBox(_("Sorry, this category is read-only."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }

        if (GetSource()->CreateLibrary(wxGetTopLevelParent(this), collection) != -1)
        {
            // Select the library we just added
            wxRichTextAdvancedFindPresets* library = GetSource()->GetLibrary(collection, GetSource()->GetLibraryCount(collection)-1);
            FillLibraries(library);
            SetEdited(true);
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeletePresetsClick( wxCommandEvent& event )
{
    if (GetSource())
    {
        int sel = m_presetsLibraryListBox->GetSelection();
        if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
        {
            int collection, library;
            if (GetSource()->GetCollectionAndLibrary(sel, collection, library))
            {
                if (GetSource()->DeleteLibrary(wxGetTopLevelParent(this), collection, library))
                {
                    FillLibraries();
                    SetEdited(true);
                }
            }
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelRenamePresetsClick( wxCommandEvent& event )
{
    if (GetSource())
    {
        int sel = m_presetsLibraryListBox->GetSelection();
        if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
        {
            int collection, library;
            if (GetSource()->GetCollectionAndLibrary(sel, collection, library))
            {
                if (GetSource()->EditLibrary(wxGetTopLevelParent(this), collection, library))
                {
                    // Select the library we just added
                    wxRichTextAdvancedFindPresets* lib = GetSource()->GetLibrary(collection, library);
                    FillLibraries(lib);
                    SetEdited(true);
                }
            }
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelLoadPresetsClick( wxCommandEvent& event )
{
    if (!GetSource())
        return;

    wxString wildcard = JUTOHFINDPRESETSFILTER;
    wildcard << wxT("|");
    wildcard << _("All Files (*.*)|*.*");
    wxString filename = wxEmptyString;
    wxString path = wxEmptyString;
        
    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Choose a preset file"),
        path, filename,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);

    int sel = m_presetsLibraryListBox->GetSelection();
    wxRichTextAdvancedFindPresets* currentLibrary = NULL;
    if (sel != wxNOT_FOUND)
    {
        int collection, library;
        if (GetSource()->GetCollectionAndLibrary(sel, collection, library))
        {
            currentLibrary = GetSource()->GetLibrary(collection, library);
        }
    }

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();
        if (wxFileExists(filename))
        {
            wxRichTextAdvancedFindPresetCollection collection;
            if (collection.Read(filename))
            {
                if (collection.GetPresetsCollection().GetCount() > 0)
                {
                    wxArrayString libraryNames;
                    wxArrayInt selections;

                    if (collection.GetPresetsCollection().GetCount() == 1)
                    {
                        libraryNames.Add(collection.GetPresetsCollection()[0].GetName());
                        selections.Add(0); // index 0 is selected
                    }
                    else
                    {
                        size_t i;
                        for (i = 0; i < collection.GetPresetsCollection().GetCount(); i++)
                        {
                            libraryNames.Add(collection.GetPresetsCollection()[i].GetName());
                        }

                        wxMultipleChoiceDialog dialog(wxGetTopLevelParent(this), _("Preset libraries"), wxTheApp->GetAppName(), libraryNames);
                        dialog.SelectAll(true);
                        if (dialog.ShowModal() == wxID_OK)
                        {
                            selections = dialog.GetSelections();
                        }
                        else
                            return;
                    }

                    // Now prompt for destination category
                    wxArrayString categories = GetSource()->GetAvailableCategories();
                    int destinationCategory = -1;
                    if (categories.GetCount() == 1)
                        destinationCategory = 0;
                    else
                    {
                        wxSingleChoiceDialog choiceDialog(wxGetTopLevelParent(this), _("Choose a category"), wxTheApp->GetAppName(), categories);
                        if (choiceDialog.ShowModal() == wxID_OK)
                        {
                            destinationCategory = choiceDialog.GetSelection();
                        }
                        else
                            return;
                    }
                    
                    if (GetSource()->IsReadOnly(destinationCategory))
                    {
                        wxMessageBox(_("Sorry, this category is read-only."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
                        return;
                    }

                    // Prompt to merge all into this preset library rather than add separate libraries

                    wxRichTextAdvancedFindPresetCollection* destColl = GetSource()->GetCollection(destinationCategory);
                    if (destColl)
                    {
                        bool doMerge = false;

                        if (currentLibrary)
                        {
                            int ans = wxMessageBox(_("Merge all libraries in the file into the currently selected library?"),
                                wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, wxGetTopLevelParent(this));
                            if (ans == wxCANCEL)
                                return;
                            if (ans == wxYES)
                                doMerge = true;
                        }

                        // Find selected libraries
                        size_t s;
                        for (s = 0; s < selections.GetCount(); s++)
                        {
                            int l = selections[s];
                            wxRichTextAdvancedFindPresets* library = & collection.GetPresetsCollection()[l];

                            if (doMerge)
                            {
                                size_t p, e;
                                for (p = 0; p < library->GetPresets().GetCount(); p++)
                                {
                                    const wxRichTextAdvancedFindPreset& preset(library->GetPresets()[p]);
                                    int idx = currentLibrary->FindByEffectiveName(preset.GetEffectiveName());
                                    if (idx == wxNOT_FOUND)
                                    {
                                        currentLibrary->GetPresets().Add(preset);
                                    }
                                }
                                for (e = 0; e < library->GetExceptions().GetCount(); e++)
                                {
                                    const wxRichTextAdvancedFindException& ex(library->GetExceptions()[e]);
                                    int idx = currentLibrary->FindExceptionByContent(ex);
                                    if (idx == wxNOT_FOUND)
                                    {
                                        currentLibrary->GetExceptions().Add(ex);
                                    }
                                }
                            }
                            else
                            {
                                wxString libName = library->GetName();
                                wxString originalName = libName;
                                int n = 1;
                                while (destColl->FindByName(libName) != wxNOT_FOUND)
                                {
                                    wxString suffix(wxString::Format(wxT("%d"), n));
                                    libName = originalName + wxT(" ") + suffix;
                                    n ++;
                                }
                                library->SetName(libName);

                                destColl->GetPresetsCollection().Add(* library);
                            }
                        }

                        FillLibraries(currentLibrary);
                        SetEdited(true);
                    }
                }
            }
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSavePresetsClick( wxCommandEvent& event )
{
    if (GetSource() && m_presetsLibraryListBox->GetCount() > 0)
    {
        wxArrayString libraryNames;
        wxArrayInt selections;

        int collectionCount = (int) m_source->GetCollectionCount();
        int c;
        for (c = 0; c < collectionCount; c++)
        {
            wxRichTextAdvancedFindPresetCollection* collection = m_source->GetCollection(c);
            wxASSERT(collection != NULL);
            if (collection)
            {
                wxString categoryName = m_source->GetCollectionCategory(c);

                int libraryCount = (int) collection->GetPresetsCollection().GetCount();
                int l;
                for (l = 0; l < libraryCount; l++)
                {
                    wxRichTextAdvancedFindPresets* library = & collection->GetPresetsCollection()[l];

                    wxString name = wxGetTranslation(categoryName);
                    name += wxT("/");
                    name += library->GetName();

                    libraryNames.Add(name);
                }
            }
        }

        if (libraryNames.GetCount() == 0)
            return;
        
        if (libraryNames.GetCount() == 1)
            selections.Add(0);
        else
        {
            wxMultipleChoiceDialog dialog(wxGetTopLevelParent(this), _("Preset libraries"), wxTheApp->GetAppName(), libraryNames);
            dialog.SelectAll(true);
            if (dialog.ShowModal() == wxID_OK)
            {
                selections = dialog.GetSelections();
            }
            else
                return;
        }

        wxRichTextAdvancedFindPresetCollection collection;
        size_t i;
        for (i = 0; i < selections.GetCount(); i++)
        {
            int l = selections[i];
            int collIdx, libIdx;
            if (GetSource()->GetCollectionAndLibrary(l, collIdx, libIdx))
            {
                wxRichTextAdvancedFindPresets* presets = GetSource()->GetLibrary(collIdx, libIdx);
                if (presets)
                {
                    collection.GetPresetsCollection().Add(* presets);
                }
            }
        }

        if (collection.GetPresetsCollection().GetCount() > 0)
        {
            wxString wildcard = JUTOHFINDPRESETSFILTER;
            wildcard << wxT("|");
            wildcard << _("All Files (*.*)|*.*");
            wxString filename = wxEmptyString;
            wxString path = wxEmptyString;

            wxFileDialog fileDialog(wxGetTopLevelParent(this),
                _("Choose a preset file"),
                path, filename,
                wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

            if (fileDialog.ShowModal() == wxID_OK)
            {
                wxString filename = fileDialog.GetPath();
                collection.Write(filename);
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSavePresetsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presetsLibraryListBox->GetCount() > 0);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelPresetsSelected( wxCommandEvent& event )
{
}

/*
 * wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERLISTBOX
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelExceptionsDoubleClicked( wxCommandEvent& event )
{
    OnRichtextadvancedfindpresetmanagerpanelEditExceptionClick(event);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERLISTBOX
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelExceptionsSelected( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERLISTBOX in wxRichTextAdvancedFindPresetManagerPanel.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERLISTBOX in wxRichTextAdvancedFindPresetManagerPanel. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddExceptionClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    if (IsSelectedCollectionReadOnly())
        return;
        
    wxRichTextAdvancedFindExceptionDialog dialog;
    dialog.SetPresetNames(m_presets->FindPresetNames());
    dialog.Create(this);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_presets->GetExceptions().Add(dialog.GetException());
        MarkLibraryModified();
        SetEdited(true);
        FillExceptions();
        m_exceptionsCtrl->SetSelection(m_presets->GetExceptions().GetCount()-1);
#if wxCHECK_VERSION(3,0,0)
        m_exceptionsCtrl->ScrollToRow(m_presets->GetExceptions().GetCount()-1);
#else
        m_exceptionsCtrl->ScrollToLine(m_presets->GetExceptions().GetCount()-1);
#endif
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelAddExceptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_exceptionsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
    {
        const wxRichTextAdvancedFindException& ex(m_presets->GetExceptions()[sel]);
        int ans = wxMessageBox(_("Delete the selected item?"), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            m_presets->GetExceptions().RemoveAt(sel);
            MarkLibraryModified();
            SetEdited(true);
            FillExceptions();
            
            if (sel >= (int) m_presets->GetExceptions().GetCount())
                sel --;
            if (sel > -1)
            {
                m_exceptionsCtrl->SetSelection(sel);
#if wxCHECK_VERSION(3,0,0)
                m_exceptionsCtrl->ScrollToRow(sel);
#else
                m_exceptionsCtrl->ScrollToLine(sel);
#endif
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_exceptionsCtrl->GetSelection() != wxNOT_FOUND && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditExceptionClick( wxCommandEvent& event )
{
    if (!m_presets)
        return;
        
    int sel = m_exceptionsCtrl->GetSelection();
    if (sel != wxNOT_FOUND && !IsSelectedCollectionReadOnly())
    {
        wxRichTextAdvancedFindException& ex(m_presets->GetExceptions()[sel]);
        wxRichTextAdvancedFindExceptionDialog dialog;
        dialog.SetPresetNames(m_presets->FindPresetNames());
        dialog.SetException(ex);
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            ex = dialog.GetException();

            MarkLibraryModified();
            SetEdited(true);
            FillExceptions();
            m_exceptionsCtrl->SetSelection(sel);
#if wxCHECK_VERSION(3,0,0)
            m_exceptionsCtrl->ScrollToRow(sel);
#else
            m_exceptionsCtrl->ScrollToLine(sel);
#endif
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelEditExceptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_exceptionsCtrl->GetSelection() != wxNOT_FOUND && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortExceptionClick( wxCommandEvent& event )
{
    if (m_presets && m_presets->GetExceptions().GetCount() > 0 && !IsReadOnly() && !IsSelectedCollectionReadOnly())
    {
        m_presets->SortExceptions();
        MarkLibraryModified();
        SetEdited(true);
        FillExceptions();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelSortExceptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_presets->GetExceptions().GetCount() > 0 && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearExceptionsClick( wxCommandEvent& event )
{
    if (m_presets && m_presets->GetExceptions().GetCount() > 0 && !IsReadOnly() && !IsSelectedCollectionReadOnly())
    {
        int ans = wxMessageBox(_("Delete all items?"), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            m_presets->GetExceptions().Clear();
            MarkLibraryModified();
            SetEdited(true);
            FillExceptions();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearExceptionsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_presets && m_presets->GetExceptions().GetCount() > 0 && !IsReadOnly() && !IsSelectedCollectionReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnUpdateAddPresets( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnUpdateLoadPresets( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearPresetsClick( wxCommandEvent& event )
{
    if (m_presets && m_presets->GetPresets().GetCount() > 0 && !IsReadOnly() && !IsSelectedCollectionReadOnly())
    {
        int ans = wxMessageBox(_("Delete all items?"), wxTheApp->GetAppName(), wxYES_NO|wxCANCEL, wxGetTopLevelParent(this));
        if (ans == wxYES)
        {
            m_presets->GetPresets().Clear();
            MarkLibraryModified();
            SetEdited(true);
            FillPresets();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS
 */

void wxRichTextAdvancedFindPresetManagerPanel::OnRichtextadvancedfindpresetmanagerpanelClearPresetsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#endif
    // wxHAVE_RICHTEXT2
