/////////////////////////////////////////////////////////////////////////////
// Name:        richtexttagpropertiespage.h
// Purpose:     For editing the main properties of a tag object.
// Author:      Julian Smart
// Modified by: 
// Created:     09/11/2013 19:29:39
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "wx/richtext/richtextformatdlg.h"
#include "richtextutils/richtexttagpropertiespage.h"
#include "richtextutils/richtextutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextTagPropertiesPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTagPropertiesPage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextTagPropertiesPage)

/*
 * wxRichTextTagPropertiesPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTagPropertiesPage, wxRichTextDialogPage )

////@begin wxRichTextTagPropertiesPage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_DESCRIPTION, wxRichTextTagPropertiesPage::OnRichtextTagPropertiesUpdateDescription )
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_STYLE, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesStyleUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_DISPLAY_MODE, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDisplayModeUpdate )
    EVT_BUTTON( ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesSetAttributesClick )
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesSetAttributesUpdate )
    EVT_BUTTON( ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesClearAttributesClick )
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesClearAttributesUpdate )
    EVT_BUTTON( ID_RICHTEXTTAGPROPERTIES_DELETE_TAG, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDeleteTagClick )
    EVT_UPDATE_UI( ID_RICHTEXTTAGPROPERTIES_DELETE_TAG, wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDeleteTagUpdate )
////@end wxRichTextTagPropertiesPage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextTagPropertiesPage constructors
 */

wxRichTextTagPropertiesPage::wxRichTextTagPropertiesPage()
{
    Init();
}

wxRichTextTagPropertiesPage::wxRichTextTagPropertiesPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextPicturePage creator
 */

bool wxRichTextTagPropertiesPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    return true;
}


/*
 * wxRichTextTagPropertiesPage destructor
 */

wxRichTextTagPropertiesPage::~wxRichTextTagPropertiesPage()
{
////@begin wxRichTextTagPropertiesPage destruction
////@end wxRichTextTagPropertiesPage destruction
}


/*
 * Member initialisation
 */

void wxRichTextTagPropertiesPage::Init()
{
    m_readOnly = false;
    m_uiOptions = 0;
    m_styleSheet = NULL;

////@begin wxRichTextTagPropertiesPage member initialisation
    m_staticTOCHeader = NULL;
    m_flexGridSizer = NULL;
    m_objectNameCtrl = NULL;
    m_htmlTagNameLabel = NULL;
    m_htmlTagNameCtrl = NULL;
    m_descriptionLabel = NULL;
    m_descriptionCtrl = NULL;
    m_styleLabel = NULL;
    m_styleCtrl = NULL;
    m_displayModeLabel = NULL;
    m_displayModeCtrl = NULL;
    m_appearanceLabel = NULL;
    m_appearanceSizer = NULL;
    m_setAttributesCtrl = NULL;
    m_clearAttributesCtrl = NULL;
    m_attributesPreviewCtrl = NULL;
    m_deleteTag = NULL;
////@end wxRichTextTagPropertiesPage member initialisation
}


/*
 * Control creation for wxRichTextPicturePage
 */

void wxRichTextTagPropertiesPage::CreateControls()
{    
////@begin wxRichTextTagPropertiesPage content construction
    wxRichTextTagPropertiesPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Object properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_objectNameCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_OBJECT_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, -1)), wxTE_READONLY );
    m_objectNameCtrl->SetHelpText(_("The object name."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_objectNameCtrl->SetToolTip(_("The object name."));
    m_flexGridSizer->Add(m_objectNameCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_htmlTagNameLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Tag name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_htmlTagNameLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_htmlTagNameCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_TAG_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, -1)), wxTE_READONLY );
    m_htmlTagNameCtrl->SetHelpText(_("The HTML tag for this object."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_htmlTagNameCtrl->SetToolTip(_("The HTML tag for this object."));
    m_flexGridSizer->Add(m_htmlTagNameCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_descriptionLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_descriptionLabel, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, 37)), wxTE_MULTILINE );
    m_descriptionCtrl->SetHelpText(_("A description of this kind of object."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("A description of this kind of object."));
    m_flexGridSizer->Add(m_descriptionCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_styleLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Style:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_styleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_styleCtrlStrings;
    m_styleCtrl = new wxComboBox( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, -1)), m_styleCtrlStrings, wxCB_DROPDOWN );
    m_styleCtrl->SetHelpText(_("An optional style."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_styleCtrl->SetToolTip(_("An optional style."));
    m_flexGridSizer->Add(m_styleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_displayModeLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Display &mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_displayModeLabel->Show(false);
    m_flexGridSizer->Add(m_displayModeLabel, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_displayModeCtrlStrings;
    m_displayModeCtrlStrings.Add(_("(auto)"));
    m_displayModeCtrlStrings.Add(_("Display tag name only"));
    m_displayModeCtrlStrings.Add(_("Show all valid properties"));
    m_displayModeCtrl = new wxChoice( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_DISPLAY_MODE, wxDefaultPosition, wxDefaultSize, m_displayModeCtrlStrings, 0 );
    m_displayModeCtrl->SetStringSelection(_("(auto)"));
    m_displayModeCtrl->SetHelpText(_("How the tag will be shown."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_displayModeCtrl->SetToolTip(_("How the tag will be shown."));
    m_displayModeCtrl->Show(false);
    m_flexGridSizer->Add(m_displayModeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_appearanceLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Appearance:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_appearanceLabel, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_appearanceSizer = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(m_appearanceSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxVERTICAL);
    m_appearanceSizer->Add(itemBoxSizer20, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_setAttributesCtrl = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES, _("&Set"), wxDefaultPosition, wxDefaultSize, 0 );
    m_setAttributesCtrl->SetHelpText(_("Changes the tag appearance."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_setAttributesCtrl->SetToolTip(_("Changes the tag appearance."));
    itemBoxSizer20->Add(m_setAttributesCtrl, 0, wxGROW|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_clearAttributesCtrl = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES, _("&Reset"), wxDefaultPosition, wxDefaultSize, 0 );
    m_clearAttributesCtrl->SetHelpText(_("Resets the tag attributes to its defaults."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_clearAttributesCtrl->SetToolTip(_("Resets the tag attributes to its defaults."));
    itemBoxSizer20->Add(m_clearAttributesCtrl, 0, wxGROW|wxLEFT|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_attributesPreviewCtrl = new wxRichTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_ATTRIBUTES_PREVIEW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(80, 18)), wxTE_READONLY|wxWANTS_CHARS );
    m_appearanceSizer->Add(m_attributesPreviewCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_deleteTag = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTTAGPROPERTIES_DELETE_TAG, _("&Delete Object"), wxDefaultPosition, wxDefaultSize, 0 );
    m_deleteTag->SetHelpText(_("Deletes the start and end tags."));
    if (wxRichTextTagPropertiesPage::ShowToolTips())
        m_deleteTag->SetToolTip(_("Deletes the start and end tags."));
    m_flexGridSizer->Add(m_deleteTag, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

    // Set validators
    m_objectNameCtrl->SetValidator( wxGenericValidator(& m_data.m_name) );
    m_htmlTagNameCtrl->SetValidator( wxGenericValidator(& m_data.m_tagName) );
    m_descriptionCtrl->SetValidator( wxGenericValidator(& m_data.m_description) );
    m_styleCtrl->SetValidator( wxGenericValidator(& m_data.m_style) );
////@end wxRichTextTagPropertiesPage content construction

    m_objectNameCtrl->SetFocus();
}

// Set this to determine UI options.
void wxRichTextTagPropertiesPage::SetUIOptions(int options)
{
    m_uiOptions = options;

    if (!GetSizer())
        return;

    if ((GetUIOptions() & UI_ShowTagName) == 0)
    {
        m_flexGridSizer->Show(m_htmlTagNameLabel, false);
        m_flexGridSizer->Show(m_htmlTagNameCtrl, false);
    }

    if ((GetUIOptions() & (UI_ShowDescriptionEditable|UI_ShowDescriptionReadOnly)) == 0)
    {
        m_flexGridSizer->Show(m_descriptionLabel, false);
        m_flexGridSizer->Show(m_descriptionCtrl, false);
    }

    if ((GetUIOptions() & UI_ShowStyle) == 0)
    {
        m_flexGridSizer->Show(m_styleLabel, false);
        m_flexGridSizer->Show(m_styleCtrl, false);
    }

    if ((GetUIOptions() & UI_ShowAttributes) == 0)
    {
        m_flexGridSizer->Show(m_appearanceLabel, false);
        m_flexGridSizer->Show(m_appearanceSizer, false);
    }

    if ((GetUIOptions() & UI_ShowDisplayMode) == 0)
    {
        m_flexGridSizer->Show(m_displayModeLabel, false);
        m_flexGridSizer->Show(m_displayModeCtrl, false);
    }

    if ((GetUIOptions() & UI_ShowDeleteTag) == 0)
    {
        m_flexGridSizer->Show(m_deleteTag, false);
    }

    if (GetSizer())
    {
        Layout();
    }
}

/*
 * Should we show tooltips?
 */

bool wxRichTextTagPropertiesPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextTagPropertiesPage::TransferDataToWindow()
{
    if (m_styleSheet && ((GetUIOptions() & UI_ShowStyle) != 0))
    {
        wxArrayString names;
        RichTextUtilities::GetParagraphStyleNames(m_styleSheet, names);
        RichTextUtilities::GetCharacterStyleNames(m_styleSheet, names);
        RichTextUtilities::GetBoxStyleNames(m_styleSheet, names);

        m_styleCtrl->Freeze();
        m_styleCtrl->Append(names);
        m_styleCtrl->Thaw();
    }

    if (m_displayModeCtrl)
    {
        if (m_data.m_displayMode == wxRichTextFieldTypeSpecialObject::DisplayMode_NameAndValue)
            m_displayModeCtrl->SetSelection(2);
        else if (m_data.m_displayMode == wxRichTextFieldTypeSpecialObject::DisplayMode_Name)
            m_displayModeCtrl->SetSelection(1);
        else
            m_displayModeCtrl->SetSelection(0);
    }

    wxRichTextDialogPage::TransferDataToWindow();
    
    if ((GetUIOptions() & UI_ShowAttributes) != 0)
        UpdatePreview();

#if 0    
    if (m_info)
    {
        m_idCtrl->SetValue(m_info->m_id);
        m_classCtrl->SetValue(m_info->m_class);
        m_svgCtrl->SetValue(m_info->m_svg);
        m_altTextCtrl->SetValue(m_info->m_altText);
    }
#endif

    return true;
}

bool wxRichTextTagPropertiesPage::TransferDataFromWindow()
{
    wxRichTextDialogPage::TransferDataFromWindow();

    if (m_displayModeCtrl)
    {
        if (m_displayModeCtrl->GetSelection() == 2)
            m_data.m_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_NameAndValue;
        else if (m_displayModeCtrl->GetSelection() == 1)
            m_data.m_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_Name;
        else
            m_data.m_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_Auto;
    }

#if 0    
    if (m_info)
    {
        m_info->m_id = m_idCtrl->GetValue();
        m_info->m_class = m_classCtrl->GetValue();
        m_info->m_svg = m_svgCtrl->GetValue();
        m_info->m_altText = m_altTextCtrl->GetValue();
    }
#endif    
    return true;
}

void wxRichTextTagPropertiesPage::UpdatePreview()
{
    TransferDataFromWindow();
    
#ifdef wxHAVE_RICHTEXT2
    m_attributesPreviewCtrl->SetFocusObject(& m_attributesPreviewCtrl->GetBuffer());
#endif
    m_attributesPreviewCtrl->Clear();
    
    wxString symbol = m_data.GetName();

    wxRichTextAttr attr = m_data.GetTagAttributes();
    if (symbol.IsEmpty())
        symbol = wxT("ABCdef");

#ifdef wxHAVE_RICHTEXT2
    {
        if (!attr.GetTextBoxAttr().IsDefault())
        {
            wxRichTextBox* box = m_attributesPreviewCtrl->WriteTextBox(attr);
            box->GetParent()->GetAttributes().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
            m_attributesPreviewCtrl->SetFocusObject(box);
        }

        // Also serve to ensure this gets applied as a paragraph style, so
        // borders show.
        attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
        attr.SetParagraphSpacingAfter(0);
        attr.SetParagraphSpacingBefore(0);

        wxRichTextAttr paraAttr(attr);
        paraAttr.GetTextBoxAttr().Reset();

        // Have to draw the text on its own if we have box attributes,
        // since they must be drawn around the whole paragraph.
        m_attributesPreviewCtrl->WriteText(symbol);
        m_attributesPreviewCtrl->SetStyle(0, symbol.Length()+1, paraAttr);

        m_attributesPreviewCtrl->SetFocusObject(NULL);
    }
#else
    if (!symbol.IsEmpty())
    {    
        m_attributesPreviewCtrl->SetValue(symbol);
        m_attributesPreviewCtrl->SetStyle(0, symbol.Length()+1, attr);
    }
#endif

#if 0
    // Also serve to ensure this gets applied as a paragraph style, so
    // borders show.
    attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    attr.SetParagraphSpacingAfter(0);
    attr.SetParagraphSpacingBefore(0);
    attr.GetTextBoxAttr().GetPadding().GetTop().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    attr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    attr.GetTextBoxAttr().GetPadding().GetRight().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    attr.GetTextBoxAttr().GetPadding().GetBottom().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);

    // Have to draw the text on its own if we have box attributes,
    // since they must be drawn around the whole paragraph.
    if (symbol.IsEmpty())
        symbol = wxT("ABCdef");
    m_attributesPreviewCtrl->SetValue(symbol);
    m_attributesPreviewCtrl->SetStyle(0, symbol.Length()+1, attr);
#endif
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextTagPropertiesPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTagPropertiesPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTagPropertiesPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextTagPropertiesPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTagPropertiesPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTagPropertiesPage icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_ID
 */

void wxRichTextTagPropertiesPage::OnRichtextTagPropertiesUpdateDescription( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && ((GetUIOptions() & UI_ShowDescriptionEditable) != 0));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesSetAttributesClick( wxCommandEvent& event )
{
    int pages = wxRICHTEXT_FORMAT_FONT;
#ifdef wxHAVE_RICHTEXT2
    pages |= wxRICHTEXT_FORMAT_BORDERS;
#endif
    wxRichTextFormattingDialog formatDlg(pages, wxGetTopLevelParent(this), _("Attributes"));
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(m_data.GetTagAttributes());
    
    if (formatDlg.ShowModal() == wxID_OK)
    {
        m_data.SetTagAttributes(formatDlg.GetAttributes());
        
        UpdatePreview();
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesSetAttributesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && ((GetUIOptions() & UI_ShowAttributes) != 0));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesClearAttributesClick( wxCommandEvent& event )
{
    m_data.SetTagAttributes(wxRichTextHTMLElementTemplate::GetStandardTagAttributes());
    
    UpdatePreview();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesClearAttributesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && ((GetUIOptions() & UI_ShowAttributes) != 0) && !m_data.GetTagAttributes().IsDefault());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_STYLE
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && ((GetUIOptions() & UI_ShowStyle) != 0));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_DISPLAY_MODE
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDisplayModeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_DELETE_TAG
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDeleteTagClick( wxCommandEvent& event )
{
    wxDialog* dialog = wxDynamicCast(wxGetTopLevelParent(this), wxDialog);
    if (dialog)
        dialog->EndModal(ID_RICHTEXTTAGPROPERTIES_DELETE_TAG);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_DELETE_TAG
 */

void wxRichTextTagPropertiesPage::OnRichtexttagpropertiesDeleteTagUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#endif
    // wxHAVE_RICHTEXT2
