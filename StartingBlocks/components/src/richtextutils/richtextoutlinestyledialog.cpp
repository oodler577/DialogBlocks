/////////////////////////////////////////////////////////////////////////////
// Name:        richtextoutlinestyledialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2014 13:40:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

////@begin includes
////@end includes

#include "datautils/datautils.h"
#include "richtextutils/richtextoutlinestyledialog.h"
#include "richtextutils/richtextutils.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextOutlineStyleDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextOutlineStyleDialog, wxScrollingDialog )


/*
 * wxRichTextOutlineStyleDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextOutlineStyleDialog, wxScrollingDialog )

////@begin wxRichTextOutlineStyleDialog event table entries
    EVT_SPINCTRL( ID_RICHTEXTOUTLINESTYLEDIALOG_LEVEL, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogLevelUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_NUMBER, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_PARA_STYLE, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_CHAR_STYLE, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_SUBLEVELS, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogSublevelsUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_BEFORE, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_AFTER, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_UPDATE_UI( ID_RICHTEXTOUTLINESTYLEDIALOG_STARTAT, wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable )
    EVT_BUTTON( wxID_HELP, wxRichTextOutlineStyleDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextOutlineStyleDialog::OnHelpUpdate )
////@end wxRichTextOutlineStyleDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextOutlineStyleDialog::sm_uiCustomization = NULL;
long               wxRichTextOutlineStyleDialog::sm_helpId = -1;

/*
 * wxRichTextOutlineStyleDialog constructors
 */

wxRichTextOutlineStyleDialog::wxRichTextOutlineStyleDialog()
{
    Init();
}

wxRichTextOutlineStyleDialog::wxRichTextOutlineStyleDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextOutlineStyleDialog creator
 */

bool wxRichTextOutlineStyleDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextOutlineStyleDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextOutlineStyleDialog creation
    return true;
}


/*
 * wxRichTextOutlineStyleDialog destructor
 */

wxRichTextOutlineStyleDialog::~wxRichTextOutlineStyleDialog()
{
////@begin wxRichTextOutlineStyleDialog destruction
////@end wxRichTextOutlineStyleDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextOutlineStyleDialog::Init()
{
    m_readOnly = false;
    m_level = 1;
    
////@begin wxRichTextOutlineStyleDialog member initialisation
    m_styleName = NULL;
    m_levelCtrl = NULL;
    m_numberStyleCtrl = NULL;
    m_paragraphStyleCtrl = NULL;
    m_characterStyleCtrl = NULL;
////@end wxRichTextOutlineStyleDialog member initialisation
}


/*
 * Control creation for wxRichTextOutlineStyleDialog
 */

void wxRichTextOutlineStyleDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextOutlineStyleDialog content construction
    wxRichTextOutlineStyleDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Style name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_styleName = new wxTextCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_STYLENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), wxTE_READONLY );
    m_styleName->SetHelpText(_("The style name. This is always Outline."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        m_styleName->SetToolTip(_("The style name. This is always Outline."));
    itemFlexGridSizer4->Add(m_styleName, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Level:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_levelCtrl = new wxSpinCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_LEVEL, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 10, 1 );
    m_levelCtrl->SetHelpText(_("The outline level to edit."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        m_levelCtrl->SetToolTip(_("The outline level to edit."));
    itemFlexGridSizer4->Add(m_levelCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Numbering style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_numberStyleCtrlStrings;
    m_numberStyleCtrl = new wxChoice( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_NUMBER, wxDefaultPosition, wxDefaultSize, m_numberStyleCtrlStrings, 0 );
    m_numberStyleCtrl->SetHelpText(_("The numbering style."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        m_numberStyleCtrl->SetToolTip(_("The numbering style."));
    itemFlexGridSizer4->Add(m_numberStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Paragraph style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_paragraphStyleCtrlStrings;
    m_paragraphStyleCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_PARA_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_paragraphStyleCtrlStrings, wxCB_DROPDOWN );
    m_paragraphStyleCtrl->SetHelpText(_("The paragraph style for this level."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        m_paragraphStyleCtrl->SetToolTip(_("The paragraph style for this level."));
    itemFlexGridSizer4->Add(m_paragraphStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&haracter style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_characterStyleCtrlStrings;
    m_characterStyleCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_CHAR_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_characterStyleCtrlStrings, wxCB_DROPDOWN );
    m_characterStyleCtrl->SetHelpText(_("The character style for the number."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        m_characterStyleCtrl->SetToolTip(_("The character style for the number."));
    itemFlexGridSizer4->Add(m_characterStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("Show s&ublevels:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl16 = new wxSpinCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_SUBLEVELS, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 9, 0 );
    itemSpinCtrl16->SetHelpText(_("The number of sublevels to include in the chapter numbering."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemSpinCtrl16->SetToolTip(_("The number of sublevels to include in the chapter numbering."));
    itemFlexGridSizer4->Add(itemSpinCtrl16, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("Separator &before:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl18 = new wxTextCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_BEFORE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, -1)), 0 );
    itemTextCtrl18->SetHelpText(_("The text to add in front of the chapter number, for example Chapter."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemTextCtrl18->SetToolTip(_("The text to add in front of the chapter number, for example Chapter."));
    itemFlexGridSizer4->Add(itemTextCtrl18, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText19 = new wxStaticText( itemDialog1, wxID_STATIC, _("Separator &after:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl20 = new wxTextCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_AFTER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, -1)), 0 );
    itemTextCtrl20->SetHelpText(_("The text to add after the chapter number, for example a space."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemTextCtrl20->SetToolTip(_("The text to add after the chapter number, for example a space."));
    itemFlexGridSizer4->Add(itemTextCtrl20, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText21 = new wxStaticText( itemDialog1, wxID_STATIC, _("Start a&t:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText21, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl22 = new wxSpinCtrl( itemDialog1, ID_RICHTEXTOUTLINESTYLEDIALOG_STARTAT, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 10000, 1 );
    itemSpinCtrl22->SetHelpText(_("The number at which to restart chapter numbering."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemSpinCtrl22->SetToolTip(_("The number at which to restart chapter numbering."));
    itemFlexGridSizer4->Add(itemSpinCtrl22, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    wxStaticLine* itemStaticLine23 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine23, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer24 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer24, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton25 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton25->SetDefault();
    itemButton25->SetHelpText(_("Applies any changes."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemButton25->SetToolTip(_("Applies any changes."));
    itemStdDialogButtonSizer24->AddButton(itemButton25);

    wxButton* itemButton26 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton26->SetHelpText(_("Cancels any changes."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemButton26->SetToolTip(_("Cancels any changes."));
    itemStdDialogButtonSizer24->AddButton(itemButton26);

    wxButton* itemButton27 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextOutlineStyleDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer24->AddButton(itemButton27);

    itemStdDialogButtonSizer24->Realize();

    // Set validators
    m_styleName->SetValidator( wxGenericValidator(& m_data.m_name) );
    m_paragraphStyleCtrl->SetValidator( wxGenericValidator(& m_item.m_paragraphStyle) );
    m_characterStyleCtrl->SetValidator( wxGenericValidator(& m_item.m_characterStyle) );
    itemSpinCtrl16->SetValidator( wxGenericValidator(& m_item.m_showSubLevels) );
    itemTextCtrl18->SetValidator( wxGenericValidator(& m_item.m_separatorBefore) );
    itemTextCtrl20->SetValidator( wxGenericValidator(& m_item.m_separatorAfter) );
    itemSpinCtrl22->SetValidator( wxGenericValidator(& m_item.m_startAt) );
////@end wxRichTextOutlineStyleDialog content construction

    m_numberStyleNames = DataUtilities::StringToArray(wxT("(none)|1,2,3|i,ii,iii|I,II,III|a,b,c|A,B,C"), wxT("|"));

    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_NONE);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ARABIC);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER);

    m_numberStyleCtrl->Freeze();
    m_numberStyleCtrl->Append(m_numberStyleNames);
    m_numberStyleCtrl->Thaw();
    
    wxArrayString paragraphStyleNames, characterStyleNames;
    RichTextUtilities::GetParagraphStyleNames(& m_styleSheet, paragraphStyleNames);
    RichTextUtilities::GetCharacterStyleNames(& m_styleSheet, characterStyleNames);
    
    m_paragraphStyleCtrl->Freeze();
    m_paragraphStyleCtrl->Append(paragraphStyleNames);
    m_paragraphStyleCtrl->Thaw();
    
    m_characterStyleCtrl->Freeze();
    m_characterStyleCtrl->Append(characterStyleNames);
    m_characterStyleCtrl->Thaw();
    
    m_styleName->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextOutlineStyleDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

bool wxRichTextOutlineStyleDialog::TransferDataToWindow()
{
    if (m_level > 0 && m_level <= (int) m_data.GetItems().GetCount())
        m_item = m_data.GetItems()[m_level-1];

    int idx = m_numberStyleIds.Index(m_item.m_numberingStyle);
    if (idx != wxNOT_FOUND)
        m_numberStyleCtrl->SetSelection(idx);

    return wxScrollingDialog::TransferDataToWindow();
}

bool wxRichTextOutlineStyleDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    if (m_numberStyleCtrl->GetSelection() != wxNOT_FOUND)
        m_item.m_numberingStyle = m_numberStyleIds[m_numberStyleCtrl->GetSelection()];

    if (m_level > 0 && m_level <= (int) m_data.GetItems().GetCount())
        m_data.GetItems()[m_level-1] = m_item;

    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextOutlineStyleDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextOutlineStyleDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextOutlineStyleDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextOutlineStyleDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextOutlineStyleDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextOutlineStyleDialog icon retrieval
}

/*
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_LEVEL
 */

void wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogLevelUpdated( wxSpinEvent& event )
{
    TransferDataFromWindow();
    m_level = m_levelCtrl->GetValue();
    TransferDataToWindow();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_SUBLEVELS
 */

void wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogSublevelsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_level > 1 && !IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_NUMBER
 */

void wxRichTextOutlineStyleDialog::OnRichtextoutlinestyledialogUpdateEditable( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextOutlineStyleDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextOutlineStyleDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

#endif
    // wxHAVE_RICHTEXT2
    
