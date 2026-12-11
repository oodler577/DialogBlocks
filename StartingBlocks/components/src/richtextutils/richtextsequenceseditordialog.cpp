/////////////////////////////////////////////////////////////////////////////
// Name:        richtextsequenceseditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/03/2015 07:20:17
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#if wxHAVE_RICHTEXT2

#include "datautils/datautils.h"
#include "richtextutils/richtextsequenceseditordialog.h"
#include "richtextutils/richtextutils.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

/*
 * wxRichTextSequencesEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextSequencesEditorDialog, wxDialog )

/*
 * wxRichTextSequencesEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextSequencesEditorDialog, wxDialog )

////@begin wxRichTextSequencesEditorDialog event table entries
    EVT_LISTBOX( ID_RICHTEXTSEQUENCESEDITORDIALOG_LISTBOX, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogListboxSelected )
    EVT_BUTTON( ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogAddClick )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogAddUpdate )
    EVT_BUTTON( ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogDeleteUpdate )
    EVT_CHOICE( ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogNumberingSelected )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_RESTART_LEVEL, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_TEXT( ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogSeparatorTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_TEXT( ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogLevelSeparatorTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_CHECKBOX( ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogShowLevelClick )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_TEXT( ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogCategoryLabelTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_POSITION, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_PARAGRAPH_STYLE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_FIGURE_PARAGRAPH_STYLE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFigureParagraphStyleUpdate )
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_IMAGE_STYLE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogImageStyleUpdate )
#endif

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_INSERT_BOX, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogInsertBoxUpdate )
#endif

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_BOX_STYLE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogBoxStyleUpdate )
#endif

    EVT_UPDATE_UI( ID_RICHTEXTSEQUENCESEDITORDIALOG_CONTAINER_BOX_STYLE, wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogContainerBoxStyleUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextSequencesEditorDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextSequencesEditorDialog::OnHelpUpdate )
////@end wxRichTextSequencesEditorDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextSequencesEditorDialog::sm_uiCustomization = NULL;
long               wxRichTextSequencesEditorDialog::sm_helpId = -1;

/*
 * wxRichTextSequencesEditorDialog constructors
 */

wxRichTextSequencesEditorDialog::wxRichTextSequencesEditorDialog()
{
    Init();
}

wxRichTextSequencesEditorDialog::wxRichTextSequencesEditorDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextSequencesEditorDialog creator
 */

bool wxRichTextSequencesEditorDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextSequencesEditorDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextSequencesEditorDialog creation
    return true;
}

/*
 * wxRichTextSequencesEditorDialog destructor
 */

wxRichTextSequencesEditorDialog::~wxRichTextSequencesEditorDialog()
{
////@begin wxRichTextSequencesEditorDialog destruction
////@end wxRichTextSequencesEditorDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextSequencesEditorDialog::Init()
{
    m_disableUpdates = false;
    m_readOnly = false;
    m_currentSequence = -1;
    m_styleSheet = NULL;
    m_advancedStylePreview = false;

////@begin wxRichTextSequencesEditorDialog member initialisation
    m_listBox = NULL;
    m_numberingStyleCtrl = NULL;
    m_restartLevelCtrl = NULL;
    m_labelSeparatorCtrl = NULL;
    m_levelSeparatorCtrl = NULL;
    m_showLevelCtrl = NULL;
    m_labelCtrl = NULL;
    m_previewCtrl = NULL;
    m_positionCtrl = NULL;
    m_paragraphStyleCtrl = NULL;
    m_figureParagraphStyleCtrl = NULL;
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    m_imageStyleCtrl = NULL;
#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    m_insertBoxCtrl = NULL;
#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    m_boxStyleCtrl = NULL;
#endif
    m_containerBoxParagraphStyle = NULL;
////@end wxRichTextSequencesEditorDialog member initialisation
}

/*
 * Control creation for wxRichTextSequencesEditorDialog
 */

void wxRichTextSequencesEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextSequencesEditorDialog content construction
    wxRichTextSequencesEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Sequences:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_listBoxStrings;
    m_listBox = new wxListBox( itemDialog1, ID_RICHTEXTSEQUENCESEDITORDIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(160, 74)), m_listBoxStrings, wxLB_SINGLE );
    m_listBox->SetHelpText(_("The available sequence definitions."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_listBox->SetToolTip(_("The available sequence definitions."));
    itemBoxSizer5->Add(m_listBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemDialog1, ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton8->SetHelpText(_("Adds a new item."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        itemButton8->SetToolTip(_("Adds a new item."));
    itemBoxSizer7->Add(itemButton8, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        itemButton9->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer7->Add(itemButton9, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook10 = new wxNotebook( itemDialog1, ID_RICHTEXTSEQUENCESEDITORDIALOG_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel11 = new wxPanel( itemNotebook10, ID_RICHTEXTSEQUENCESEDITORDIALOG_FORMATTING_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel11->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemPanel11->SetSizer(itemBoxSizer12);

    wxFlexGridSizer* itemFlexGridSizer13 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer12->Add(itemFlexGridSizer13, 0, wxGROW, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
    wxStaticText* itemStaticText14 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Numbering style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxArrayString m_numberingStyleCtrlStrings;
    m_numberingStyleCtrl = new wxChoice( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING, wxDefaultPosition, wxDefaultSize, m_numberingStyleCtrlStrings, 0 );
    m_numberingStyleCtrl->SetHelpText(_("The numbering style."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_numberingStyleCtrl->SetToolTip(_("The numbering style."));
    itemFlexGridSizer13->Add(m_numberingStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Restart at level:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText16, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxArrayString m_restartLevelCtrlStrings;
    m_restartLevelCtrl = new wxChoice( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_RESTART_LEVEL, wxDefaultPosition, wxDefaultSize, m_restartLevelCtrlStrings, 0 );
    m_restartLevelCtrl->SetHelpText(_("The heading level at which the sequence should restart."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_restartLevelCtrl->SetToolTip(_("The heading level at which the sequence should restart."));
    itemFlexGridSizer13->Add(m_restartLevelCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Label separator:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText18, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    m_labelSeparatorCtrl = new wxTextCtrl( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel11, wxSize(53, -1)), 0 );
    m_labelSeparatorCtrl->SetHelpText(_("A separator inserted after the sequence number."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_labelSeparatorCtrl->SetToolTip(_("A separator inserted after the sequence number."));
    itemFlexGridSizer13->Add(m_labelSeparatorCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxStaticText* itemStaticText20 = new wxStaticText( itemPanel11, wxID_STATIC, _("L&evel separator:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText20, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer13->Add(itemBoxSizer21, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
    m_levelSeparatorCtrl = new wxTextCtrl( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel11, wxSize(53, -1)), 0 );
    m_levelSeparatorCtrl->SetHelpText(_("A separator between the level number and the sequence number."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_levelSeparatorCtrl->SetToolTip(_("A separator between the level number and the sequence number."));
    itemBoxSizer21->Add(m_levelSeparatorCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    m_showLevelCtrl = new wxCheckBox( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL, _("Show &level"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showLevelCtrl->SetValue(false);
    m_showLevelCtrl->SetHelpText(_("Prepend the section number to the sequence number."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_showLevelCtrl->SetToolTip(_("Prepend the section number to the sequence number."));
    itemBoxSizer21->Add(m_showLevelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxStaticText* itemStaticText24 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Label:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText24, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    m_labelCtrl = new wxTextCtrl( itemPanel11, ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_labelCtrl->SetHelpText(_("A label to be placed next to the number, such as Illustration or Figure."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_labelCtrl->SetToolTip(_("A label to be placed next to the number, such as Illustration or Figure."));
    itemFlexGridSizer13->Add(m_labelCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    itemFlexGridSizer13->Add(wxDLG_UNIT(itemPanel11, wxSize(5, -1)).x, wxDLG_UNIT(itemPanel11, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
#endif

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    itemFlexGridSizer13->Add(wxDLG_UNIT(itemPanel11, wxSize(5, -1)).x, wxDLG_UNIT(itemPanel11, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
#endif

    itemFlexGridSizer13->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer1 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer12->Add(itemBoxSizer1, 0, wxGROW, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
    itemBoxSizer1->Add(wxDLG_UNIT(itemPanel11, wxSize(5, -1)).x, wxDLG_UNIT(itemPanel11, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer1->Add(itemBoxSizer4, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);
    wxStaticText* itemStaticText5 = new wxStaticText( itemPanel11, wxID_STATIC, _("Preview"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    m_previewCtrl = new wxStaticText( itemPanel11, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer4->Add(m_previewCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel11, wxSize(3, -1)).x);

    itemNotebook10->AddPage(itemPanel11, _("Format"));

    wxPanel* itemPanel28 = new wxPanel( itemNotebook10, ID_RICHTEXTSEQUENCESEDITORDIALOG_STYLES_PAGE, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel28->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxVERTICAL);
    itemPanel28->SetSizer(itemBoxSizer29);

    wxFlexGridSizer* itemFlexGridSizer30 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer29->Add(itemFlexGridSizer30, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);
    wxStaticText* itemStaticText31 = new wxStaticText( itemPanel28, wxID_STATIC, _("Caption &position:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer30->Add(itemStaticText31, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxArrayString m_positionCtrlStrings;
    m_positionCtrlStrings.Add(_("Above"));
    m_positionCtrlStrings.Add(_("Below"));
    m_positionCtrl = new wxChoice( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_POSITION, wxDefaultPosition, wxDefaultSize, m_positionCtrlStrings, 0 );
    m_positionCtrl->SetStringSelection(_("Below"));
    m_positionCtrl->SetHelpText(_("The position of the caption."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_positionCtrl->SetToolTip(_("The position of the caption."));
    itemFlexGridSizer30->Add(m_positionCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxStaticText* itemStaticText33 = new wxStaticText( itemPanel28, wxID_STATIC, _("Caption paragraph &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer30->Add(itemStaticText33, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxArrayString m_paragraphStyleCtrlStrings;
    m_paragraphStyleCtrl = new wxComboBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_PARAGRAPH_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_paragraphStyleCtrlStrings, wxCB_DROPDOWN );
    m_paragraphStyleCtrl->SetHelpText(_("A paragraph style for captions."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_paragraphStyleCtrl->SetToolTip(_("A paragraph style for captions."));
    itemFlexGridSizer30->Add(m_paragraphStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxStaticText* itemStaticText35 = new wxStaticText( itemPanel28, wxID_STATIC, _("Figure paragraph s&tyle:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer30->Add(itemStaticText35, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxArrayString m_figureParagraphStyleCtrlStrings;
    m_figureParagraphStyleCtrl = new wxComboBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_FIGURE_PARAGRAPH_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_figureParagraphStyleCtrlStrings, wxCB_DROPDOWN );
    m_figureParagraphStyleCtrl->SetHelpText(_("A paragraph style for the figure (such as an image or table)."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_figureParagraphStyleCtrl->SetToolTip(_("A paragraph style for the figure (such as an image or table)."));
    itemFlexGridSizer30->Add(m_figureParagraphStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxStaticText* itemStaticText37 = new wxStaticText( itemPanel28, wxID_STATIC, _("&Figure box style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer30->Add(itemStaticText37, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);
#endif

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxArrayString m_imageStyleCtrlStrings;
    m_imageStyleCtrl = new wxComboBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_IMAGE_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_imageStyleCtrlStrings, wxCB_DROPDOWN );
    m_imageStyleCtrl->SetHelpText(_("An optional box style to apply to the figure object, such as an image or table."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_imageStyleCtrl->SetToolTip(_("An optional box style to apply to the figure object, such as an image or table."));
    itemFlexGridSizer30->Add(m_imageStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);
#endif

    itemFlexGridSizer30->Add(wxDLG_UNIT(itemPanel28, wxSize(5, -1)).x, wxDLG_UNIT(itemPanel28, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    itemFlexGridSizer30->Add(wxDLG_UNIT(itemPanel28, wxSize(5, -1)).x, wxDLG_UNIT(itemPanel28, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    m_insertBoxCtrl = new wxCheckBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_INSERT_BOX, _("Insert text &box container:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_insertBoxCtrl->SetValue(false);
    m_insertBoxCtrl->SetHelpText(_("Check to wrap the illustration and caption in a text box."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_insertBoxCtrl->SetToolTip(_("Check to wrap the illustration and caption in a text box."));
    itemFlexGridSizer30->Add(m_insertBoxCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);
#endif

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxArrayString m_boxStyleCtrlStrings;
    m_boxStyleCtrl = new wxComboBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_boxStyleCtrlStrings, wxCB_DROPDOWN );
    m_boxStyleCtrl->SetHelpText(_("An optional style for the box surrounding the figure and caption."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_boxStyleCtrl->SetToolTip(_("An optional style for the box surrounding the figure and caption."));
    itemFlexGridSizer30->Add(m_boxStyleCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);
#endif

    wxStaticText* itemStaticText43 = new wxStaticText( itemPanel28, wxID_STATIC, _("C&ontainer paragraph style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer30->Add(itemStaticText43, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    wxArrayString m_containerBoxParagraphStyleStrings;
    m_containerBoxParagraphStyle = new wxComboBox( itemPanel28, ID_RICHTEXTSEQUENCESEDITORDIALOG_CONTAINER_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_containerBoxParagraphStyleStrings, wxCB_DROPDOWN );
    m_containerBoxParagraphStyle->SetHelpText(_("The paragraph style for the text box inserted around the figure and caption."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        m_containerBoxParagraphStyle->SetToolTip(_("The paragraph style for the text box inserted around the figure and caption."));
    itemFlexGridSizer30->Add(m_containerBoxParagraphStyle, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel28, wxSize(3, -1)).x);

    itemFlexGridSizer30->AddGrowableCol(1);

    itemNotebook10->AddPage(itemPanel28, _("Styles"));

    itemBoxSizer3->Add(itemNotebook10, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine45 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine45, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer46 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer46, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton47 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton47->SetDefault();
    itemButton47->SetHelpText(_("Confirms your changes."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        itemButton47->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer46->AddButton(itemButton47);

    wxButton* itemButton48 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton48->SetHelpText(_("Cancels this operation."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        itemButton48->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer46->AddButton(itemButton48);

    wxButton* itemButton49 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton49->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextSequencesEditorDialog::ShowToolTips())
        itemButton49->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer46->AddButton(itemButton49);

    itemStdDialogButtonSizer46->Realize();

////@end wxRichTextSequencesEditorDialog content construction

    m_numberStyleNames = DataUtilities::StringToArray(wxT("(none)|1,2,3|i,ii,iii|I,II,III|a,b,c|A,B,C"), wxT("|"));

    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_NONE);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ARABIC);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER);
    m_numberStyleIds.Add(wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER);

    m_numberingStyleCtrl->Freeze();
    m_numberingStyleCtrl->Append(m_numberStyleNames);
    m_numberingStyleCtrl->Thaw();

    m_restartLevelCtrl->Freeze();
    m_restartLevelCtrl->Append(DataUtilities::StringToArray(wxT("(none)|1|2|3|4|5|6|7|8|9|10"), wxT("|")));
    m_restartLevelCtrl->Thaw();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextSequencesEditorDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextSequencesEditorDialog::FillSequenceList(int sel)
{
    ShowSequence(-1);

    m_disableUpdates = true;
    m_listBox->Freeze();
    m_listBox->Clear();
    size_t i;
    for (i = 0; i < m_data.GetDefinitions().GetCount(); i++)
    {
        m_listBox->Append(m_data.GetDefinitions()[i].GetName());
    }
    m_listBox->Thaw();
    m_disableUpdates = false;

    if (sel != -1)
        ShowSequence(sel);
}

void wxRichTextSequencesEditorDialog::ShowSequence(int seq)
{
    m_disableUpdates = true;
    if (m_currentSequence != -1)
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        if (m_numberingStyleCtrl->GetSelection() != wxNOT_FOUND)
            def.m_numberingStyle = m_numberStyleIds[m_numberingStyleCtrl->GetSelection()];

        if (m_restartLevelCtrl->GetSelection() != wxNOT_FOUND)
            def.m_restartAtLevel = m_restartLevelCtrl->GetSelection() - 1;

        def.m_separator = m_labelSeparatorCtrl->GetValue();
        def.m_chapterNumberSeparator = m_levelSeparatorCtrl->GetValue();
        def.m_showChapterNumbering = m_showLevelCtrl->GetValue();
        def.m_label = m_labelCtrl->GetValue();
        def.m_position = m_positionCtrl->GetSelection();

        if (m_paragraphStyleCtrl->GetValue() == wxT("(none)"))
            def.m_paragraphStyle = wxEmptyString;
        else
            def.m_paragraphStyle = m_paragraphStyleCtrl->GetValue();

        if (m_figureParagraphStyleCtrl->GetValue() == wxT("(none)"))
            def.m_figureParagraphStyle = wxEmptyString;
        else
            def.m_figureParagraphStyle = m_figureParagraphStyleCtrl->GetValue();

#ifdef USE_ENHANCED_CAPTION_CONTROLS
        if (m_imageStyleCtrl->GetValue() == wxT("(none)"))
            def.m_imageStyle = wxEmptyString;
        else
            def.m_imageStyle = m_imageStyleCtrl->GetValue();

        if (m_insertBoxCtrl->GetValue())
        {
            def.m_insertBox = true;

            // Don't test selection here, because in TransferDataFromWindow it can be
            // become zero even if wasn't before! Possibly because selection wasn't set
            // at the same time as setting the value.
            if (m_boxStyleCtrl->GetValue() == wxT("(none)"))
                def.m_boxStyle = wxEmptyString;
            else
                def.m_boxStyle = m_boxStyleCtrl->GetValue();
                
            if (m_containerBoxParagraphStyle->GetValue() == wxT("(none)"))
                def.m_boxParagraphStyle = wxEmptyString;
            else
                def.m_boxParagraphStyle = m_containerBoxParagraphStyle->GetValue();
        }
        else
        {
            def.m_insertBox = false;
            def.m_boxStyle = wxEmptyString;
            def.m_boxParagraphStyle = wxEmptyString;
        }
#endif
    }
    
    m_currentSequence = seq;

    if (m_currentSequence != -1)
    {
        if (m_listBox->GetSelection() != m_currentSequence)
            m_listBox->SetSelection(m_currentSequence);

        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        int idx = m_numberStyleIds.Index(def.m_numberingStyle);
        if (idx != wxNOT_FOUND)
            m_numberingStyleCtrl->SetSelection(idx);

        m_restartLevelCtrl->SetSelection(def.m_restartAtLevel + 1);
        m_labelSeparatorCtrl->SetValue(def.m_separator);
        m_levelSeparatorCtrl->SetValue(def.m_chapterNumberSeparator);
        m_showLevelCtrl->SetValue(def.m_showChapterNumbering);
        m_labelCtrl->SetValue(def.m_label);
        m_positionCtrl->SetSelection(def.m_position);

        if (def.m_paragraphStyle.IsEmpty())
        {
            m_paragraphStyleCtrl->SetSelection(0);
            m_paragraphStyleCtrl->SetValue(wxT("(none)"));
        }
        else
        {
            if (m_paragraphStyleCtrl->FindString(def.m_paragraphStyle) != wxNOT_FOUND)
                m_paragraphStyleCtrl->SetStringSelection(def.m_paragraphStyle);
            m_paragraphStyleCtrl->SetValue(def.m_paragraphStyle);
        }

        if (def.m_figureParagraphStyle.IsEmpty())
        {
            m_figureParagraphStyleCtrl->SetSelection(0);
            m_figureParagraphStyleCtrl->SetValue(wxT("(none)"));
        }
        else
        {
            if (m_figureParagraphStyleCtrl->FindString(def.m_figureParagraphStyle) != wxNOT_FOUND)
                m_figureParagraphStyleCtrl->SetStringSelection(def.m_figureParagraphStyle);
            m_figureParagraphStyleCtrl->SetValue(def.m_figureParagraphStyle);
        }

        if (def.m_boxParagraphStyle.IsEmpty())
        {
            m_containerBoxParagraphStyle->SetSelection(0);
            m_containerBoxParagraphStyle->SetValue(wxT("(none)"));
        }
        else
        {
            if (m_containerBoxParagraphStyle->FindString(def.m_boxParagraphStyle) != wxNOT_FOUND)
                m_containerBoxParagraphStyle->SetStringSelection(def.m_boxParagraphStyle);
            m_containerBoxParagraphStyle->SetValue(def.m_boxParagraphStyle);
        }        
        
#ifdef USE_ENHANCED_CAPTION_CONTROLS
        if (def.m_imageStyle.IsEmpty())
        {
            m_imageStyleCtrl->SetSelection(0);
            m_imageStyleCtrl->SetValue(wxT("(none)"));
        }
        else
        {
            if (m_imageStyleCtrl->FindString(def.m_imageStyle) != wxNOT_FOUND)
                m_imageStyleCtrl->SetStringSelection(def.m_imageStyle);
            m_imageStyleCtrl->SetValue(def.m_imageStyle);
        }
        if (def.m_boxStyle.IsEmpty())
        {
            m_boxStyleCtrl->SetSelection(0);
            m_boxStyleCtrl->SetValue(wxT("(none)"));
        }
        else
        {
            if (m_boxStyleCtrl->FindString(def.m_boxStyle) != wxNOT_FOUND)
                m_boxStyleCtrl->SetStringSelection(def.m_boxStyle);
            m_boxStyleCtrl->SetValue(def.m_boxStyle);
        }
        m_insertBoxCtrl->SetValue(def.m_insertBox);
#endif
    }
    else
    {
        m_numberingStyleCtrl->SetSelection(0);
        m_restartLevelCtrl->SetSelection(0);
        m_labelSeparatorCtrl->SetValue(wxEmptyString);
        m_levelSeparatorCtrl->SetValue(wxEmptyString);
        m_showLevelCtrl->SetValue(false);
        m_labelCtrl->SetValue(wxEmptyString);
        m_positionCtrl->SetSelection(0);
        m_paragraphStyleCtrl->SetSelection(0);
#ifdef USE_ENHANCED_CAPTION_CONTROLS
        m_boxStyleCtrl->SetSelection(0);
        m_imageStyleCtrl->SetSelection(0);
        m_insertBoxCtrl->SetValue(false);
#endif
        m_figureParagraphStyleCtrl->SetSelection(0);
        m_containerBoxParagraphStyle->SetSelection(0);
    }
    
    ShowPreview(seq);
    
    m_disableUpdates = false;
}

void wxRichTextSequencesEditorDialog::ShowPreview(int seq)
{
    if (seq == -1)
    {
        m_previewCtrl->SetLabel(wxEmptyString);
    }
    else if (seq >= 0 && seq < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[seq];
        
        wxString dummyCaption(_("Sample Caption"));
        wxString label;
        wxString bulletNumber = RichTextUtilities::GetListBulletText(1, def.m_numberingStyle);
        label << def.m_label;
        if (!label.IsEmpty())
            label << wxT(" ");
        if (def.m_showChapterNumbering)
        {
            label << wxT("1");
            label << def.m_chapterNumberSeparator;
        }
        label << bulletNumber;
        label << def.m_separator;
        if ((label.Length() == 0) || (label[label.Length()-1] != wxT(' ')))
            label << wxT(" ");
        label << dummyCaption;
        
        m_previewCtrl->SetLabel(label);
    }
}

bool wxRichTextSequencesEditorDialog::TransferDataToWindow()
{
    if (!m_paragraphStyles.IsEmpty())
    {
        wxArrayString paragraphStyles = m_paragraphStyles;
        paragraphStyles.Insert(wxT("(none)"), 0);

        m_paragraphStyleCtrl->Freeze();
        m_paragraphStyleCtrl->Clear();
        m_paragraphStyleCtrl->Append(paragraphStyles);
        m_paragraphStyleCtrl->Thaw();

        m_figureParagraphStyleCtrl->Freeze();
        m_figureParagraphStyleCtrl->Clear();
        m_figureParagraphStyleCtrl->Append(paragraphStyles);
        m_figureParagraphStyleCtrl->Thaw();

        m_containerBoxParagraphStyle->Freeze();
        m_containerBoxParagraphStyle->Clear();
        m_containerBoxParagraphStyle->Append(paragraphStyles);
        m_containerBoxParagraphStyle->Thaw();
    }
    
#ifdef USE_ENHANCED_CAPTION_CONTROLS
    wxArrayString boxStyles = m_boxStyles;
    boxStyles.Insert(wxT("(none)"), 0);

    m_boxStyleCtrl->Freeze();
    m_boxStyleCtrl->Clear();
    m_boxStyleCtrl->Append(boxStyles);
    m_boxStyleCtrl->Thaw();
    
    m_imageStyleCtrl->Freeze();
    m_imageStyleCtrl->Clear();
    m_imageStyleCtrl->Append(boxStyles);
    m_imageStyleCtrl->Thaw();
#endif
    
    FillSequenceList(m_data.GetDefinitions().GetCount() > 0 ? 0 : -1);
    
    if (!m_categorySelection.IsEmpty() && m_listBox->FindString(m_categorySelection) != wxNOT_FOUND)
        ShowSequence(m_listBox->FindString(m_categorySelection));
        
    return wxDialog::TransferDataToWindow();
}

bool wxRichTextSequencesEditorDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    if (m_currentSequence != -1)
        m_categorySelection = m_listBox->GetString(m_currentSequence);

    ShowSequence(-1);

    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextSequencesEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextSequencesEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextSequencesEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextSequencesEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextSequencesEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextSequencesEditorDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextSequencesEditorDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextSequencesEditorDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFieldUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_LISTBOX
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogListboxSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    
    ShowSequence(event.GetSelection());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogAddClick( wxCommandEvent& event )
{
    wxString name = wxGetTextFromUser(_("New sequence name:"), _("Sequence"), wxEmptyString, wxGetTopLevelParent(this));
    if (!name.IsEmpty())
    {
        if (m_data.FindDefinition(name) != wxNOT_FOUND)
        {
            wxMessageBox(_("Sorry, this name was already taken. Please choose another."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }
        
        wxRichTextSequenceDefinition def(name);
        m_data.AddDefinition(def);
        FillSequenceList((int) (m_data.GetDefinitions().GetCount()-1));
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogDeleteClick( wxCommandEvent& event )
{
    if (m_currentSequence != -1)
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        int ans = wxMessageBox(wxString::Format(_("Delete %s?"), def.m_name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
        if (ans == wxNO)
            return;

        int sel = m_currentSequence;
        m_currentSequence = -1;
        m_data.GetDefinitions().RemoveAt(sel);
        FillSequenceList(sel-1);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1);
}

#ifdef USE_ENHANCED_CAPTION_CONTROLS

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_BOX_STYLE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1 && m_insertBoxCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_INSERT_BOX
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogInsertBoxUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_IMAGE_STYLE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogImageStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1);
}

#endif

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_FIGURE_PARAGRAPH_STYLE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogFigureParagraphStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_CONTAINER_BOX_STYLE
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogContainerBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_currentSequence != -1 && m_insertBoxCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogNumberingSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    if (m_currentSequence >= 0 && m_currentSequence < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        def.m_numberingStyle = m_numberStyleIds[m_numberingStyleCtrl->GetSelection()];        
        ShowPreview(m_currentSequence);
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogSeparatorTextUpdated( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    if (m_currentSequence >= 0 && m_currentSequence < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        def.m_separator = m_labelSeparatorCtrl->GetValue();
        ShowPreview(m_currentSequence);
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogLevelSeparatorTextUpdated( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    if (m_currentSequence >= 0 && m_currentSequence < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        def.m_chapterNumberSeparator = m_levelSeparatorCtrl->GetValue();
        ShowPreview(m_currentSequence);
    }
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogShowLevelClick( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    if (m_currentSequence >= 0 && m_currentSequence < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        def.m_showChapterNumbering = m_showLevelCtrl->GetValue();
        ShowPreview(m_currentSequence);
    }
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL
 */

void wxRichTextSequencesEditorDialog::OnRichtextsequenceseditordialogCategoryLabelTextUpdated( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    if (m_currentSequence >= 0 && m_currentSequence < (int) m_data.GetDefinitions().GetCount())
    {
        wxRichTextSequenceDefinition& def = m_data.GetDefinitions()[m_currentSequence];
        def.m_label = m_labelCtrl->GetValue();
        ShowPreview(m_currentSequence);
    }
}

#endif
    // wxHAVE_RICHTEXT2
