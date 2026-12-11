/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtexttablegallerydialog.cpp
// Purpose:     Shows previews of templates to apply to a new or existing
//              table.
// Author:      Julian Smart
// Modified by: 
// Created:     04/09/2013 11:16:32
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
////@end includes

#ifdef __WXMSW__
// For wxGetCharSize
#include "wx/msw/private.h"
#endif

#include "wx/richtext/richtexttablegallerydialog.h"
#include "wx/richtext/richtexttabletemplatedialog.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/wfstream.h"
#include "wx/sysopt.h"

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*
    @class wxRichTextCheckListBox
    Fixed a colour problem on Windows when colours have been customised.
 */

class wxRichTextCheckListBox: public wxCheckListBox
{
    DECLARE_CLASS(wxRichTextCheckListBox)

public:
    wxRichTextCheckListBox() { Init(); }
    wxRichTextCheckListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0);

    void Init();

    bool Create(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0);

#ifdef __WXMSW__
    virtual wxOwnerDrawn *CreateLboxItem(size_t n);
#endif
};

IMPLEMENT_CLASS(wxRichTextCheckListBox, wxCheckListBox)

wxRichTextCheckListBox::wxRichTextCheckListBox(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style):
    wxCheckListBox(parent, id, pos, size, choices, style)
{
#ifdef __WXMSW__
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif
}

bool wxRichTextCheckListBox::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style)
{
    wxCheckListBox::Create(parent, id, pos, size, choices, style);

#ifdef __WXMSW__
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif

    return true;
}

#ifdef __WXMSW__
wxOwnerDrawn *wxRichTextCheckListBox::CreateLboxItem(size_t n)
{
    wxOwnerDrawn* od = wxCheckListBox::CreateLboxItem(n);
    od->SetTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    od->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    return od;
}
#endif

////@begin XPM images
////@end XPM images

/*!
 * wxRichTextTableGalleryDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTableGalleryDialog, wxDialog )
IMPLEMENT_HELP_PROVISION( wxRichTextTableGalleryDialog )

bool wxRichTextTableGalleryDialog::sm_showToolTips = false;

/*!
 * wxRichTextTableGalleryDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTableGalleryDialog, wxDialog )

////@begin wxRichTextTableGalleryDialog event table entries
    EVT_BUTTON( ID_RICHTEXTTABLEGALLERYDIALOG_MENU, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogMenuClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEGALLERYDIALOG_MENU, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogMenuUpdate )
    EVT_LISTBOX( ID_RICHTEXTTABLEGALLERYDIALOG_TEMPLATES, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogTemplatesSelected )
    EVT_BUTTON( ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogCustomiseClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogCustomiseUpdate )
    EVT_CHECKLISTBOX( ID_RICHTEXTTABLEGALLERYDIALOG_FILTER_LISTBOX, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogFilterListboxToggled )
    EVT_BUTTON( ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogBoxFormattingClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogBoxFormattingUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogParaFormattingClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogParaFormattingUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLEGALLERYDIALOG_TABLE_BOX_FORMATTING, wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogTableBoxFormattingClick )
    EVT_BUTTON( wxID_OK, wxRichTextTableGalleryDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextTableGalleryDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextTableGalleryDialog::OnHelpUpdate )
////@end wxRichTextTableGalleryDialog event table entries

    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_EDIT_TEMPLATE, wxRichTextTableGalleryDialog::OnMenuEditTemplate)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_DELETE_TEMPLATE, wxRichTextTableGalleryDialog::OnMenuDeleteTemplate)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_ADD_TEMPLATE, wxRichTextTableGalleryDialog::OnMenuAddTemplate)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLEAR_TEMPLATES, wxRichTextTableGalleryDialog::OnMenuClearTemplates)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_RESTORE_DEFAULTS, wxRichTextTableGalleryDialog::OnMenuRestoreDefaults)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLONE_TEMPLATE, wxRichTextTableGalleryDialog::OnMenuCloneTemplate)

    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_OPEN_GALLERY, wxRichTextTableGalleryDialog::OnMenuOpenGallery)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_GALLERY, wxRichTextTableGalleryDialog::OnMenuSaveGallery)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_AS_GALLERY, wxRichTextTableGalleryDialog::OnMenuSaveAsGallery)
    EVT_MENU(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_MERGE_GALLERY, wxRichTextTableGalleryDialog::OnMenuMergeGallery)

    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_EDIT_TEMPLATE, wxRichTextTableGalleryDialog::OnUpdateMenuEditTemplate)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_DELETE_TEMPLATE, wxRichTextTableGalleryDialog::OnUpdateMenuDeleteTemplate)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_ADD_TEMPLATE, wxRichTextTableGalleryDialog::OnUpdateMenuAddTemplate)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLEAR_TEMPLATES, wxRichTextTableGalleryDialog::OnUpdateMenuClearTemplates)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_RESTORE_DEFAULTS, wxRichTextTableGalleryDialog::OnUpdateMenuRestoreDefaults)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLONE_TEMPLATE, wxRichTextTableGalleryDialog::OnUpdateMenuCloneTemplate)

    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_OPEN_GALLERY, wxRichTextTableGalleryDialog::OnUpdateMenuOpenGallery)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_GALLERY, wxRichTextTableGalleryDialog::OnUpdateMenuSaveGallery)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_AS_GALLERY, wxRichTextTableGalleryDialog::OnUpdateMenuSaveAsGallery)
    EVT_UPDATE_UI(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_MERGE_GALLERY, wxRichTextTableGalleryDialog::OnUpdateMenuMergeGallery)

END_EVENT_TABLE()

/*!
 * wxRichTextTableGalleryDialog constructors
 */

wxRichTextTableGalleryDialog::wxRichTextTableGalleryDialog()
{
    Init();
}

wxRichTextTableGalleryDialog::wxRichTextTableGalleryDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wxRichTextTableGalleryDialog creator
 */

bool wxRichTextTableGalleryDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextTableGalleryDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextTableGalleryDialog creation
    return true;
}

/*!
 * wxRichTextTableGalleryDialog destructor
 */

wxRichTextTableGalleryDialog::~wxRichTextTableGalleryDialog()
{
////@begin wxRichTextTableGalleryDialog destruction
////@end wxRichTextTableGalleryDialog destruction
}

/*!
 * Member initialisation
 */

void wxRichTextTableGalleryDialog::Init()
{
    m_templateManager = NULL;
    m_galleryEditable = true;
    m_ignoreEvents = false;
    m_styleSheet = NULL;
    m_initialCustomTemplate = false;

////@begin wxRichTextTableGalleryDialog member initialisation
    m_galleryName = NULL;
    m_menuButton = NULL;
    m_templateListBox = NULL;
    m_filterListBox = NULL;
    m_previewSizer = NULL;
    m_previewCtrl = NULL;
#if defined(__NONE__)
    m_descriptionCtrl = NULL;
#endif
    m_customiseSizer = NULL;
    m_regionsListBox = NULL;
    m_stdButtonSizer = NULL;
////@end wxRichTextTableGalleryDialog member initialisation
}

/*!
 * Control creation for wxRichTextTableGalleryDialog
 */

void wxRichTextTableGalleryDialog::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextTableGalleryDialog content construction
    wxRichTextTableGalleryDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("Gallery:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_galleryName = new wxStaticText( itemDialog1, wxID_STATIC, _("FILENAME"), wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer4->Add(m_galleryName, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_menuButton = new wxButton( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_MENU, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_menuButton->SetHelpText(_("Shows further template commands."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        m_menuButton->SetToolTip(_("Shows further template commands."));
    itemBoxSizer4->Add(m_menuButton, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer8, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Table templates:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_templateListBoxStrings;
    m_templateListBox = new wxListBox( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_TEMPLATES, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, 111)), m_templateListBoxStrings, wxLB_SINGLE );
    m_templateListBox->SetHelpText(_("Available table templates."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        m_templateListBox->SetToolTip(_("Available table templates."));
    itemBoxSizer9->Add(m_templateListBox, 1, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer9->Add(itemBoxSizer12, 0, wxALIGN_RIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE, _("C&ustomise"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton13->SetHelpText(_("Customises the selected template."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton13->SetToolTip(_("Customises the selected template."));
    itemBoxSizer12->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Filter:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemStaticText14, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_filterListBoxStrings;
    m_filterListBox = new wxRichTextCheckListBox( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_FILTER_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 55)), m_filterListBoxStrings, wxLB_SINGLE );
    m_filterListBox->SetHelpText(_("The templates elements to include or exclude."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        m_filterListBox->SetToolTip(_("The templates elements to include or exclude."));
    itemBoxSizer9->Add(m_filterListBox, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_previewSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(m_previewSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_previewSizer->Add(itemStaticText17, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_previewCtrl = new wxRichTextCtrl( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_PREVIEW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(253, 123)), wxTE_READONLY );
    m_previewCtrl->SetHelpText(_("Shows a preview of the selected template."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        m_previewCtrl->SetToolTip(_("Shows a preview of the selected template."));
    m_previewSizer->Add(m_previewCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#if defined(__NONE__)
    m_descriptionCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE|wxTE_READONLY );
    m_previewSizer->Add(m_descriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

#endif

    m_customiseSizer = new wxBoxSizer(wxVERTICAL);
    m_previewSizer->Add(m_customiseSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText21 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Regions to customise:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_customiseSizer->Add(itemStaticText21, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    m_customiseSizer->Add(itemBoxSizer22, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_regionsListBoxStrings;
    m_regionsListBox = new wxListBox( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_REGIONS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 43)), m_regionsListBoxStrings, wxLB_SINGLE );
    m_regionsListBox->SetHelpText(_("The template regions to edit."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        m_regionsListBox->SetToolTip(_("The template regions to edit."));
    itemBoxSizer22->Add(m_regionsListBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer22->Add(itemBoxSizer24, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton25 = new wxButton( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING, _("Region &Box Formatting"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Changes the region box attributes."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Changes the region box attributes."));
    itemBoxSizer24->Add(itemButton25, 0, wxGROW|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton26 = new wxButton( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING, _("Region &Paragraph Formatting"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Changes the paragraph region attributes."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Changes the paragraph region attributes."));
    itemBoxSizer24->Add(itemButton26, 0, wxGROW|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton27 = new wxButton( itemDialog1, ID_RICHTEXTTABLEGALLERYDIALOG_TABLE_BOX_FORMATTING, _("T&able Box Formatting"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetHelpText(_("Changes the table box attributes."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Changes the table box attributes."));
    itemBoxSizer24->Add(itemButton27, 0, wxGROW|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine28 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine28, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_stdButtonSizer = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(m_stdButtonSizer, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton30 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton30->SetDefault();
    itemButton30->SetHelpText(_("Chooses the selected template."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton30->SetToolTip(_("Chooses the selected template."));
    m_stdButtonSizer->AddButton(itemButton30);

    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Cancels this operation."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton31->SetToolTip(_("Cancels this operation."));
    m_stdButtonSizer->AddButton(itemButton31);

    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextTableGalleryDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Shows help for this dialog."));
    m_stdButtonSizer->AddButton(itemButton32);

    m_stdButtonSizer->Realize();

////@end wxRichTextTableGalleryDialog content construction

    m_previewCtrl->SetExtraStyle(wxRICHTEXT_EX_NO_GUIDELINES);

    m_ignoreEvents = true;

    m_filterListBox->Append(_("Borders"));
    m_filterListBox->Append(_("Margins"));
    m_filterListBox->Append(_("Cell colour"));
    m_filterListBox->Append(_("Size"));
    m_filterListBox->Append(_("Paragraph style"));

    wxSize sz = m_filterListBox->GetBestSize();
    // On Windows, the height is a bit generous
#ifdef __WXMSW__
    int cx, cy;
    wxGetCharSize(m_filterListBox->GetHWND(), &cx, &cy, m_filterListBox->GetFont());
    sz.y = m_filterListBox->GetCount()*(cy+2) + 6 /* borders */;
#endif
    // On Mac, it's too small.
#ifdef __WXMAC__
    sz.y += 20;
#endif
    m_filterListBox->SetInitialSize(wxSize(50, sz.y));

    ShowFilter();

    m_ignoreEvents = false;
    
    ShowGalleryName();

    m_previewSizer->Show(m_customiseSizer, false);

    if (GetHelpId() == -1)
    {
        wxWindow* button = FindWindowById(wxID_HELP);
        if (button)
            m_stdButtonSizer->Show(button, false);
    }

    int initialIdx = -1;
    if (GetTemplateManager() && !m_initialTemplateName.IsEmpty())
        initialIdx = GetTemplateManager()->GetTemplates().FindByName(m_initialTemplateName);

    if (m_initialCustomTemplate)
        initialIdx = GetTemplateManager()->GetTemplates().GetCount();

    PopulateTemplateList(initialIdx);
    
    m_templateListBox->SetFocus();
}

// Updates the filter from the UI
bool wxRichTextTableGalleryDialog::UpdateFilter()
{
    m_filter.m_borders = m_filterListBox->IsChecked(0);
    m_filter.m_margins = m_filterListBox->IsChecked(1);
    m_filter.m_backgroundColour = m_filterListBox->IsChecked(2);
    m_filter.m_size = m_filterListBox->IsChecked(3);
    m_filter.m_paragraphStyle = m_filterListBox->IsChecked(4);

    return true;
}

// Shows the filter settings
bool wxRichTextTableGalleryDialog::ShowFilter()
{
    m_filterListBox->Check(0, m_filter.m_borders);
    m_filterListBox->Check(1, m_filter.m_margins);
    m_filterListBox->Check(2, m_filter.m_backgroundColour);
    m_filterListBox->Check(3, m_filter.m_size);
    m_filterListBox->Check(4, m_filter.m_paragraphStyle);

    return true;
}

// Shows the name of the current gallery
void wxRichTextTableGalleryDialog::ShowGalleryName()
{
    if (GetTemplateManager())
    {
        wxString name = wxFileNameFromPath(GetTemplateManager()->GetFilename());
        name = wxFileName::StripExtension(name);
        m_galleryName->SetLabel(name);
    }
    else
        m_galleryName->SetLabel(_("Default"));
}

// Get template selection after pressing OK
int wxRichTextTableGalleryDialog::GetTemplateIndex() const
{
    if (m_templateListBox->GetCount() > 0)
        return m_templateListBox->GetSelection();
    else
        return -1;
}

// Get template selection after pressing OK
wxRichTextTableTemplate wxRichTextTableGalleryDialog::GetTemplateSelection() const
{
    int idx = GetTemplateIndex();
    if (idx == (int) GetTemplateManager()->GetTemplates().GetCount())
        return m_customTemplate;
    else if (idx != -1)
        return GetTemplateManager()->GetTemplates().GetTemplates()[idx];
    else
        return wxRichTextTableTemplate();
}

// Returns the pointer to the template selection in the current gallery.
wxRichTextTableTemplate* wxRichTextTableGalleryDialog::GetTemplateSelectionPtr() const
{
    int idx = GetTemplateIndex();
    if (idx != -1 && idx < (int) GetTemplateManager()->GetTemplates().GetCount())
        return & GetTemplateManager()->GetTemplates().GetTemplates()[idx];
    else
        return NULL;
}

// Sets the initial, custom template
void wxRichTextTableGalleryDialog::SetInitialCustomTemplate(const wxRichTextTableTemplate& templ)
{
    m_customTemplate = templ;
    m_initialCustomTemplate = true;
}

// Whether the user has selected a custom template
bool wxRichTextTableGalleryDialog::IsCustomTemplateSelected() const
{
    return (m_templateListBox->GetSelection() == (int) GetTemplateManager()->GetTemplates().GetCount());
}

// Populates the list of templates
void wxRichTextTableGalleryDialog::PopulateTemplateList(int select)
{
    if (GetTemplateManager())
    {
        m_ignoreEvents = true;

        m_templateListBox->Clear();

        size_t i;
        for (i = 0; i < GetTemplateManager()->GetTemplates().GetCount(); i++)
        {
            const wxRichTextTableTemplate& templ = GetTemplateManager()->GetTemplates().GetTemplates()[i];
            m_templateListBox->Append(templ.GetName());
        }

        m_templateListBox->Append(_("(custom)"));

        int n = select;
        if (n == -1 && m_templateListBox->GetCount() > 0)
            n = 0;

        if (n != -1)
        {
            m_templateListBox->SetSelection(n);
            ShowTemplate(n);
        }

        m_ignoreEvents = false;
    }
}

// Shows the given template
bool wxRichTextTableGalleryDialog::ShowTemplate(int n, bool showCustomTemplateDetails)
{
    if (GetTemplateManager())
    {
        wxRichTextTableTemplate* templPtr = GetTemplateSelectionPtr();
        if (templPtr)
        {
            ShowPreview(* templPtr);
            if (m_previewSizer->IsShown(m_customiseSizer))
            {
                m_previewSizer->Show(m_customiseSizer, false);
                GetSizer()->Layout();
            }
        }
        else if (n == (int) GetTemplateManager()->GetTemplates().GetCount())
        {
            ShowPreview(m_customTemplate);
            if (showCustomTemplateDetails)
            {
                ShowCustomTemplateDetails();
                m_previewSizer->Show(m_customiseSizer, true);
                GetSizer()->Layout();
            }
        }
        return true;
    }
    else
        return false;
}

// Shows the given template
bool wxRichTextTableGalleryDialog::ShowPreview(const wxRichTextTableTemplate& templ)
{
    // Make sure the filter object reflects the UI
    UpdateFilter();
    
    m_previewCtrl->SetFocusObject(NULL);
    m_previewCtrl->Clear();

    int cols = templ.GetSampleColCount();
    int rows = templ.GetSampleRowCount();
    if (cols < 1)
        cols = 2;
    if (rows < 1)
        rows = 2;

    m_previewCtrl->Freeze();

    wxRichTextAttr attr;
    wxRichTextAttr cellAttr;
    cellAttr.GetTextBoxAttr().GetWidth().SetValue(100, wxTEXT_ATTR_UNITS_PIXELS);
    cellAttr.GetTextBoxAttr().GetHeight().SetValue(40, wxTEXT_ATTR_UNITS_PIXELS);
    wxRichTextTable* table = m_previewCtrl->WriteTable(rows, cols, attr, cellAttr);

    size_t sampleTextIdx = 0;
    int r, c;
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            wxRichTextCell* cell = table->GetCell(r, c);
            m_previewCtrl->SetFocusObject(cell);

            if (sampleTextIdx >= templ.GetSampleText().GetCount())
                break;
            else
            {
                m_previewCtrl->WriteText(templ.GetSampleText()[sampleTextIdx]);
                sampleTextIdx ++;
            }
        }
        if (sampleTextIdx >= templ.GetSampleText().GetCount())
            break;
    }

    wxRichTextTableApplyData applyData;
    applyData.m_filter = m_filter;
    applyData.m_sheet = m_styleSheet;

    templ.Apply(table, applyData);

    wxRichTextAttr paraAttr;
    paraAttr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    m_previewCtrl->SetFocusObject(NULL);
    m_previewCtrl->SetStyle(wxRichTextRange(0, m_previewCtrl->GetLastPosition()+1), paraAttr);

    if (!templ.GetDescription().IsEmpty())
    {
        m_previewCtrl->SetInsertionPointEnd();
        m_previewCtrl->BeginFont(*wxNORMAL_FONT);
        m_previewCtrl->WriteText(wxT("\n"));
        m_previewCtrl->WriteText(templ.GetDescription());
        m_previewCtrl->EndFont();
    }

    m_previewCtrl->Thaw();

    //m_descriptionCtrl->SetValue(templ.GetDescription());

    return true;
}

// Clears the preview
bool wxRichTextTableGalleryDialog::ClearPreview(const wxRichTextTableTemplate& templ)
{
#ifdef wxHAVE_RICHTEXT2
    m_previewCtrl->SetFocusObject(& m_previewCtrl->GetBuffer());
#endif
    m_previewCtrl->Clear();
    //m_descriptionCtrl->Clear();
    return true;
}

// Shows the given template
bool wxRichTextTableGalleryDialog::ShowCustomTemplateDetails()
{
    if (IsCustomTemplateSelected())
    {
        m_regionsListBox->Clear();
        size_t i;
        for (i = 0; i < m_customTemplate.GetCommands().GetCount(); i++)
            m_regionsListBox->Append(m_customTemplate.GetCommands()[i].m_name);
        if (m_regionsListBox->GetCount() > 0)
            m_regionsListBox->SetSelection(0);
    }
    
    return true;
}

/// Shows the attribute editing dialog and sets the attribute if successful
bool wxRichTextTableGalleryDialog::ShowAttributeEditor(wxRichTextAttr* attr, bool forParagraphAttributes)
{
    wxRichTextSizePage::ShowPositionControls(false);
    wxRichTextSizePage::ShowMinMaxSizeControls(false);
    wxRichTextSizePage::ShowPositionModeControls(false);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowFloatingControls(false);
    wxRichTextSizePage::ShowAlignmentControls(true);
    
    int pages = 0;
    
    if (forParagraphAttributes)
        pages = wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_BULLETS|wxRICHTEXT_FORMAT_INDENTS_SPACING;
    else
        pages = wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;
        
    wxRichTextFormattingDialog formatDlg(pages, this);
    formatDlg.SetStyle(*attr);
    bool success = false;
    if (formatDlg.ShowModal() == wxID_OK)
    {
        (*attr) = formatDlg.GetAttributes();
        success = true;
    }

    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowMinMaxSizeControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);
    wxRichTextSizePage::ShowFloatingAndAlignmentControls(true);
    
    return success;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTableGalleryDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTableGalleryDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTableGalleryDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTableGalleryDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTableGalleryDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTableGalleryDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextTableGalleryDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if ((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization())
        ShowHelp(this);
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextTableGalleryDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization());
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_TEMPLATES
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogTemplatesSelected( wxCommandEvent& event )
{
    if (m_ignoreEvents)
        return;

    ShowTemplate(event.GetSelection());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_MENU
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogMenuClick( wxCommandEvent& event )
{
    wxMenu* menu = new wxMenu;
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_ADD_TEMPLATE, _("Add Template"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_DELETE_TEMPLATE, _("Delete Template"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_EDIT_TEMPLATE, _("Edit Template"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLONE_TEMPLATE, _("Clone Template"));
    menu->AppendSeparator();
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_RESTORE_DEFAULTS, _("Restore Defaults"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLEAR_TEMPLATES, _("Clear All Templates"));
    menu->AppendSeparator();
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_OPEN_GALLERY, _("Open Gallery"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_GALLERY, _("Save Gallery"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_AS_GALLERY, _("Save Gallery As"));
    menu->Append(ID_RICHTEXTTABLEGALLERYDIALOG_MENU_MERGE_GALLERY, _("Merge Gallery"));
    
    wxRect rect = m_menuButton->GetRect();
    
    wxPoint pt = wxPoint(rect.x, rect.y+rect.height+1);
    
    PopupMenu(menu, pt);
    delete menu;    
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_MENU
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogMenuUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnMenuEditTemplate(wxCommandEvent& event)
{
    if (!GetGalleryEditable())
        return;
    
    wxRichTextTableTemplate* templ = GetTemplateSelectionPtr();
    if (templ)
    {
        // May cause problems in wxGTK
        //wxBusyCursor busyCursor;

        int sel = m_templateListBox->GetSelection();
        wxString name = templ->GetName();
        wxRichTextTableTemplateEditor dialog;
        dialog.SetTemplate(*templ);
        dialog.SetTemplateManager(GetTemplateManager());
        dialog.SetStyleSheet(GetStyleSheet());
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            (*templ) = dialog.GetTemplate();
            wxString newName = templ->GetName();
            if (newName != name)
            {
                GetTemplateManager()->GetTemplates().Sort();
                int idx = GetTemplateManager()->GetTemplates().FindByName(newName);
                PopulateTemplateList(idx);
            }
            else
            {
                //if (templ->GetName() != name)
                //    m_templateListBox->SetString(sel, templ->GetName());

                GetTemplateManager()->SetModified(true);
                ShowPreview(*templ);
            }
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuDeleteTemplate(wxCommandEvent& event)
{
    int sel = m_templateListBox->GetSelection();
    if (sel != -1 && GetTemplateSelectionPtr() && GetGalleryEditable())
    {
        wxString name = GetTemplateSelectionPtr()->GetName();
        int ans = wxMessageBox(wxString::Format(_("Are you sure you wish to delete template %s?"), name.c_str()),
            _("Delete Template"), wxYES_NO|wxICON_QUESTION, this);
        if (ans == wxYES)
        {
            GetTemplateManager()->GetTemplates().RemoveTemplate(sel);
            GetTemplateManager()->SetModified(true);
            PopulateTemplateList();
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuAddTemplate(wxCommandEvent& event)
{
    if (GetGalleryEditable())
    {
        // May cause problems in wxGTK
        //wxBusyCursor busyCursor;

        wxRichTextTableTemplateEditor dialog;
        dialog.SetTemplateManager(GetTemplateManager());
        dialog.SetStyleSheet(GetStyleSheet());
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            wxRichTextTableTemplate templ = dialog.GetTemplate();

            GetTemplateManager()->AddTemplate(templ);
            GetTemplateManager()->SetModified(true);

            GetTemplateManager()->GetTemplates().Sort();

            int idx = GetTemplateManager()->GetTemplates().FindByName(templ.GetName());
            PopulateTemplateList(idx);
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuClearTemplates(wxCommandEvent& event)
{
    if (GetGalleryEditable())
    {
        int ans = wxMessageBox(_("Are you sure you wish to delete all templates?"),
            _("Clear Gallery"), wxYES_NO|wxICON_QUESTION, this);
        if (ans == wxYES)
        {
            GetTemplateManager()->GetTemplates().Clear();
            GetTemplateManager()->SetModified(true);
            PopulateTemplateList();
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuRestoreDefaults(wxCommandEvent& event)
{
    if (GetGalleryEditable())
    {
        int ans = wxMessageBox(_("Are you sure you wish to delete any custom templates and restore the gallery to the original settings?"),
            _("Restore Gallery Defaults"), wxYES_NO|wxICON_QUESTION, this);
        if (ans == wxYES)
        {
            GetTemplateManager()->GetTemplates().Clear();
            GetTemplateManager()->AddStandardTemplates();
            GetTemplateManager()->SetModified(true);

            PopulateTemplateList();
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuOpenGallery(wxCommandEvent& event)
{
    if (GetTemplateManager())
    {
        DoSaveIfModified();

        wxString defaultDir = wxPathOnly(GetTemplateManager()->GetFilename());
        wxString filename = wxFileNameFromPath(GetTemplateManager()->GetFilename());
        wxString wildcard = wxT("Gallery files (*.tablegallery)|*.templategallery|All files (*.*)|*.*");
        wxFileDialog dialog(this, _("Open Gallery File"), defaultDir, filename, wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        if (dialog.ShowModal() == wxID_OK)
        {
            wxString path = dialog.GetPath();
            if (GetTemplateManager()->Load(path))
            {
                GetTemplateManager()->SetFilename(path);
                ShowGalleryName();
                PopulateTemplateList();
            }
            else
                wxMessageBox(_("Sorry, could not load this file."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        }
    }
}

void wxRichTextTableGalleryDialog::OnMenuSaveAsGallery(wxCommandEvent& event)
{
    DoSave(true);
}

void wxRichTextTableGalleryDialog::OnMenuSaveGallery(wxCommandEvent& event)
{
    DoSave(false);
}

bool wxRichTextTableGalleryDialog::DoSaveIfModified()
{
    if (GetTemplateManager() && GetTemplateManager()->IsModified())
        return DoSave(false);
    else
        return true;
}

bool wxRichTextTableGalleryDialog::DoSave(bool alwaysShowDialog)
{
    if (GetTemplateManager())
    {
        wxString path = GetTemplateManager()->GetFilename();
        wxString defaultDir = wxPathOnly(GetTemplateManager()->GetFilename());
        wxString filename = wxFileNameFromPath(GetTemplateManager()->GetFilename());

        if (path.IsEmpty() || defaultDir.IsEmpty() || filename.IsEmpty() || alwaysShowDialog)
        {
            wxString wildcard = wxT("Gallery files (*.tablegallery)|*.templategallery|All files (*.*)|*.*");
            wxFileDialog dialog(this, _("Save Gallery File"), defaultDir, filename, wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
            if (dialog.ShowModal() == wxID_OK)
            {
                path = dialog.GetPath();
            }
            else
                return false;
        }

        if (!path.IsEmpty())
        {
            if (GetTemplateManager()->Save(path))
            {
                GetTemplateManager()->SetFilename(path);
                GetTemplateManager()->SetModified(false);
                ShowGalleryName();
                return true;
            }
            else
                wxMessageBox(_("Sorry, could not save this file."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        }
    }
    return false;
}

void wxRichTextTableGalleryDialog::OnMenuMergeGallery(wxCommandEvent& event)
{
    if (GetTemplateManager())
    {
        wxString defaultDir = wxPathOnly(GetTemplateManager()->GetFilename());
        wxString filename;
        wxString wildcard = wxT("Gallery files (*.tablegallery)|*.templategallery|All files (*.*)|*.*");
        wxFileDialog dialog(this, _("Open Gallery File"), defaultDir, filename, wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
        if (dialog.ShowModal() == wxID_OK)
        {
            wxString path = dialog.GetPath();
            wxRichTextTableTemplates newTemplates;
            wxFileInputStream stream(path);
            if (stream.IsOk() && GetTemplateManager()->DoLoad(stream, newTemplates))
            {
                if (GetTemplateManager()->GetTemplates().Merge(newTemplates) > 0)
                {
                    GetTemplateManager()->SetModified(true);
                    PopulateTemplateList();
                }
            }
            else
                wxMessageBox(_("Sorry, could not load this file."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        }
    }
}

void wxRichTextTableGalleryDialog::OnUpdateMenuEditTemplate(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable() && GetTemplateSelectionPtr());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuDeleteTemplate(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable() && GetTemplateSelectionPtr());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuAddTemplate(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuClearTemplates(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuRestoreDefaults(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuOpenGallery(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuSaveGallery(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable() && GetTemplateManager() && GetTemplateManager()->IsModified());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuSaveAsGallery(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

void wxRichTextTableGalleryDialog::OnUpdateMenuMergeGallery(wxUpdateUIEvent& event)
{
    event.Enable(GetGalleryEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextTableGalleryDialog::OnOkClick( wxCommandEvent& event )
{
    UpdateFilter();
#if 0
    if (GetGalleryEditable() && GetTemplateManager() && GetTemplateManager()->IsModified())
        DoSaveIfModified();
#endif

    event.Skip();
}

/*!
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_FILTER_LISTBOX
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogFilterListboxToggled( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        if (m_templateListBox->GetSelection() != -1)
            ShowTemplate(m_templateListBox->GetSelection());
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_DESCRIPTION_BOX_FORMATTING
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogBoxFormattingClick( wxCommandEvent& event )
{
    if (IsCustomTemplateSelected())
    {
        int sel = m_regionsListBox->GetSelection();
        if (sel != -1 && sel < (int) m_customTemplate.GetCommands().GetCount())
        {
            if (ShowAttributeEditor(& (m_customTemplate.GetCommands()[sel].m_cellAttr), false))
            {
                ShowTemplate(m_templateListBox->GetSelection(), false /* don't refresh the regions listbox */);
            }
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_TABLE_BOX_FORMATTING
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogTableBoxFormattingClick( wxCommandEvent& event )
{
    if (IsCustomTemplateSelected())
    {
        if (ShowAttributeEditor(& (m_customTemplate.m_tableAttr), false))
        {
            ShowTemplate(m_templateListBox->GetSelection(), false /* don't refresh the regions listbox */);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_DESCRIPTION_BOX_FORMATTING
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogBoxFormattingUpdate( wxUpdateUIEvent& event )
{
    event.Enable(IsCustomTemplateSelected() && m_regionsListBox->GetSelection() != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogParaFormattingClick( wxCommandEvent& event )
{
    if (IsCustomTemplateSelected())
    {
        int sel = m_regionsListBox->GetSelection();
        if (sel != -1 && sel < (int) m_customTemplate.GetCommands().GetCount())
        {
            if (ShowAttributeEditor(& (m_customTemplate.GetCommands()[sel].m_paragraphFormattingAttr), true))
            {
                ShowTemplate(m_templateListBox->GetSelection(), false /* don't refresh the regions listbox */);
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogParaFormattingUpdate( wxUpdateUIEvent& event )
{
    event.Enable(IsCustomTemplateSelected() && m_regionsListBox->GetSelection() != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogCustomiseClick( wxCommandEvent& event )
{
    if (GetTemplateSelectionPtr())
    {
        m_customTemplate = * GetTemplateSelectionPtr();

        m_ignoreEvents = true;
        m_templateListBox->SetSelection(GetTemplateManager()->GetTemplates().GetCount());
        m_ignoreEvents = false;

        ShowTemplate(GetTemplateManager()->GetTemplates().GetCount());
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE
 */

void wxRichTextTableGalleryDialog::OnRichtexttablegallerydialogCustomiseUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetTemplateSelectionPtr() != NULL);
}

void wxRichTextTableGalleryDialog::OnMenuCloneTemplate(wxCommandEvent& event)
{
    if (GetTemplateSelectionPtr())
    {
        wxRichTextTableTemplate templ = * GetTemplateSelectionPtr();
        
        templ.SetName(wxString(wxT("Copy of ")) + templ.GetName());

        GetTemplateManager()->AddTemplate(templ);
        GetTemplateManager()->GetTemplates().Sort();
        int idx = GetTemplateManager()->GetTemplates().FindByName(templ.GetName());
        GetTemplateManager()->SetModified(true);
        
        PopulateTemplateList(idx);
    }
}

void wxRichTextTableGalleryDialog::OnUpdateMenuCloneTemplate(wxUpdateUIEvent& event)
{
    event.Enable(GetTemplateSelectionPtr() != NULL);
}
