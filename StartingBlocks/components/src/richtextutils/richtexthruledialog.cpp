/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthruledialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/09/2010 10:07:47
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtexthruledialog.h"
#include "uiutils/colourswatch.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextHRuleDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextHRuleDialog, wxScrollingDialog )

wxUICustomization* wxRichTextHRuleDialog::sm_uiCustomization = NULL;
long               wxRichTextHRuleDialog::sm_helpId = -1;

/*
 * wxRichTextHRuleDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextHRuleDialog, wxScrollingDialog )

////@begin wxRichTextHRuleDialog event table entries
    EVT_BUTTON( wxID_HELP, wxRichTextHRuleDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextHRuleDialog::OnHelpUpdate )
////@end wxRichTextHRuleDialog event table entries

    EVT_COLOUR_SWATCH_CHANGED(ID_RICHTEXTHRULE_COLOUR, wxRichTextHRuleDialog::OnColourSwatchChanged)
    EVT_COLOUR_SWATCH_CHANGED(ID_RICHTEXTHRULE_BACKGROUND_COLOUR, wxRichTextHRuleDialog::OnBackgroundColourSwatchChanged)
END_EVENT_TABLE()


/*
 * wxRichTextHRuleDialog constructors
 */

wxRichTextHRuleDialog::wxRichTextHRuleDialog()
{
    Init();
}

wxRichTextHRuleDialog::wxRichTextHRuleDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextHRuleDialog creator
 */

bool wxRichTextHRuleDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextHRuleDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextHRuleDialog creation
    return true;
}


/*
 * wxRichTextHRuleDialog destructor
 */

wxRichTextHRuleDialog::~wxRichTextHRuleDialog()
{
////@begin wxRichTextHRuleDialog destruction
////@end wxRichTextHRuleDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextHRuleDialog::Init()
{
////@begin wxRichTextHRuleDialog member initialisation
    m_styleCtrl = NULL;
    m_alignmentCtrl = NULL;
    m_widthCtrl = NULL;
    m_heightCtrl = NULL;
    m_colourCheckBox = NULL;
    m_colourCtrl = NULL;
    m_boxHeightCtrl = NULL;
    m_backgroundColourCheckBox = NULL;
    m_backgroundColourCtrl = NULL;
    m_customCSSCtrl = NULL;
////@end wxRichTextHRuleDialog member initialisation
}


/*
 * Control creation for wxRichTextHRuleDialog
 */

void wxRichTextHRuleDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextHRuleDialog content construction
    wxRichTextHRuleDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Support for horizontal rule properties is dependent on export format and properties will not show in the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->Wrap(wxDLG_UNIT(itemDialog1, wxSize(233, -1)).x);
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxGROW|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Basic properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine8 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer6->Add(itemStaticLine8, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer9 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_styleCtrlStrings;
    m_styleCtrlStrings.Add(_("Solid"));
    m_styleCtrlStrings.Add(_("Shaded"));
    m_styleCtrlStrings.Add(_("Default"));
    m_styleCtrlStrings.Add(_("No Border"));
    m_styleCtrlStrings.Add(_("Dotted"));
    m_styleCtrlStrings.Add(_("Dashed"));
    m_styleCtrlStrings.Add(_("Double"));
    m_styleCtrlStrings.Add(_("Groove"));
    m_styleCtrlStrings.Add(_("Ridge"));
    m_styleCtrlStrings.Add(_("Inset"));
    m_styleCtrlStrings.Add(_("Outset"));
    m_styleCtrl = new wxChoice( itemDialog1, ID_RICHTEXTHRULE_STYLE, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), m_styleCtrlStrings, 0 );
    m_styleCtrl->SetStringSelection(_("Default"));
    m_styleCtrl->SetHelpText(_("The style of rule."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_styleCtrl->SetToolTip(_("The style of rule."));
    itemFlexGridSizer9->Add(m_styleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Alignment:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_alignmentCtrlStrings;
    m_alignmentCtrlStrings.Add(_("Left"));
    m_alignmentCtrlStrings.Add(_("Centre"));
    m_alignmentCtrlStrings.Add(_("Right"));
    m_alignmentCtrl = new wxChoice( itemDialog1, ID_RICHTEXTHRULE_ALIGNMENT, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), m_alignmentCtrlStrings, 0 );
    m_alignmentCtrl->SetStringSelection(_("Left"));
    m_alignmentCtrl->SetHelpText(_("The rule alignment."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_alignmentCtrl->SetToolTip(_("The rule alignment."));
    itemFlexGridSizer9->Add(m_alignmentCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer9->Add(itemBoxSizer15, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_widthCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTHRULE_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), 0 );
    m_widthCtrl->SetHelpText(_("Line width in percentage, cm, in, or px."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_widthCtrl->SetToolTip(_("Line width in percentage, cm, in, or px."));
    itemBoxSizer15->Add(m_widthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer15->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer15->Add(itemStaticText18, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_heightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTHRULE_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), 0 );
    m_heightCtrl->SetHelpText(_("Line height in cm, in or px."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_heightCtrl->SetToolTip(_("Line height in cm, in or px."));
    itemBoxSizer15->Add(m_heightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_colourCheckBox = new wxCheckBox( itemDialog1, ID_RICHTEXTHRULE_COLOUR_CHECKBOX, _("C&olour:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_colourCheckBox->SetValue(false);
    m_colourCheckBox->SetHelpText(_("Check to include a rule border colour."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_colourCheckBox->SetToolTip(_("Check to include a rule border colour."));
    itemFlexGridSizer9->Add(m_colourCheckBox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_colourCtrl = new wxColourSwatch( itemDialog1, ID_RICHTEXTHRULE_COLOUR, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 12)), wxBORDER_THEME );
    m_colourCtrl->SetHelpText(_("The rule border colour."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_colourCtrl->SetToolTip(_("The rule border colour."));
    itemFlexGridSizer9->Add(m_colourCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer9->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer22, 0, wxGROW|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText23 = new wxStaticText( itemDialog1, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText23, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine24 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer22->Add(itemStaticLine24, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer25 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer25, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText26 = new wxStaticText( itemDialog1, wxID_STATIC, _("B&ox height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText26, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_boxHeightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTHRULE_BOX_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), 0 );
    m_boxHeightCtrl->SetHelpText(_("The height of the rule box. Leave blank for simple rules."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_boxHeightCtrl->SetToolTip(_("The height of the rule box. Leave blank for simple rules."));
    itemFlexGridSizer25->Add(m_boxHeightCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_backgroundColourCheckBox = new wxCheckBox( itemDialog1, ID_RICHTEXTHRULE_BACKGROUND_COLOUR_CHECKBOX, _("&Background colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_backgroundColourCheckBox->SetValue(false);
    m_backgroundColourCheckBox->SetHelpText(_("Check to include a background colour."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_backgroundColourCheckBox->SetToolTip(_("Check to include a background colour."));
    itemFlexGridSizer25->Add(m_backgroundColourCheckBox, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_backgroundColourCtrl = new wxColourSwatch( itemDialog1, ID_RICHTEXTHRULE_BACKGROUND_COLOUR, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 12)), wxBORDER_THEME );
    m_backgroundColourCtrl->SetHelpText(_("The rule background colour. Only used if the box height is specified."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_backgroundColourCtrl->SetToolTip(_("The rule background colour. Only used if the box height is specified."));
    itemFlexGridSizer25->Add(m_backgroundColourCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText30 = new wxStaticText( itemDialog1, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText30, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl31 = new wxTextCtrl( itemDialog1, ID_RICHTEXTHRULE_CLASS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), 0 );
    itemTextCtrl31->SetHelpText(_("Optional CSS class."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        itemTextCtrl31->SetToolTip(_("Optional CSS class."));
    itemFlexGridSizer25->Add(itemTextCtrl31, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText32 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&ustom CSS:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText32, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_customCSSCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTHRULE_CUSTOM_CSS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, 37)), wxTE_MULTILINE|wxTE_RICH2 );
    m_customCSSCtrl->SetHelpText(_("For HTML formats, CSS entered here will be used in place of specified properties."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        m_customCSSCtrl->SetToolTip(_("For HTML formats, CSS entered here will be used in place of specified properties."));
    itemFlexGridSizer25->Add(m_customCSSCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer25->AddGrowableRow(2);
    itemFlexGridSizer25->AddGrowableCol(1);

    wxStaticLine* itemStaticLine34 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine34, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer35 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer35, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton36 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton36->SetDefault();
    itemButton36->SetHelpText(_("Confirms your changes."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        itemButton36->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer35->AddButton(itemButton36);

    wxButton* itemButton37 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton37->SetHelpText(_("Cancels your changes."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        itemButton37->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer35->AddButton(itemButton37);

    wxButton* itemButton38 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton38->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextHRuleDialog::ShowToolTips())
        itemButton38->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer35->AddButton(itemButton38);

    itemStdDialogButtonSizer35->Realize();

    // Set validators
    m_styleCtrl->SetValidator( wxGenericValidator(& m_info.m_style) );
    m_alignmentCtrl->SetValidator( wxGenericValidator(& m_info.m_alignment) );
    m_widthCtrl->SetValidator( wxGenericValidator(& m_info.m_width) );
    m_heightCtrl->SetValidator( wxGenericValidator(& m_info.m_height) );
    m_colourCtrl->SetValidator( wxColourSwatchValidator(& m_info.m_colour) );
    m_boxHeightCtrl->SetValidator( wxGenericValidator(& m_info.m_boxHeight) );
    m_backgroundColourCtrl->SetValidator( wxColourSwatchValidator(& m_info.m_backgroundColour) );
    itemTextCtrl31->SetValidator( wxGenericValidator(& m_info.m_class) );
    m_customCSSCtrl->SetValidator( wxGenericValidator(& m_info.m_customCSS) );
////@end wxRichTextHRuleDialog content construction

    m_styleCtrl->SetFocus();
}

bool wxRichTextHRuleDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    if (m_colourCheckBox->GetValue())
    {
        if (!m_info.m_colour.IsEmpty() && m_info.m_colour[0] != wxT('#'))
            m_info.m_colour = wxT("#") + m_info.m_colour;
    }
    else
        m_info.m_colour = wxEmptyString;

    if (m_backgroundColourCheckBox->GetValue())
    {
        if (!m_info.m_backgroundColour.IsEmpty() && m_info.m_backgroundColour[0] != wxT('#'))
            m_info.m_backgroundColour = wxT("#") + m_info.m_backgroundColour;
    }
    else
        m_info.m_backgroundColour = wxEmptyString;
        
    return true;
}

bool wxRichTextHRuleDialog::TransferDataToWindow()
{
    if (!m_info.m_colour.IsEmpty() && m_info.m_colour[0] == wxT('#'))
        m_info.m_colour = m_info.m_colour.Mid(1);

    if (!m_info.m_backgroundColour.IsEmpty() && m_info.m_backgroundColour[0] == wxT('#'))
        m_info.m_backgroundColour = m_info.m_backgroundColour.Mid(1);

    m_colourCheckBox->SetValue(!m_info.m_colour.IsEmpty());
    m_backgroundColourCheckBox->SetValue(!m_info.m_backgroundColour.IsEmpty());

    return wxScrollingDialog::TransferDataToWindow();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextHRuleDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextHRuleDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextHRuleDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextHRuleDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextHRuleDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextHRuleDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextHRuleDialog icon retrieval
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextHRuleDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextHRuleDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

void wxRichTextHRuleDialog::OnColourSwatchChanged(wxColourSwatchEvent& event)
{
    if (!m_colourCheckBox->GetValue() && m_colourCtrl->GetColour().IsOk())
        m_colourCheckBox->SetValue(true);
        
    event.Skip();
}

void wxRichTextHRuleDialog::OnBackgroundColourSwatchChanged(wxColourSwatchEvent& event)
{
    if (!m_backgroundColourCheckBox->GetValue() && m_backgroundColourCtrl->GetColour().IsOk())
        m_backgroundColourCheckBox->SetValue(true);
        
    event.Skip();
}
