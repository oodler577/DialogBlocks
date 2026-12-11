/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtexttabletemplatedialog.cpp
// Purpose:     A dialog for editing a table template.
// Author:      Julian Smart
// Modified by: 
// Created:     12/09/2013 16:05:30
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
#include "wx/imaglist.h"
////@end includes

#include "wx/sysopt.h"
#include "wx/richtext/richtexttabletemplatedialog.h"

#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

////@begin XPM images
////@end XPM images


/*!
 * wxRichTextTableTemplateEditor type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextTableTemplateEditor, wxDialog )

IMPLEMENT_HELP_PROVISION( wxRichTextTableTemplateEditor )

bool wxRichTextTableTemplateEditor::sm_showToolTips = false;

/*!
 * wxRichTextTableTemplateEditor event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextTableTemplateEditor, wxDialog )

////@begin wxRichTextTableTemplateEditor event table entries
    EVT_LISTBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_COMMANDS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCommandsSelected )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_ADD, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAddClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_ADD, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAddUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDeleteUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorRenameClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorRenameUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMoveupClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMoveupUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMovedownClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMovedownUpdate )
    EVT_CHECKBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW_COMMAND_ONLY, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorPreviewCommandOnlyClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_NAME, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorNameUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_DESCRIPTION, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDescriptionUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultCellAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultCellAttrUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultCellAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultCellAttrUpdate )
    EVT_CHECKBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCollapseBordersClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCollapseBordersUpdate )
    EVT_SPINCTRL( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountUpdated )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountUIUpdate )
    EVT_SPINCTRL( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountUpdated )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountUIUpdate )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleTextTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleTextUpdate )
    EVT_COMBOBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColSelected )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColUpdate )
    EVT_COMBOBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColSelected )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllColumnsClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllColumnsUpdate )
    EVT_COMBOBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowSelected )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowUpdate )
    EVT_COMBOBOX( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowSelected )
    EVT_TEXT( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllRowsClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllRowsUpdate )
    EVT_CHOICE( ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFormatModeSelected )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFormatModeUpdate )
    EVT_CHOICE( ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorBorderModeSelected )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorBorderModeUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetCellAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetCellAttrUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearCellAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearCellAttrUpdate )
    EVT_COMBOBOX( ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME, wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameSelected )
    EVT_TEXT( ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME, wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameTextUpdated )
    EVT_UPDATE_UI( ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME, wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetParaAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetParaAttrUpdate )
    EVT_BUTTON( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearParaAttrClick )
    EVT_UPDATE_UI( ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR, wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearParaAttrUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextTableTemplateEditor::OnOkClick )
    EVT_UPDATE_UI( wxID_OK, wxRichTextTableTemplateEditor::OnOkUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextTableTemplateEditor::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextTableTemplateEditor::OnHelpUpdate )
////@end wxRichTextTableTemplateEditor event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextTableTemplateEditor constructors
 */

wxRichTextTableTemplateEditor::wxRichTextTableTemplateEditor()
{
    Init();
}

wxRichTextTableTemplateEditor::wxRichTextTableTemplateEditor( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxRichTextTableTemplateEditor creator
 */

bool wxRichTextTableTemplateEditor::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextTableTemplateEditor creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextTableTemplateEditor creation
    return true;
}


/*!
 * wxRichTextTableTemplateEditor destructor
 */

wxRichTextTableTemplateEditor::~wxRichTextTableTemplateEditor()
{
////@begin wxRichTextTableTemplateEditor destruction
////@end wxRichTextTableTemplateEditor destruction
}


/*!
 * Member initialisation
 */

void wxRichTextTableTemplateEditor::Init()
{
    m_editable = true;
    m_ignoreEvents = false;
    m_currentCmd = -1;
    m_templateManager = NULL;
    m_styleSheet = NULL;
    
////@begin wxRichTextTableTemplateEditor member initialisation
    m_commandListBox = NULL;
    m_addButton = NULL;
    m_previewCtrl = NULL;
    m_previewSelectionOnly = NULL;
    m_tableAttrDescrCtrl = NULL;
    m_collapseBordersCtrl = NULL;
    m_statusCtrl = NULL;
    m_sampleTextCtrl = NULL;
    m_commandPanel = NULL;
    m_fromColCtrl = NULL;
    m_toColCtrl = NULL;
    m_fromRowCtrl = NULL;
    m_toRowCtrl = NULL;
    m_formatModeCtrl = NULL;
    m_borderModeCtrl = NULL;
    m_cellAttrDescrCtrl = NULL;
    m_cmdParagraphStyleNameCtrl = NULL;
    m_paraAttrDescrCtrl = NULL;
    m_stdButtonSizer = NULL;
////@end wxRichTextTableTemplateEditor member initialisation
}

/*!
 * Control creation for wxRichTextTableTemplateEditor
 */

void wxRichTextTableTemplateEditor::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextTableTemplateEditor content construction
    wxRichTextTableTemplateEditor* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Formatting commands:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer5->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer7, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_commandListBoxStrings;
    m_commandListBox = new wxListBox( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_COMMANDS, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, 74)), m_commandListBoxStrings, wxLB_SINGLE );
    m_commandListBox->SetHelpText(_("The formatting commands in this template."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_commandListBox->SetToolTip(_("The formatting commands in this template."));
    itemBoxSizer7->Add(m_commandListBox, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer9, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_addButton = new wxButton( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    m_addButton->SetHelpText(_("Adds a command."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_addButton->SetToolTip(_("Adds a command."));
    itemBoxSizer9->Add(m_addButton, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Deletes the selected command."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton11->SetToolTip(_("Deletes the selected command."));
    itemBoxSizer9->Add(itemButton11, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME, _("&Rename"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Renames the selected command."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton12->SetToolTip(_("Renames the selected command."));
    itemBoxSizer9->Add(itemButton12, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer9->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton14 = new wxButton( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP, _("Move &Up"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetHelpText(_("Moves the selected command up in the list."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton14->SetToolTip(_("Moves the selected command up in the list."));
    itemBoxSizer9->Add(itemButton14, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN, _("Move D&own"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Moves the selected command down in the list."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton15->SetToolTip(_("Moves the selected command down in the list."));
    itemBoxSizer9->Add(itemButton15, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer16, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer16->Add(itemStaticText17, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_previewCtrl = new wxRichTextCtrl( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(187, 111)), wxTE_READONLY );
    m_previewCtrl->SetHelpText(_("Shows a preview of the template."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_previewCtrl->SetToolTip(_("Shows a preview of the template."));
    itemBoxSizer16->Add(m_previewCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_previewSelectionOnly = new wxCheckBox( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW_COMMAND_ONLY, _("P&review selected command only"), wxDefaultPosition, wxDefaultSize, 0 );
    m_previewSelectionOnly->SetValue(false);
    m_previewSelectionOnly->SetHelpText(_("Check to show a preview of the selected formatting only."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_previewSelectionOnly->SetToolTip(_("Check to show a preview of the selected formatting only."));
    itemBoxSizer16->Add(m_previewSelectionOnly, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(itemBoxSizer20, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook21 = new wxNotebook( itemDialog1, ID_RICHTEXTTABLETEMPLATEEDITOR_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel22 = new wxPanel( itemNotebook21, ID_RICHTEXTTABLETEMPLATEEDITOR_TEMPLATE_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxVERTICAL);
    itemPanel22->SetSizer(itemBoxSizer23);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer24, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);
    wxFlexGridSizer* itemFlexGridSizer25 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer24->Add(itemFlexGridSizer25, 1, wxGROW, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);
    wxStaticText* itemStaticText26 = new wxStaticText( itemPanel22, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText26, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl27 = new wxTextCtrl( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel22, wxSize(133, -1)), 0 );
    itemTextCtrl27->SetHelpText(_("The template name."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemTextCtrl27->SetToolTip(_("The template name."));
    itemFlexGridSizer25->Add(itemTextCtrl27, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxStaticText* itemStaticText28 = new wxStaticText( itemPanel22, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText28, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl29 = new wxTextCtrl( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel22, wxSize(200, 31)), wxTE_MULTILINE );
    itemTextCtrl29->SetHelpText(_("The template description."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemTextCtrl29->SetToolTip(_("The template description."));
    itemFlexGridSizer25->Add(itemTextCtrl29, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer25->Add(itemBoxSizer30, 0, wxALIGN_RIGHT|wxALIGN_TOP, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);
    itemBoxSizer30->Add(wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel22, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxStaticText* itemStaticText32 = new wxStaticText( itemPanel22, wxID_STATIC, _("Table &attributes:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer30->Add(itemStaticText32, 0, wxALIGN_RIGHT|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer25->Add(itemBoxSizer33, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer34 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer33->Add(itemBoxSizer34, 0, wxGROW, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);
    wxButton* itemButton35 = new wxButton( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR, _("Set"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton35->SetHelpText(_("Sets the overall table attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton35->SetToolTip(_("Sets the overall table attributes."));
    itemBoxSizer34->Add(itemButton35, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxButton* itemButton36 = new wxButton( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR, _("Clear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton36->SetHelpText(_("Clears the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton36->SetToolTip(_("Clears the attributes."));
    itemBoxSizer34->Add(itemButton36, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    m_tableAttrDescrCtrl = new wxTextCtrl( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_TABLE_ATTRIBUTES_DESCR, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_tableAttrDescrCtrl->SetHelpText(_("Summarises the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_tableAttrDescrCtrl->SetToolTip(_("Summarises the attributes."));
    itemBoxSizer34->Add(m_tableAttrDescrCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    m_collapseBordersCtrl = new wxCheckBox( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS, _("C&ollapse borders"), wxDefaultPosition, wxDefaultSize, 0 );
    m_collapseBordersCtrl->SetValue(false);
    m_collapseBordersCtrl->SetHelpText(_("Check to merge cell and table borders."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_collapseBordersCtrl->SetToolTip(_("Check to merge cell and table borders."));
    itemBoxSizer33->Add(m_collapseBordersCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    itemFlexGridSizer25->Add(wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel22, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    itemFlexGridSizer25->Add(wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel22, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    wxStaticText* itemStaticText41 = new wxStaticText( itemPanel22, wxID_STATIC, _("Status:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText41, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    m_statusCtrl = new wxTextCtrl( itemPanel22, ID_RICHTEXTTABLETEMPLATEEDITOR_STATUS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel22, wxSize(-1, 25)), wxTE_MULTILINE );
    m_statusCtrl->SetHelpText(_("Warns of omissions in the template."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_statusCtrl->SetToolTip(_("Warns of omissions in the template."));
    itemFlexGridSizer25->Add(m_statusCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel22, wxSize(3, -1)).x);

    itemFlexGridSizer25->AddGrowableRow(4);
    itemFlexGridSizer25->AddGrowableCol(1);

    itemNotebook21->AddPage(itemPanel22, _("Template"));

    wxPanel* itemPanel43 = new wxPanel( itemNotebook21, ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxVERTICAL);
    itemPanel43->SetSizer(itemBoxSizer44);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer44->Add(itemBoxSizer45, 1, wxGROW, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);
    wxFlexGridSizer* itemFlexGridSizer46 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer45->Add(itemFlexGridSizer46, 1, wxGROW, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);
    wxStaticText* itemStaticText47 = new wxStaticText( itemPanel43, wxID_STATIC, _("Number of &sample columns:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer46->Add(itemStaticText47, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl48 = new wxSpinCtrl( itemPanel43, ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemPanel43, wxSize(53, -1)), wxSP_ARROW_KEYS, 1, 100, 2 );
    itemSpinCtrl48->SetHelpText(_("The number of columns to show in previews."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemSpinCtrl48->SetToolTip(_("The number of columns to show in previews."));
    itemFlexGridSizer46->Add(itemSpinCtrl48, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    wxStaticText* itemStaticText49 = new wxStaticText( itemPanel43, wxID_STATIC, _("Number of sample &rows:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer46->Add(itemStaticText49, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl50 = new wxSpinCtrl( itemPanel43, ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemPanel43, wxSize(53, -1)), wxSP_ARROW_KEYS, 1, 100, 2 );
    itemSpinCtrl50->SetHelpText(_("The number of rows to show in previews."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemSpinCtrl50->SetToolTip(_("The number of rows to show in previews."));
    itemFlexGridSizer46->Add(itemSpinCtrl50, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    wxStaticText* itemStaticText51 = new wxStaticText( itemPanel43, wxID_STATIC, _("Sample &text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer46->Add(itemStaticText51, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    m_sampleTextCtrl = new wxTextCtrl( itemPanel43, ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel43, wxSize(133, 49)), wxTE_MULTILINE );
    m_sampleTextCtrl->SetHelpText(_("Enter comma-separated sample data."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_sampleTextCtrl->SetToolTip(_("Enter comma-separated sample data."));
    itemFlexGridSizer46->Add(m_sampleTextCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel43, wxSize(3, -1)).x);

    itemFlexGridSizer46->AddGrowableRow(2);
    itemFlexGridSizer46->AddGrowableCol(1);

    itemNotebook21->AddPage(itemPanel43, _("Sample"));

    m_commandPanel = new wxPanel( itemNotebook21, ID_RICHTEXTTABLETEMPLATEEDITOR_COMMAND_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer54 = new wxBoxSizer(wxVERTICAL);
    m_commandPanel->SetSizer(itemBoxSizer54);

    wxBoxSizer* itemBoxSizer55 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer54->Add(itemBoxSizer55, 1, wxGROW, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxFlexGridSizer* itemFlexGridSizer56 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer55->Add(itemFlexGridSizer56, 0, wxGROW, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxStaticText* itemStaticText57 = new wxStaticText( m_commandPanel, wxID_STATIC, _("&From column:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText57, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer58 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer56->Add(itemBoxSizer58, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxArrayString m_fromColCtrlStrings;
    m_fromColCtrl = new wxComboBox( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(73, -1)), m_fromColCtrlStrings, wxCB_DROPDOWN );
    m_fromColCtrl->SetHelpText(_("The first column in the block of cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_fromColCtrl->SetToolTip(_("The first column in the block of cells."));
    itemBoxSizer58->Add(m_fromColCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    itemBoxSizer58->Add(wxDLG_UNIT(m_commandPanel, wxSize(0, -1)).x, wxDLG_UNIT(m_commandPanel, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText61 = new wxStaticText( m_commandPanel, wxID_STATIC, _("&To column:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer58->Add(itemStaticText61, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxArrayString m_toColCtrlStrings;
    m_toColCtrl = new wxComboBox( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(73, -1)), m_toColCtrlStrings, wxCB_DROPDOWN );
    m_toColCtrl->SetHelpText(_("The last column in the block of cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_toColCtrl->SetToolTip(_("The last column in the block of cells."));
    itemBoxSizer58->Add(m_toColCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxButton* itemButton63 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS, _("All C&olumns"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton63->SetHelpText(_("Click to specify all columns."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton63->SetToolTip(_("Click to specify all columns."));
    itemBoxSizer58->Add(itemButton63, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText64 = new wxStaticText( m_commandPanel, wxID_STATIC, _("Fr&om row:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText64, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer65 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer56->Add(itemBoxSizer65, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxArrayString m_fromRowCtrlStrings;
    m_fromRowCtrl = new wxComboBox( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(73, -1)), m_fromRowCtrlStrings, wxCB_DROPDOWN );
    m_fromRowCtrl->SetHelpText(_("The first row in the block of cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_fromRowCtrl->SetToolTip(_("The first row in the block of cells."));
    itemBoxSizer65->Add(m_fromRowCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    itemBoxSizer65->Add(wxDLG_UNIT(m_commandPanel, wxSize(0, -1)).x, wxDLG_UNIT(m_commandPanel, wxSize(-1, 0)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText68 = new wxStaticText( m_commandPanel, wxID_STATIC, _("To ro&w:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer65->Add(itemStaticText68, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxArrayString m_toRowCtrlStrings;
    m_toRowCtrl = new wxComboBox( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(73, -1)), m_toRowCtrlStrings, wxCB_DROPDOWN );
    m_toRowCtrl->SetHelpText(_("The last row in the block of cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_toRowCtrl->SetToolTip(_("The last row in the block of cells."));
    itemBoxSizer65->Add(m_toRowCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxButton* itemButton70 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS, _("All &Rows"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton70->SetHelpText(_("Click to specify all rows."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton70->SetToolTip(_("Click to specify all rows."));
    itemBoxSizer65->Add(itemButton70, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText71 = new wxStaticText( m_commandPanel, wxID_STATIC, _("&Format mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText71, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer72 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer56->Add(itemBoxSizer72, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxArrayString m_formatModeCtrlStrings;
    m_formatModeCtrlStrings.Add(_("All"));
    m_formatModeCtrlStrings.Add(_("Odd columns"));
    m_formatModeCtrlStrings.Add(_("Even columns"));
    m_formatModeCtrlStrings.Add(_("Odd rows"));
    m_formatModeCtrlStrings.Add(_("Even rows"));
    m_formatModeCtrl = new wxChoice( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(73, -1)), m_formatModeCtrlStrings, 0 );
    m_formatModeCtrl->SetStringSelection(_("All"));
    m_formatModeCtrl->SetHelpText(_("Specify the cells to format."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_formatModeCtrl->SetToolTip(_("Specify the cells to format."));
    itemBoxSizer72->Add(m_formatModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    itemBoxSizer72->Add(wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_commandPanel, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText75 = new wxStaticText( m_commandPanel, wxID_STATIC, _("&Border applies to:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer72->Add(itemStaticText75, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxArrayString m_borderModeCtrlStrings;
    m_borderModeCtrlStrings.Add(_("Whole block"));
    m_borderModeCtrlStrings.Add(_("Individual cells"));
    m_borderModeCtrl = new wxChoice( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(87, -1)), m_borderModeCtrlStrings, 0 );
    m_borderModeCtrl->SetStringSelection(_("Whole block"));
    m_borderModeCtrl->SetHelpText(_("Specify where the border will be applied."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_borderModeCtrl->SetToolTip(_("Specify where the border will be applied."));
    itemBoxSizer72->Add(m_borderModeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText77 = new wxStaticText( m_commandPanel, wxID_STATIC, _("Cell &attributes:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText77, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer78 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer56->Add(itemBoxSizer78, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxButton* itemButton79 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR, _("Set"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton79->SetHelpText(_("Sets cell attributes including any border."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton79->SetToolTip(_("Sets cell attributes including any border."));
    itemBoxSizer78->Add(itemButton79, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxButton* itemButton80 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR, _("Clear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton80->SetHelpText(_("Clears the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton80->SetToolTip(_("Clears the attributes."));
    itemBoxSizer78->Add(itemButton80, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    m_cellAttrDescrCtrl = new wxTextCtrl( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_CELL_ATTRIBUTES_DESCR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_cellAttrDescrCtrl->SetHelpText(_("Summarises the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_cellAttrDescrCtrl->SetToolTip(_("Summarises the attributes."));
    itemBoxSizer78->Add(m_cellAttrDescrCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText82 = new wxStaticText( m_commandPanel, wxID_STATIC, _("&Paragraph style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText82, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxArrayString m_cmdParagraphStyleNameCtrlStrings;
    m_cmdParagraphStyleNameCtrl = new wxComboBox( m_commandPanel, ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_commandPanel, wxSize(133, -1)), m_cmdParagraphStyleNameCtrlStrings, wxCB_DROPDOWN );
    m_cmdParagraphStyleNameCtrl->SetHelpText(_("An optional paragraph style to apply to the cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_cmdParagraphStyleNameCtrl->SetToolTip(_("An optional paragraph style to apply to the cells."));
    itemFlexGridSizer56->Add(m_cmdParagraphStyleNameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxStaticText* itemStaticText84 = new wxStaticText( m_commandPanel, wxID_STATIC, _("Further paragrap&h attributes:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer56->Add(itemStaticText84, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer85 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer56->Add(itemBoxSizer85, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);
    wxButton* itemButton86 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR, _("Set"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton86->SetHelpText(_("Set optional extra paragraph attributes to apply to cells."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton86->SetToolTip(_("Set optional extra paragraph attributes to apply to cells."));
    itemBoxSizer85->Add(itemButton86, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    wxButton* itemButton87 = new wxButton( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR, _("Clear"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton87->SetHelpText(_("Clears the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton87->SetToolTip(_("Clears the attributes."));
    itemBoxSizer85->Add(itemButton87, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    m_paraAttrDescrCtrl = new wxTextCtrl( m_commandPanel, ID_RICHTEXTTABLETEMPLATEEDITOR_PARA_ATTRIBUTES_DESCR, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_paraAttrDescrCtrl->SetHelpText(_("Summarises the attributes."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        m_paraAttrDescrCtrl->SetToolTip(_("Summarises the attributes."));
    itemBoxSizer85->Add(m_paraAttrDescrCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_commandPanel, wxSize(3, -1)).x);

    itemFlexGridSizer56->AddGrowableCol(1);

    itemNotebook21->AddPage(m_commandPanel, _("Command"));

    itemBoxSizer20->Add(itemNotebook21, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine89 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine89, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_stdButtonSizer = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(m_stdButtonSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton91 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton91->SetDefault();
    itemButton91->SetHelpText(_("Confirms your choices."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton91->SetToolTip(_("Confirms your choices."));
    m_stdButtonSizer->AddButton(itemButton91);

    wxButton* itemButton92 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton92->SetHelpText(_("Cancels this operation."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton92->SetToolTip(_("Cancels this operation."));
    m_stdButtonSizer->AddButton(itemButton92);

    wxButton* itemButton93 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton93->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextTableTemplateEditor::ShowToolTips())
        itemButton93->SetToolTip(_("Shows help for this dialog."));
    m_stdButtonSizer->AddButton(itemButton93);

    m_stdButtonSizer->Realize();

    // Set validators
    itemTextCtrl27->SetValidator( wxGenericValidator(& m_template.m_name) );
    itemTextCtrl29->SetValidator( wxGenericValidator(& m_template.m_description) );
    itemSpinCtrl48->SetValidator( wxGenericValidator(& m_template.m_sampleColCount) );
    itemSpinCtrl50->SetValidator( wxGenericValidator(& m_template.m_sampleRowCount) );
////@end wxRichTextTableTemplateEditor content construction

    // Text to put back if we decide to add the advice again.
    // Note: use with caution. Use cell properties in formatting commands to create the table border if possible, as not all systems support overall table attributes.

    m_previewCtrl->SetExtraStyle(wxRICHTEXT_EX_NO_GUIDELINES);
    
    m_originalName = m_template.GetName();

    m_ignoreEvents = true;
    
    if (m_styleSheet)
    {
        m_cmdParagraphStyleNameCtrl->Freeze();
        size_t i;
        for (i = 0; i < m_styleSheet->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = m_styleSheet->GetParagraphStyle(i);
            m_cmdParagraphStyleNameCtrl->Append(def->GetName());
        }
        m_cmdParagraphStyleNameCtrl->Thaw();
    }

    m_fromColCtrl->Append(wxT("1"));
    m_fromColCtrl->Append(wxT("$LASTCOL$"));
    m_toColCtrl->Append(wxT("1"));
    m_toColCtrl->Append(wxT("$LASTCOL$"));

    m_fromRowCtrl->Append(wxT("1"));
    m_fromRowCtrl->Append(wxT("$LASTROW$"));
    m_toRowCtrl->Append(wxT("1"));
    m_toRowCtrl->Append(wxT("$LASTROW$"));

    m_ignoreEvents = false;

    FillCommandList();    
    ShowPreview(false /* no data transfer since TransferDataToWindow not called yet */);
    
    m_addButton->SetFocus();
}

// Fills the formatting command list
void wxRichTextTableTemplateEditor::FillCommandList()
{
    m_ignoreEvents = true;
    
    m_commandListBox->Clear();
    size_t i;
    for (i = 0; i < m_template.GetCommands().GetCount(); i++)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[i];
        
        m_commandListBox->Append(cmd.m_name);
    }

    if (m_commandListBox->GetCount() > 0)
    {
        m_commandListBox->SetSelection(0);
        ShowCommand(0);
    }
    
    m_ignoreEvents = false;
}

// Shows the given template
void wxRichTextTableTemplateEditor::ShowPreview(bool transferData)
{
    if (transferData)
        TransferDataFromWindow();
    
    m_previewCtrl->SetFocusObject(NULL);
    m_previewCtrl->Clear();

    int cols = m_template.GetSampleColCount();
    int rows = m_template.GetSampleRowCount();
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

            if (sampleTextIdx >= m_template.GetSampleText().GetCount())
                break;
            else
            {
                m_previewCtrl->WriteText(m_template.GetSampleText()[sampleTextIdx]);
                sampleTextIdx ++;
            }
        }
        if (sampleTextIdx >= m_template.GetSampleText().GetCount())
            break;
    }
    
    int thisCommandOnly = -1;
    if (m_previewSelectionOnly->GetValue())
        thisCommandOnly = m_currentCmd;

    wxRichTextTableApplyData applyData;
    applyData.m_filter.m_thisCommandOnly = thisCommandOnly;
    applyData.m_sheet = m_styleSheet;

    m_template.Apply(table, applyData);

    wxRichTextAttr paraAttr;
    paraAttr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    m_previewCtrl->SetFocusObject(NULL);
    m_previewCtrl->SetStyle(wxRichTextRange(0, m_previewCtrl->GetLastPosition()+1), paraAttr);

    m_previewCtrl->Thaw();
    
    wxString statusText;
    if (m_template.GetCommands().GetCount() == 0)
    {
        statusText += _("You need to add at least one formatting command.\n");
    }
    else
    {
        if (thisCommandOnly == -1)
        {
            if (applyData.m_cellsWithoutParagraphFormatting > 0)
                statusText += wxString::Format(_("%d cells have no paragraph formatting.\n"), applyData.m_cellsWithoutParagraphFormatting);
            if (applyData.m_stylesNotFound.GetCount() > 0)
            {
                wxString styles = wxRichTextTableTemplate::ArrayToString(applyData.m_stylesNotFound, wxT(", "));
                statusText += wxString::Format(_("%s not found in the style sheet.\n"), styles.c_str());
            }
        }
    }
    m_statusCtrl->SetValue(statusText);

}

// Transfer data to window
bool wxRichTextTableTemplateEditor::TransferDataToWindow()
{
    m_ignoreEvents = true;
    
    wxDialog::TransferDataToWindow();
    
    m_collapseBordersCtrl->SetValue(m_template.m_tableAttr.GetTextBoxAttr().HasCollapseBorders() &&
        m_template.m_tableAttr.GetTextBoxAttr().GetCollapseBorders() == wxTEXT_BOX_ATTR_COLLAPSE_FULL);
    
    wxString sampleText = wxRichTextTableTemplate::ArrayToString(m_template.m_sampleText, wxT(","));
    m_sampleTextCtrl->SetValue(sampleText);

    ShowAttrDescription(m_template.m_tableAttr, m_tableAttrDescrCtrl, false);
    
    m_ignoreEvents = false;
    
    return true;
}

// Transfer data from window
bool wxRichTextTableTemplateEditor::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    if (m_collapseBordersCtrl->GetValue())
    {
        m_template.m_tableAttr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);
    }
    else
    {
        m_template.m_tableAttr.GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_NONE);
        m_template.m_tableAttr.GetTextBoxAttr().SetFlags(m_template.m_tableAttr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_COLLAPSE_BORDERS);
    }
    
    m_template.m_sampleText = wxRichTextTableTemplate::StringToArray(m_sampleTextCtrl->GetValue(), wxT(","));
    
    return true;
}

// Shows the given formatting command, saving the old data if relevant
void wxRichTextTableTemplateEditor::ShowCommand(int idx)
{
    if (m_currentCmd != -1)
    {
        m_commandPanel->TransferDataFromWindow();
    }
    
    if (idx != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) idx];

        m_fromColCtrl->SetValidator(wxGenericValidator(& cmd.m_colFrom));
        m_toColCtrl->SetValidator(wxGenericValidator(& cmd.m_colTo));
        m_fromRowCtrl->SetValidator(wxGenericValidator(& cmd.m_rowFrom));
        m_toRowCtrl->SetValidator(wxGenericValidator(& cmd.m_rowTo));
        
        m_formatModeCtrl->SetValidator(wxGenericValidator(& cmd.m_cellApplicationType));
        m_borderModeCtrl->SetValidator(wxGenericValidator(& cmd.m_borderMode));
        m_cmdParagraphStyleNameCtrl->SetValidator(wxGenericValidator(& cmd.m_paragraphFormattingStyle));

        m_ignoreEvents = true;
        m_commandListBox->SetSelection(idx);
        m_commandPanel->TransferDataToWindow();

        ShowAttrDescription(cmd.m_cellAttr, m_cellAttrDescrCtrl, false);
        ShowAttrDescription(cmd.m_paragraphFormattingAttr, m_paraAttrDescrCtrl, true);

        m_ignoreEvents = false;
        
        m_currentCmd = idx;
    }
    else
    {
        m_ignoreEvents = true;

        m_fromColCtrl->SetValidator(wxDefaultValidator);
        m_fromColCtrl->SetValue(wxEmptyString);
        
        m_toColCtrl->SetValidator(wxDefaultValidator);
        m_toColCtrl->SetValue(wxEmptyString);

        m_fromRowCtrl->SetValidator(wxDefaultValidator);
        m_fromRowCtrl->SetValue(wxEmptyString);

        m_toRowCtrl->SetValidator(wxDefaultValidator);
        m_toRowCtrl->SetValue(wxEmptyString);

        m_formatModeCtrl->SetValidator(wxDefaultValidator);
        m_formatModeCtrl->SetSelection(0);        

        m_borderModeCtrl->SetValidator(wxDefaultValidator);
        m_borderModeCtrl->SetSelection(0);        

        m_cmdParagraphStyleNameCtrl->SetValidator(wxDefaultValidator);
        m_cmdParagraphStyleNameCtrl->SetValue(wxEmptyString);

        m_cellAttrDescrCtrl->SetValue(wxEmptyString);
        m_paraAttrDescrCtrl->SetValue(wxEmptyString);

        m_ignoreEvents = false;
        
        m_currentCmd = -1;
    }
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COMMANDS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCommandsSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        ShowCommand(event.GetSelection());
        
        if (m_previewSelectionOnly->GetValue())
        {
            ShowPreview();
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextTableTemplateEditor::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if ((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization())
        ShowHelp(this);
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextTableTemplateEditor::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization());
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextTableTemplateEditor::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextTableTemplateEditor bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextTableTemplateEditor bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextTableTemplateEditor::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextTableTemplateEditor icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextTableTemplateEditor icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR
 */

/// Shows the attribute editing dialog and sets the attribute if successful
bool wxRichTextTableTemplateEditor::ShowAttributeEditor(wxRichTextAttr* attr, bool forParagraphAttributes)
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

void wxRichTextTableTemplateEditor::ShowAttrDescription(const wxRichTextAttr& attr, wxTextCtrl* textCtrl, bool forParagraphAttributes)
{
    wxString descr;
    if (forParagraphAttributes)
        descr = wxRichTextTableTemplateManager::GetParagraphCharacterAttrDescription(attr);
    else
        descr = wxRichTextTableTemplateManager::GetBoxAttrDescription(attr);
    textCtrl->SetValue(descr);
}

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultCellAttrClick( wxCommandEvent& WXUNUSED(event) )
{
    if (ShowAttributeEditor(& m_template.m_tableAttr, false /* for cells */))
    {
        ShowPreview();
        ShowAttrDescription(m_template.m_tableAttr, m_tableAttrDescrCtrl, false);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultCellAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultCellAttrClick( wxCommandEvent& WXUNUSED(event) )
{
    m_template.m_tableAttr = wxRichTextAttr();
    ShowPreview();
    ShowAttrDescription(m_template.m_tableAttr, m_tableAttrDescrCtrl, false);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultCellAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && !m_template.m_tableAttr.IsDefault());
}

#if 0
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultParaAttrClick( wxCommandEvent& WXUNUSED(event) )
{
    if (ShowAttributeEditor(& m_template.m_defaultParagraphFormattingAttr, true /* for paragraphs */))
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetDefaultParaAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultParaAttrClick( wxCommandEvent& WXUNUSED(event) )
{
    m_template.m_defaultParagraphFormattingAttr = wxRichTextAttr();
    ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearDefaultParaAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_template.m_defaultParagraphFormattingAttr.IsDefault());
}
#endif

/*!
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountUpdated( wxSpinEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountUpdated( wxSpinEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleTextTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

#if 0
/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DEFAULT_PARA_STYLE_NAME
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDefaultParaStyleNameTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_ignoreEvents)
        ShowPreview();
}
#endif

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextTableTemplateEditor::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    
    if (m_template.GetName().IsEmpty())
    {
        wxMessageBox(_("Please specify a name."), _("Template Editor"), wxOK|wxICON_INFORMATION, this);
        return;
    }
    
    if (m_originalName != m_template.GetName())
    {
        if (GetTemplateManager() && GetTemplateManager()->GetTemplates().FindByName(m_template.GetName()) != -1)
        {
            wxMessageBox(_("Sorry, this name was taken. Please choose another."), _("Template Editor"), wxOK|wxICON_INFORMATION, this);
            return;
        }
    }
    
    // Make sure the current command is saved
    ShowCommand(-1);
    
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wxRichTextTableTemplateEditor::OnOkUpdate( wxUpdateUIEvent& event )
{
    // JACS
    //event.Enable(m_template.GetCommands().GetCount() > 0);
    event.Enable(true);
}

/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW_COMMAND_ONLY
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorPreviewCommandOnlyClick( wxCommandEvent& WXUNUSED(event) )
{
    ShowPreview();
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromColUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToColUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFromRowUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorToRowUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFormatModeSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorFormatModeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DESCRIPTION
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDescriptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

#if 0
/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DEFAULT_PARA_STYLE_NAME
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDefaultParaStyleNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}
#endif

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleTextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleColCountUIUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSampleRowCountUIUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorBorderModeSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorBorderModeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && (m_currentCmd != -1));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetCellAttrClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        if (ShowAttributeEditor(& cmd.m_cellAttr, false /* cell */))
        {
            ShowPreview();        
            ShowAttrDescription(cmd.m_cellAttr, m_cellAttrDescrCtrl, false);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetCellAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearCellAttrClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        cmd.m_cellAttr = wxRichTextAttr();
        ShowPreview();        
        ShowAttrDescription(cmd.m_cellAttr, m_cellAttrDescrCtrl, false);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearCellAttrUpdate( wxUpdateUIEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        event.Enable(GetEditable() && !cmd.m_cellAttr.IsDefault());
    }
    else
        event.Enable(false);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetParaAttrClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        if (ShowAttributeEditor(& cmd.m_paragraphFormattingAttr, true /* paragraph */))
        {
            ShowPreview();        
            ShowAttrDescription(cmd.m_paragraphFormattingAttr, m_paraAttrDescrCtrl, true);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorSetParaAttrUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearParaAttrClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        cmd.m_paragraphFormattingAttr = wxRichTextAttr();
        ShowPreview();        
        ShowAttrDescription(cmd.m_paragraphFormattingAttr, m_paraAttrDescrCtrl, true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorClearParaAttrUpdate( wxUpdateUIEvent& event )
{
    if (m_currentCmd != -1)
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        event.Enable(GetEditable() && !cmd.m_paragraphFormattingAttr.IsDefault());
    }
    else
        event.Enable(false);
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
 */

void wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameTextUpdated( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
 */

void wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
        ShowPreview();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
 */

void wxRichTextTableTemplateEditor::OnTextctrlidRichtexttabletemplateeditorParaStyleNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_NAME
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ADD
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAddClick( wxCommandEvent& event )
{
    if (!GetEditable())
        return;
    
    wxString name = wxGetTextFromUser(_("New command name:"), _("Add Command"), wxEmptyString, this);
    if (name.IsEmpty())
        return;
    if (m_template.FindCommandByName(name) != -1)
        wxMessageBox(_("Sorry, this name was already taken. Please choose another."), _("Add Command"), wxOK|wxICON_INFORMATION, this);
    else
    {
        ShowCommand(-1);
        wxRichTextTableTemplateCmd cmd(name);
        m_template.AddCommand(cmd);
        m_commandListBox->Append(name);
        ShowCommand(m_commandListBox->GetCount()-1);
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ADD
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDeleteClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1 && GetEditable())
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        
        int ans = wxMessageBox(wxString::Format(_("Do you really wish to delete command %s?"), cmd.m_name.c_str()), _("Delete Command"), wxYES_NO|wxICON_QUESTION, this);
        if (ans == wxYES)
        {
            int idx = m_currentCmd;
            ShowCommand(-1);
            m_template.GetCommands().RemoveAt(idx);
            FillCommandList();
            ShowPreview();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorRenameClick( wxCommandEvent& event )
{
    if (m_currentCmd != -1 && GetEditable())
    {
        wxRichTextTableTemplateCmd& cmd = m_template.GetCommands()[(size_t) m_currentCmd];
        
        wxString name = wxGetTextFromUser(_("New command name:"), _("Rename Command"), cmd.m_name, this);
        if (name.IsEmpty() || name == cmd.m_name)
            return;
        if (m_template.FindCommandByName(name) != -1)
            wxMessageBox(_("Sorry, this name was already taken. Please choose another."), _("Rename Command"), wxOK|wxICON_INFORMATION, this);
        else
        {
            m_commandPanel->TransferDataFromWindow();
            
            cmd.m_name = name;
            m_commandListBox->SetString(m_currentCmd, name);

            m_commandPanel->TransferDataToWindow();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorRenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMoveupClick( wxCommandEvent& event )
{
    if (GetEditable() && m_currentCmd != -1 && m_currentCmd > 0)
    {
        int fromIdx = m_currentCmd;
        int toIdx = m_currentCmd-1;

        wxRichTextTableTemplateCmd& fromCmd = m_template.GetCommands()[fromIdx];
        wxRichTextTableTemplateCmd& toCmd = m_template.GetCommands()[toIdx];

        ShowCommand(-1);

        // Swap
        wxRichTextTableTemplateCmd tmpCmd = toCmd;
        toCmd = fromCmd;
        fromCmd = tmpCmd;

        m_commandListBox->SetString(toIdx, toCmd.m_name);
        m_commandListBox->SetString(fromIdx, fromCmd.m_name);

        ShowCommand(toIdx);
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMoveupUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1 && m_currentCmd > 0);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMovedownClick( wxCommandEvent& event )
{
    if (GetEditable() && m_currentCmd != -1 && m_currentCmd < (int)(m_template.GetCommands().GetCount()-1))
    {
        int fromIdx = m_currentCmd;
        int toIdx = m_currentCmd+1;

        wxRichTextTableTemplateCmd& fromCmd = m_template.GetCommands()[fromIdx];
        wxRichTextTableTemplateCmd& toCmd = m_template.GetCommands()[toIdx];

        ShowCommand(-1);
        
        // Swap
        wxRichTextTableTemplateCmd tmpCmd = toCmd;
        toCmd = fromCmd;
        fromCmd = tmpCmd;

        m_commandListBox->SetString(toIdx, toCmd.m_name);
        m_commandListBox->SetString(fromIdx, fromCmd.m_name);

        ShowCommand(toIdx);
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorMovedownUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1 && m_currentCmd < (int)(m_template.GetCommands().GetCount()-1));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllColumnsClick( wxCommandEvent& event )
{
    if (GetEditable() && m_currentCmd != -1)
    {
        m_ignoreEvents = true;

        m_fromColCtrl->SetValue(wxT("1"));
        m_toColCtrl->SetValue(wxT("$LASTCOL$"));
        
        m_commandPanel->TransferDataFromWindow();
        m_ignoreEvents = false;
        
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllColumnsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllRowsClick( wxCommandEvent& event )
{
    if (GetEditable() && m_currentCmd != -1)
    {
        m_ignoreEvents = true;

        m_fromRowCtrl->SetValue(wxT("1"));
        m_toRowCtrl->SetValue(wxT("$LASTROW$"));
        
        m_commandPanel->TransferDataFromWindow();
        m_ignoreEvents = false;
        
        ShowPreview();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorAllRowsUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable() && m_currentCmd != -1);
}

/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCollapseBordersClick( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        ShowPreview();
        ShowAttrDescription(m_template.m_tableAttr, m_tableAttrDescrCtrl, false);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS
 */

void wxRichTextTableTemplateEditor::OnRichtexttabletemplateeditorCollapseBordersUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditable());
}
