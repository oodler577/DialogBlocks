/////////////////////////////////////////////////////////////////////////////
// Name:        richtextpagesize.cpp
// Purpose:     Manages page size definitions for creating fixed-layout pages.
// Author:      Julian Smart
// Modified by:
// Created:     2013-02-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/valgen.h"
#include "wx/statline.h"
#include "wx/filesys.h"
#include "wx/wfstream.h"
#include "wx/fs_mem.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtextsymboldlg.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/arrimpl.cpp"

#include "variantutils/variantutils.h"
#include "datautils/datautils.h"
#include "uiutils/uiutils.h"
#include "uiutils/colourswatch.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextpagesize.h"

#include "uiutils/buttonsizer_replace.h"

WX_DEFINE_OBJARRAY(wxRichTextPageSizeDefinitionArray);

IMPLEMENT_CLASS(wxRichTextPageSizeDefinition, wxObject)

wxRichTextPageSizeDefinition::wxRichTextPageSizeDefinition(const wxString& name, const wxString& width, const wxString& height,
        const wxString& descr, bool locked)
{
    Init(); m_name = name; m_width = width; m_height = height; m_description = descr; m_locked = locked;
}    

void wxRichTextPageSizeDefinition::Init()
{
    m_locked = false;
    m_enabled = true;
    m_useBackgroundImage = false;
}

void wxRichTextPageSizeDefinition::Copy(const wxRichTextPageSizeDefinition& def)
{
    m_name = def.m_name;
    m_width = def.m_width;
    m_height = def.m_height;
    m_margin = def.m_margin;
    m_description = def.m_description;
    m_locked = def.m_locked;
    m_enabled = def.m_enabled;
    m_useBackgroundImage = def.m_useBackgroundImage;
    m_backgroundImage = def.m_backgroundImage;
}

bool wxRichTextPageSizeDefinition::operator==(const wxRichTextPageSizeDefinition& def) const
{
    return (
    m_name == def.m_name &&
    m_width == def.m_width &&
    m_height == def.m_height &&
    m_margin == def.m_margin &&
    m_description == def.m_description &&
    m_locked == def.m_locked &&
    m_enabled == def.m_enabled &&
    m_useBackgroundImage == def.m_useBackgroundImage &&
    m_backgroundImage == def.m_backgroundImage
        );
}

IMPLEMENT_CLASS(wxRichTextPageSizeManager, wxEvtHandler)

wxRichTextPageSizeManager* wxRichTextPageSizeManager::sm_manager = NULL;

wxRichTextPageSizeManager::~wxRichTextPageSizeManager()
{
    Clear();
    sm_manager = NULL;
}

void wxRichTextPageSizeManager::Init()
{
    sm_manager = this;
    m_modified = false;
}

// Delete all defs
void wxRichTextPageSizeManager::Clear()
{
    m_definitions.Clear();
}

// Remove a def type
void wxRichTextPageSizeManager::RemovePageSizeDefinition(const wxString& name)
{
    int idx = FindPageSizeDefinition(name);
    if (idx != -1)
        m_definitions.RemoveAt(idx);
}

void wxRichTextPageSizeManager::RemovePageSizeDefinition(int idx)
{
    m_definitions.RemoveAt(idx);
}

// Find a def type
int wxRichTextPageSizeManager::FindPageSizeDefinition(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (m_definitions[i].GetName() == name)
            return i;
    }
    return -1;
}

void wxRichTextPageSizeManager::Copy(const wxRichTextPageSizeManager& manager)
{
    m_definitions = manager.m_definitions;
}

int ComparePageSizeDefinitions(wxRichTextPageSizeDefinition** item1, wxRichTextPageSizeDefinition** item2)
{
    wxString str1((*item1)->GetName());
    wxString str2((*item2)->GetName());
    return wxStricmp(str1.c_str(), str2.c_str());
}

void wxRichTextPageSizeManager::Sort()
{
    m_definitions.Sort(ComparePageSizeDefinitions);
}

// Load def definitions
bool wxRichTextPageSizeManager::Load(wxInputStream& stream)
{
    m_definitions.Clear();
    if (!stream.Eof())
    {
        wxDataInputStreamEx dataStream(stream);
        wxDataStreamHelper helper(stream, dataStream);
        wxVariant var;
        int count = 0;
        while (helper.Read(var))
        {
            wxString name(var.GetName());
            if (name == wxT("def-types-count"))
                count = (int) var.GetLong();

            var.MakeNull();
        }
        int i;
        for (i = 0; i < count; i++)
        {
            wxRichTextPageSizeDefinition defType;
            while (helper.Read(var))
            {
                wxString name(var.GetName());
                if (name == wxT("def-type-name"))
                    defType.SetName(var.GetString());
                else if (name == wxT("def-type-width"))
                    defType.SetWidth(var.GetString());
                else if (name == wxT("def-type-height"))
                    defType.SetHeight(var.GetString());
                else if (name == wxT("def-type-margin"))
                    defType.SetMargin(var.GetString());
                else if (name == wxT("def-type-description"))
                    defType.SetDescription(var.GetString());
                else if (name == wxT("def-type-locked"))
                    defType.SetLocked(var.GetBool());
                else if (name == wxT("def-type-enabled"))
                    defType.SetEnabled(var.GetBool());
                else if (name == wxT("def-use-background-image"))
                    defType.SetUseBackgroundImage(var.GetBool());
                else if (name == wxT("def-background-image"))
                {
                    defType.m_backgroundImage.Read(stream);
                }
                
                var.MakeNull();
            }
            m_definitions.Add(defType);
        }
    }
    return true;
}

// Save def definitions
bool wxRichTextPageSizeManager::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((long) m_definitions.GetCount(), wxT("def-types-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        const wxRichTextPageSizeDefinition& defType = m_definitions[i];
        helper.Write(defType.GetName(), wxT("def-type-name"));
        helper.Write(defType.GetWidth(), wxT("def-type-width"));
        helper.Write(defType.GetHeight(), wxT("def-type-height"));
        helper.Write(defType.GetMargin(), wxT("def-type-margin"));
        helper.Write(defType.GetDescription(), wxT("def-type-description"));
        helper.Write(defType.IsLocked(), wxT("def-type-locked"));
        helper.Write(defType.IsEnabled(), wxT("def-type-enabled"));
        helper.Write(defType.GetUseBackgroundImage(), wxT("def-use-background-image"));
        if (defType.m_backgroundImage.Ok())
        {
            helper.Write(wxString(), wxT("def-background-image"));
            defType.m_backgroundImage.Write(stream);
        }

        helper.WriteEnd();
    }
    return true;
}

// Save def definitions
bool wxRichTextPageSizeManager::Save(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return Save(stream);
    else
        return false;
}

// Load def definitions
bool wxRichTextPageSizeManager::Load(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
        return Load(stream);
    else
        return false;
}

// Add all standard definitions
void wxRichTextPageSizeManager::AddStandardDefinitions()
{
    wxRichTextPageSizeDefinition def1(wxTRANSLATE("iPad Lo Res"), wxT("768"), wxT("1024"), _("A suitable single page size for an iPad."));
    def1.SetMargin(wxT("20"));
    AddPageSizeDefinition(def1);

    wxRichTextPageSizeDefinition def2(wxTRANSLATE("iPad Lo Res No Chrome"), wxT("738"), wxT("985"), _("A suitable single page size for an iPad, allowing for Apple Books UI elements."));
    def2.SetMargin(wxT("20"));
    AddPageSizeDefinition(def2);

    wxRichTextPageSizeDefinition def3(wxTRANSLATE("iPad Hi Res"), wxT("1536"), wxT("2048"), _("A suitable single page size for an iPad."));
    def3.SetMargin(wxT("40"));
    AddPageSizeDefinition(def3);

    wxRichTextPageSizeDefinition def4(wxTRANSLATE("iPad Hi Res No Chrome"), wxT("1476"), wxT("1970"), _("A suitable single page size for an iPad, allowing for Apple Books UI elements."));
    def4.SetMargin(wxT("20"));
    AddPageSizeDefinition(def4);
    
    wxRichTextPageSizeDefinition def5(wxTRANSLATE("Kindle Fire Lo Res"), wxT("600"), wxT("1024"), _("A suitable single page size for a Kindle Fire."));
    def5.SetMargin(wxT("20"));
    AddPageSizeDefinition(def5);
}

/*!
 * Specific swatch
 */

class wxPageSizeColourSwatch: public wxColourSwatch
{
public:
    wxPageSizeColourSwatch(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0,
        const wxValidator& validator = wxDefaultValidator):
        wxColourSwatch(parent, id, pos, size, style, validator)
    {
    }
    ~wxPageSizeColourSwatch() {}

    virtual wxString GetBitmapFilename(wxWindow* parent)
    {
        wxRichTextPageSizeDialog* dialog = wxDynamicCast(GetParent(), wxRichTextPageSizeDialog);
        if (dialog)
            return dialog->GetBitmapFilename(parent, this);
        else
            return wxColourSwatch::GetBitmapFilename(parent);
    }
};

/*
 * wxRichTextPageSizeDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextPageSizeDialog, wxScrollingDialog )

wxUICustomization* wxRichTextPageSizeDialog::sm_uiCustomization = NULL;
long               wxRichTextPageSizeDialog::sm_helpId = -1;


/*
 * wxRichTextPageSizeDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextPageSizeDialog, wxScrollingDialog )

////@begin wxRichTextPageSizeDialog event table entries
    EVT_LISTBOX( ID_RICHTEXTPAGESIZEDIALOG_LISTBOX, wxRichTextPageSizeDialog::OnRichtextpagesizedialogListboxSelected )
    EVT_TEXT( ID_RICHTEXTPAGESIZEDIALOG_WIDTH, wxRichTextPageSizeDialog::OnRichtextpagesizedialogWidthTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_WIDTH, wxRichTextPageSizeDialog::OnRichtextpagesizedialogWidthUpdate )
    EVT_TEXT( ID_RICHTEXTPAGESIZEDIALOG_HEIGHT, wxRichTextPageSizeDialog::OnRichtextpagesizedialogHeightTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_HEIGHT, wxRichTextPageSizeDialog::OnRichtextpagesizedialogHeightUpdate )
    EVT_TEXT( ID_RICHTEXTPAGESIZEDIALOG_MARGIN, wxRichTextPageSizeDialog::OnRichtextpagesizedialogMarginTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_MARGIN, wxRichTextPageSizeDialog::OnRichtextpagesizedialogMarginUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_USE_BACKGROUND_IMAGE, wxRichTextPageSizeDialog::OnRichtextpagesizedialogUseBackgroundImageUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_BACKGROUND_IMAGE, wxRichTextPageSizeDialog::OnRichtextpagesizedialogBackgroundImageUpdate )
    EVT_TEXT( ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION, wxRichTextPageSizeDialog::OnRichtextpagesizedialogDescriptionTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION, wxRichTextPageSizeDialog::OnRichtextpagesizedialogDescriptionUpdate )
    EVT_BUTTON( ID_RICHTEXTPAGESIZEDIALOG_ADD, wxRichTextPageSizeDialog::OnRichtextpagesizedialogAddClick )
    EVT_BUTTON( ID_RICHTEXTPAGESIZEDIALOG_DELETE, wxRichTextPageSizeDialog::OnRichtextpagesizedialogDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_DELETE, wxRichTextPageSizeDialog::OnRichtextpagesizedialogDeleteUpdate )
    EVT_BUTTON( ID_RICHTEXTPAGESIZEDIALOG_RESET, wxRichTextPageSizeDialog::OnRichtextpagesizedialogResetClick )
    EVT_UPDATE_UI( ID_RICHTEXTPAGESIZEDIALOG_RESET, wxRichTextPageSizeDialog::OnRichtextpagesizedialogResetUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextPageSizeDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextPageSizeDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextPageSizeDialog::OnHelpUpdate )
////@end wxRichTextPageSizeDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextPageSizeDialog constructors
 */

wxRichTextPageSizeDialog::wxRichTextPageSizeDialog()
{
    Init();
}

wxRichTextPageSizeDialog::wxRichTextPageSizeDialog( wxRichTextPageSizeManager* manager, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(manager, parent, id, caption, pos, size, style);
}


/*
 * wxRichTextPageSizeDialog creator
 */

bool wxRichTextPageSizeDialog::Create( wxRichTextPageSizeManager* manager, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_manager = manager;
    
////@begin wxRichTextPageSizeDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextPageSizeDialog creation
    return true;
}


/*
 * wxRichTextPageSizeDialog destructor
 */

wxRichTextPageSizeDialog::~wxRichTextPageSizeDialog()
{
////@begin wxRichTextPageSizeDialog destruction
////@end wxRichTextPageSizeDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextPageSizeDialog::Init()
{
    m_ignoreUpdates = false;
    m_manager = NULL;
    m_currentItem = -1;
    m_imageBrowserSettings = NULL;
    m_useStandardFileDialog = false;

////@begin wxRichTextPageSizeDialog member initialisation
    m_pageSizeList = NULL;
    m_pageWidth = NULL;
    m_pageHeight = NULL;
    m_pageMargin = NULL;
    m_useBackgroundImageCtrl = NULL;
    m_backgroundColourSwatch = NULL;
    m_descriptionCtrl = NULL;
////@end wxRichTextPageSizeDialog member initialisation
}


/*
 * Control creation for wxRichTextPageSizeDialog
 */

void wxRichTextPageSizeDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextPageSizeDialog content construction
    wxRichTextPageSizeDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&hoose a page size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer6, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_pageSizeListStrings;
    m_pageSizeList = new wxListBox( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(200, 80)), m_pageSizeListStrings, wxLB_SINGLE );
    m_pageSizeList->SetHelpText(_("The available page sizes."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_pageSizeList->SetToolTip(_("The available page sizes."));
    itemBoxSizer6->Add(m_pageSizeList, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer8 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer6->Add(itemFlexGridSizer8, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer8->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_pageWidth = new wxTextCtrl( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_pageWidth->SetHelpText(_("The page width."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_pageWidth->SetToolTip(_("The page width."));
    itemFlexGridSizer8->Add(m_pageWidth, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer8->Add(itemStaticText11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_pageHeight = new wxTextCtrl( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_pageHeight->SetHelpText(_("The page height."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_pageHeight->SetToolTip(_("The page height."));
    itemFlexGridSizer8->Add(m_pageHeight, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Margin:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer8->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_pageMargin = new wxTextCtrl( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_MARGIN, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_pageMargin->SetHelpText(_("The page margin."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_pageMargin->SetToolTip(_("The page margin."));
    itemFlexGridSizer8->Add(m_pageMargin, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_useBackgroundImageCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_USE_BACKGROUND_IMAGE, _("&Background:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useBackgroundImageCtrl->SetValue(false);
    m_useBackgroundImageCtrl->SetHelpText(_("Check to specify a background image."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_useBackgroundImageCtrl->SetToolTip(_("Check to specify a background image."));
    itemFlexGridSizer8->Add(m_useBackgroundImageCtrl, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_backgroundColourSwatch = new wxPageSizeColourSwatch( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_BACKGROUND_IMAGE, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, 37)), wxSWATCH_USE_IMAGEBLOCK );
    m_backgroundColourSwatch->SetHelpText(_("Specify a background image."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_backgroundColourSwatch->SetToolTip(_("Specify a background image."));
    itemFlexGridSizer8->Add(m_backgroundColourSwatch, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer8->Add(itemStaticText17, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, 40)), wxTE_MULTILINE );
    m_descriptionCtrl->SetHelpText(_("About this page size."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("About this page size."));
    itemFlexGridSizer8->Add(m_descriptionCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer8->AddGrowableRow(3);
    itemFlexGridSizer8->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer19, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton20 = new wxButton( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Adds a new page size."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Adds a new page size."));
    itemBoxSizer19->Add(itemButton20, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton21 = new wxButton( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetHelpText(_("Deletes the selected page size."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Deletes the selected page size."));
    itemBoxSizer19->Add(itemButton21, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton22 = new wxButton( itemDialog1, ID_RICHTEXTPAGESIZEDIALOG_RESET, _("&Reset"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Resets the page sizes to the defaults."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Resets the page sizes to the defaults."));
    itemBoxSizer19->Add(itemButton22, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine23 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine23, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer24 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer24, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetHelpText(_("Confirms your changes."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer24->AddButton(itemButton25);

    wxButton* itemButton26 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Cancels your changes."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer24->AddButton(itemButton26);

    wxButton* itemButton27 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextPageSizeDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer24->AddButton(itemButton27);

    itemStdDialogButtonSizer24->Realize();

////@end wxRichTextPageSizeDialog content construction

    m_backgroundColourSwatch->SetSwatchMode(wxSWATCH_MODE_BITMAP);

    FillDefinitionList();
    if (m_manager->GetCount() > 0)
        ShowDefinition(0);
        
    m_pageSizeList->SetFocus();
}

wxString wxRichTextPageSizeDialog::GetBitmapFilename(wxWindow* parent, wxColourSwatch* swatch)
{    
    wxString defaultFilename = swatch->GetFilename();

    if (GetUseStandardFileDialog() || !GetImageBrowserSettings())
    {
        wxString imageDir;
        wxString filter = _("Image Files|*.png;*.gif;*.jpeg;*.jpg;*.tif;*.tiff;*.bmp;*.xpm|All Files|*.*");
        wxFileDialog dialog(parent, _("Browse for Image"), imageDir, wxEmptyString, filter, wxFD_OPEN);
        if (dialog.ShowModal() == wxID_OK)
        {
            return dialog.GetPath();
        }
        else
            return wxEmptyString;
    }
    else
    {
        wxRect rect = GetImageBrowserSettings()->GetImageBrowserRect();
        wxString imageDir = GetImageBrowserSettings()->GetImageDir();
        wxCachedImageBrowserDialog dlg;
        
        dlg.SetHomeFolder(_("Home"), GetImageBrowserSettings()->GetHomeFolder());
        dlg.SetSashSize(GetImageBrowserSettings()->GetImageBrowserSashSize());
        
        dlg.Create(GetImageBrowserSettings()->GetImageCache(), parent, wxID_ANY, _("Select Image"), rect.GetPosition(), rect.GetSize());
        
        if (!defaultFilename.IsEmpty())
            dlg.SetSelection(defaultFilename);
        else
            dlg.SetSelection(imageDir);
        
        int ans = dlg.ShowModal();
        dlg.StoreSettings(* GetImageBrowserSettings());
        if (ans == wxID_OK)
            return dlg.GetSelection();
        else
            return wxEmptyString;
    }
}

/*
 * Should we show tooltips?
 */

bool wxRichTextPageSizeDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

bool wxRichTextPageSizeDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    return true;
}

bool wxRichTextPageSizeDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    SaveCurrentDefinition();

    return true;
}

void wxRichTextPageSizeDialog::FillDefinitionList()
{
    if (!m_manager)
        return;

    m_ignoreUpdates = true;

    m_pageSizeList->Clear();
    int i;
    for (i = 0; i < m_manager->GetCount(); i++)
    {
        wxRichTextPageSizeDefinition* def = m_manager->GetPageSizeDefinition(i);
        wxString name = wxGetTranslation(def->GetName());
        wxString w = def->GetWidth();
        wxString h = def->GetHeight();
        wxString text = wxString::Format(wxT("%s (%s x %s)"), name.c_str(), w.c_str(), h.c_str());
        m_pageSizeList->Append(text);
    }

    m_currentItem = -1;

    m_ignoreUpdates = false;
}

bool wxRichTextPageSizeDialog::SaveCurrentDefinition()
{
    wxRichTextPageSizeDefinition* def = GetSelectedDefinition();
    if (def)
    {
        if (def->GetWidth() != m_pageWidth->GetValue())
        {
            def->SetWidth(m_pageWidth->GetValue());
            m_manager->SetModified(true);
        }
        if (def->GetHeight() != m_pageHeight->GetValue())
        {
            def->SetHeight(m_pageHeight->GetValue());
            m_manager->SetModified(true);
        }
        if (def->GetMargin() != m_pageMargin->GetValue())
        {
            def->SetMargin(m_pageMargin->GetValue());
            m_manager->SetModified(true);
        }
        if (def->GetUseBackgroundImage() != m_useBackgroundImageCtrl->GetValue())
        {
            def->SetUseBackgroundImage(m_useBackgroundImageCtrl->GetValue());
            m_manager->SetModified(true);
        }
        if (!(def->GetBackgroundImage() == m_backgroundColourSwatch->GetImageBlock()))
        {
            def->SetBackgroundImage(m_backgroundColourSwatch->GetImageBlock());
        }
        if (def->GetDescription() != m_descriptionCtrl->GetValue())
        {
            def->SetDescription(m_descriptionCtrl->GetValue());
            m_manager->SetModified(true);
        }
    }

    return true;
}

bool wxRichTextPageSizeDialog::ShowDefinition(int i)
{
    SaveCurrentDefinition();

    m_ignoreUpdates = true;
    if (i == -1)
    {
        m_pageWidth->Clear();
        m_pageHeight->Clear();
        m_pageMargin->Clear();
        m_descriptionCtrl->Clear();
        m_useBackgroundImageCtrl->SetValue(false);
        m_backgroundColourSwatch->SetBitmap(wxEmptyString, wxNullBitmap);
        m_backgroundColourSwatch->Refresh();
        m_currentItem = -1;
    }
    else
    {
        if (m_pageSizeList->GetSelection() != i)
            m_pageSizeList->SetSelection(i);

        m_currentItem = i;

        wxRichTextPageSizeDefinition* def = m_manager->GetPageSizeDefinition(i);
        if (def)
        {
            m_pageWidth->SetValue(def->GetWidth());
            m_pageHeight->SetValue(def->GetHeight());
            m_pageMargin->SetValue(def->GetMargin());
            m_useBackgroundImageCtrl->SetValue(def->GetUseBackgroundImage());
            if (def->m_backgroundImage.Ok())
            {
                m_backgroundColourSwatch->SetImageBlock(def->m_backgroundImage);
                wxImage image;
                if (m_backgroundColourSwatch->GetImageBlock().Load(image))
                {
                    wxBitmap bitmap = wxBitmap(image);
                    m_backgroundColourSwatch->SetBitmap(wxEmptyString, bitmap);
                }
                else
                    m_backgroundColourSwatch->SetBitmap(wxEmptyString, wxNullBitmap);
                m_backgroundColourSwatch->Refresh();                    
            }
            else
            {
                m_backgroundColourSwatch->SetBitmap(wxEmptyString, wxNullBitmap);
                m_backgroundColourSwatch->Refresh();
            }
                
            m_backgroundColourSwatch->Refresh();
            m_descriptionCtrl->SetValue(wxGetTranslation(def->GetDescription()));
        }
    }
    m_ignoreUpdates = false;

    return true;
}

wxRichTextPageSizeDefinition* wxRichTextPageSizeDialog::GetSelectedDefinition() const
{
    int sel = m_currentItem;
    if (sel != -1 && sel < m_manager->GetCount())
    {
        wxRichTextPageSizeDefinition* def = m_manager->GetPageSizeDefinition((size_t) sel);
        return def;
    }

    return NULL;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextPageSizeDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextPageSizeDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextPageSizeDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextPageSizeDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextPageSizeDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextPageSizeDialog icon retrieval
}


/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTPAGESIZEDIALOG_LISTBOX
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogListboxSelected( wxCommandEvent& WXUNUSED(event) )
{
    if (m_ignoreUpdates)
        return;
    ShowDefinition(m_pageSizeList->GetSelection());
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_ADD
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogAddClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString text = wxGetTextFromUser(_("Name:"), _("Add Item"), wxEmptyString, this);
    if (!text.IsEmpty())
    {
        if (m_manager->FindPageSizeDefinition(text) != -1 || m_manager->FindPageSizeDefinition(wxGetTranslation(text)) != -1)
        {
            wxMessageBox(_("Sorry, this name has already been used."), wxTheApp->GetAppName(), wxICON_INFORMATION|wxOK, this);
            return;
        }

        wxRichTextPageSizeDefinition def(text, wxT("1000"), wxT("1000"));
        m_manager->AddPageSizeDefinition(def);
        m_manager->SetModified(true);

        SaveCurrentDefinition();
        FillDefinitionList();
        ShowDefinition(m_manager->GetCount()-1);
    }
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_DELETE
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogDeleteClick( wxCommandEvent& WXUNUSED(event) )
{
    wxRichTextPageSizeDefinition* def = GetSelectedDefinition();
    if (def)
    {
        wxString name = def->GetName();
        int ans = wxMessageBox(wxString::Format(_("Are you sure you want to delete %s?"), name.c_str()), wxTheApp->GetAppName(), wxICON_QUESTION|wxYES_NO, this);
        if (ans == wxNO)
            return;
        int currentDef = m_currentItem;
        ShowDefinition(-1);
        m_manager->RemovePageSizeDefinition(currentDef);
        m_manager->SetModified(true);
        FillDefinitionList();
        if (m_manager->GetCount() > 0)
            ShowDefinition(0);
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_DELETE
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_RESET
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogResetClick( wxCommandEvent& WXUNUSED(event) )
{
    int ans = wxMessageBox(_("Are you sure you want to reset all page sizes?"), wxTheApp->GetAppName(), wxICON_QUESTION|wxYES_NO, this);
    if (ans == wxNO)
        return;

    ShowDefinition(-1);
    m_manager->Clear();
    m_manager->AddStandardDefinitions();
    m_manager->SetModified(true);
    FillDefinitionList();
    if (m_manager->GetCount() > 0)
        ShowDefinition(0);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_RESET
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogResetUpdate( wxUpdateUIEvent& event )
{
    event.Enable(true);
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogWidthTextUpdated( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH in wxRichTextPageSizeDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH in wxRichTextPageSizeDialog. 
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogHeightTextUpdated( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT in wxRichTextPageSizeDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT in wxRichTextPageSizeDialog. 
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogDescriptionTextUpdated( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION in wxRichTextPageSizeDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION in wxRichTextPageSizeDialog. 
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogDescriptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogWidthUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogHeightUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogMarginUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogMarginTextUpdated( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN in wxRichTextPageSizeDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN in wxRichTextPageSizeDialog. 
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextPageSizeDialog::OnOkClick( wxCommandEvent& event )
{
#if 0
    if (m_highlightNameCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a name for this item."), _("Highlight Properties"), wxOK|wxICON_INFORMATION, this);
        return;
    }
#endif

    event.Skip();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextPageSizeDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextPageSizeDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_USE_BACKGROUND_IMAGE
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogUseBackgroundImageUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_BACKGROUND_IMAGE
 */

void wxRichTextPageSizeDialog::OnRichtextpagesizedialogBackgroundImageUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentItem != -1 && m_useBackgroundImageCtrl->GetValue());
}
