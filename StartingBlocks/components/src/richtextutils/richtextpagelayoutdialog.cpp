/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextpagelayoutdialog.cpp
// Purpose:     An editor for page layout properties
// Author:      Julian Smart
// Modified by: 
// Created:     2014-05-14
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "uiutils/uiutils.h"
#include "datautils/floatvalidator.h"
#include "datautils/datautils.h"

#include "wx/paper.h"
#include "richtextutils/richtexteditordialog.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "richtextutils/richtextpagelayoutdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*!
 * wxRichTextPageLayoutDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextPageLayoutDialog, wxDialog )

/*!
 * wxRichTextPageLayoutDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextPageLayoutDialog, wxDialog )

////@begin wxRichTextPageLayoutDialog event table entries
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_STYLE_NAME, wxRichTextPageLayoutDialog::OnUpdateDocumentWritable )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NEXT_STYLE_NAME, wxRichTextPageLayoutDialog::OnUpdateDocumentWritable )
    EVT_CHECKBOX( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageSizeClick )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate )
    EVT_CHOICE( ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPaperSizeSelected )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_MIRROR_MARGINS, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_WIDTH, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCustomSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEIGHT, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCustomSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_LEFT_MARGIN, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_RIGHT_MARGIN, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_TOP_MARGIN, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_BOTTOM_MARGIN, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate )
    EVT_UPDATE_UI( ID_PAGE_STYLE_DIALOG_REGISTER_TRUE_REFERENCE_STYLE, wxRichTextPageLayoutDialog::OnPageStyleDialogRegisterTrueReferenceStyleUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NUMBERING_STYLE, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_PAGE_NUMBER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_NUMBER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageNumberUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_HEADER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_AUTO_FIT_HEIGHT, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_HEADER_SAME, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_HEADER_SAME, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_BUTTON( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageHeaderMorePropertiesClick )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_CHOICE( ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogHeaderSelectionSelected )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_RICHTEXTCTRL, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_BUTTON( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderClick )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_FOOTER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_AUTO_FIT_HEIGHT, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_FOOTER_SAME, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_FOOTER_SAME, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_BUTTON( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageFooterMorePropertiesClick )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_CHOICE( ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogFooterSelectionSelected )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_RICHTEXTCTRL, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_BUTTON( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterClick )
    EVT_UPDATE_UI( ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER, wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextPageLayoutDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextPageLayoutDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextPageLayoutDialog::OnHelpUpdate )
////@end wxRichTextPageLayoutDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextPageLayoutDialog::sm_uiCustomization = NULL;
long               wxRichTextPageLayoutDialog::sm_helpId = -1;
wxRichTextPageStyle wxRichTextPageLayoutDialog::sm_defaultProperties;

/*!
 * wxRichTextPageLayoutDialog constructors
 */

wxRichTextPageLayoutDialog::wxRichTextPageLayoutDialog()
{
    Init();
}

wxRichTextPageLayoutDialog::wxRichTextPageLayoutDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * joTextSectionPropertiesDialog creator
 */

bool wxRichTextPageLayoutDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextPageLayoutDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextPageLayoutDialog creation
    return true;
}


/*!
 * wxRichTextPageLayoutDialog destructor
 */

wxRichTextPageLayoutDialog::~wxRichTextPageLayoutDialog()
{
    delete m_dialogCustomisation;

////@begin wxRichTextPageLayoutDialog destruction
////@end wxRichTextPageLayoutDialog destruction
}


/*!
 * Member initialisation
 */

void wxRichTextPageLayoutDialog::Init()
{
    m_primaryContainerWindow = NULL;
    m_readOnly = false;
    m_dialogCustomisation = NULL;
    
////@begin wxRichTextPageLayoutDialog member initialisation
    m_styleNameCtrl = NULL;
    m_nextStyleNameCtrl = NULL;
    m_usePageSizeCtrl = NULL;
    m_paperSizeCtrl = NULL;
    m_pageWidthCtrl = NULL;
    m_pageHeightCtrl = NULL;
    m_pageLeftCtrl = NULL;
    m_pageRightCtrl = NULL;
    m_pageTopCtrl = NULL;
    m_pageBottomCtrl = NULL;
    m_registerTrueCtrl = NULL;
    m_registerTrueParagraphStyleCtrl = NULL;
    m_numberStyleCtrl = NULL;
    m_specifyStartNumberCtrl = NULL;
    m_headerPanel = NULL;
    m_enableHeaderCtrl = NULL;
    m_headerAutoFitHeight = NULL;
    m_headerMoreProperties = NULL;
    m_headerSelectionCtrl = NULL;
    m_headerRichTextCtrl = NULL;
    m_footerPanel = NULL;
    m_enableFooterCtrl = NULL;
    m_footerAutoFitHeight = NULL;
    m_footerMoreProperties = NULL;
    m_footerSelectionCtrl = NULL;
    m_footerRichTextCtrl = NULL;
////@end wxRichTextPageLayoutDialog member initialisation
}


/*!
 * Control creation for joTextSectionPropertiesDialog
 */

void wxRichTextPageLayoutDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextPageLayoutDialog content construction
    wxRichTextPageLayoutDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook4 = new wxNotebook( itemDialog1, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel5 = new wxPanel( itemNotebook4, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_GENERAL_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemPanel5->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer8, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText9 = new wxStaticText( itemPanel5, wxID_STATIC, _("Style name"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText9->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer8->Add(itemStaticText9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine10 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer8->Add(itemStaticLine10, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer11, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    itemBoxSizer11->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer13 = new wxFlexGridSizer(0, 2, -2, 0);
    itemBoxSizer11->Add(itemFlexGridSizer13, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText14 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_styleNameCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_STYLE_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(133, -1)), 0 );
    m_styleNameCtrl->SetHelpText(_("The page style name."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_styleNameCtrl->SetToolTip(_("The page style name."));
    itemFlexGridSizer13->Add(m_styleNameCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemPanel5, wxID_STATIC, _("Next s&tyle:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer13->Add(itemStaticText16, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_nextStyleNameCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NEXT_STYLE_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(133, -1)), 0 );
    m_nextStyleNameCtrl->SetHelpText(_("The next page style name, used when a new page is created."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_nextStyleNameCtrl->SetToolTip(_("The next page style name, used when a new page is created."));
    itemFlexGridSizer13->Add(m_nextStyleNameCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer19, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_usePageSizeCtrl = new wxCheckBox( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE, _("&Page size and margins"), wxDefaultPosition, wxDefaultSize, 0 );
    m_usePageSizeCtrl->SetValue(false);
    m_usePageSizeCtrl->SetHelpText(_("Check to specify page size, clear to use configuration properties."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_usePageSizeCtrl->SetToolTip(_("Check to specify page size, clear to use configuration properties."));
    m_usePageSizeCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer19->Add(m_usePageSizeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine21 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer19->Add(itemStaticLine21, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer22, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    itemBoxSizer22->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer22->Add(itemBoxSizer24, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer25, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxArrayString m_paperSizeCtrlStrings;
    m_paperSizeCtrl = new wxChoice( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE, wxDefaultPosition, wxDefaultSize, m_paperSizeCtrlStrings, 0 );
    m_paperSizeCtrl->SetHelpText(_("The paper size."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_paperSizeCtrl->SetToolTip(_("The paper size."));
    itemBoxSizer25->Add(m_paperSizeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer25->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer25->Add(itemBoxSizer28, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText29 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Layout:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer28->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxArrayString itemChoice30Strings;
    itemChoice30Strings.Add(_("Right and left"));
    itemChoice30Strings.Add(_("Mirrored"));
    itemChoice30Strings.Add(_("Right only"));
    itemChoice30Strings.Add(_("Left only"));
    wxChoice* itemChoice30 = new wxChoice( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_MIRROR_MARGINS, wxDefaultPosition, wxDefaultSize, itemChoice30Strings, 0 );
    itemChoice30->SetStringSelection(_("Right and left"));
    itemChoice30->SetHelpText(_("The page layout mode."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemChoice30->SetToolTip(_("The page layout mode."));
    itemBoxSizer28->Add(itemChoice30, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer31, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer31->Add(itemBoxSizer32, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    itemBoxSizer32->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer34 = new wxFlexGridSizer(0, 4, -2, 0);
    itemBoxSizer32->Add(itemFlexGridSizer34, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText35 = new wxStaticText( itemPanel5, wxID_STATIC, _("Custom &width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText35, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer36 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer36, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageWidthCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageWidthCtrl->SetHelpText(_("An optional custom page width."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageWidthCtrl->SetToolTip(_("An optional custom page width."));
    itemBoxSizer36->Add(m_pageWidthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText38 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer36->Add(itemStaticText38, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer36->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText40 = new wxStaticText( itemPanel5, wxID_STATIC, _("Custom &height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText40, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer41 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer41, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageHeightCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageHeightCtrl->SetHelpText(_("An optional custom page height."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageHeightCtrl->SetToolTip(_("An optional custom page height."));
    itemBoxSizer41->Add(m_pageHeightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText43 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer41->Add(itemStaticText43, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText44 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Left margin:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText44, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer45, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageLeftCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_LEFT_MARGIN, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageLeftCtrl->SetHelpText(_("The left margin."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageLeftCtrl->SetToolTip(_("The left margin."));
    itemBoxSizer45->Add(m_pageLeftCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText47 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer45->Add(itemStaticText47, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer45->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText49 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Right margin:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText49, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer50 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer50, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageRightCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_RIGHT_MARGIN, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageRightCtrl->SetHelpText(_("The right margin."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageRightCtrl->SetToolTip(_("The right margin."));
    itemBoxSizer50->Add(m_pageRightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText52 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer50->Add(itemStaticText52, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText53 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Top margin:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText53, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer54 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer54, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageTopCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_TOP_MARGIN, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageTopCtrl->SetHelpText(_("The top margin."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageTopCtrl->SetToolTip(_("The top margin."));
    itemBoxSizer54->Add(m_pageTopCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText56 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer54->Add(itemStaticText56, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer54->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText58 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Bottom margin:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer34->Add(itemStaticText58, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer59 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer34->Add(itemBoxSizer59, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_pageBottomCtrl = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_BOTTOM_MARGIN, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    m_pageBottomCtrl->SetHelpText(_("The bottom margin."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_pageBottomCtrl->SetToolTip(_("The bottom margin."));
    itemBoxSizer59->Add(m_pageBottomCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText61 = new wxStaticText( itemPanel5, wxID_STATIC, _("cm"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer59->Add(itemStaticText61, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer31->Add(wxDLG_UNIT(itemPanel5, wxSize(1, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer64 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer64, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    m_registerTrueCtrl = new wxCheckBox( itemPanel5, ID_PAGE_STYLE_DIALOG_REGISTER_TRUE, _("&Register-true text alignment"), wxDefaultPosition, wxDefaultSize, 0 );
    m_registerTrueCtrl->SetValue(false);
    m_registerTrueCtrl->SetHelpText(_("Aligns text to reduce shadows from the page reverse."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_registerTrueCtrl->SetToolTip(_("Aligns text to reduce shadows from the page reverse."));
    m_registerTrueCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer64->Add(m_registerTrueCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine66 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer64->Add(itemStaticLine66, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer67 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer67, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    itemBoxSizer67->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticText* itemStaticText69 = new wxStaticText( itemPanel5, wxID_STATIC, _("R&eference style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer67->Add(itemStaticText69, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxArrayString m_registerTrueParagraphStyleCtrlStrings;
    m_registerTrueParagraphStyleCtrl = new wxComboBox( itemPanel5, ID_PAGE_STYLE_DIALOG_REGISTER_TRUE_REFERENCE_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(147, -1)), m_registerTrueParagraphStyleCtrlStrings, wxCB_DROPDOWN );
    m_registerTrueParagraphStyleCtrl->SetHelpText(_("Paragraphs with this paragraph style, and styles based on it, will be aligned."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_registerTrueParagraphStyleCtrl->SetToolTip(_("Paragraphs with this paragraph style, and styles based on it, will be aligned."));
    itemBoxSizer67->Add(m_registerTrueParagraphStyleCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer72 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer72, 0, wxGROW, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText73 = new wxStaticText( itemPanel5, wxID_STATIC, _("Numbering"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText73->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer72->Add(itemStaticText73, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine74 = new wxStaticLine( itemPanel5, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer72->Add(itemStaticLine74, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer75 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer75, 0, wxALIGN_LEFT, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    itemBoxSizer75->Add(wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel5, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer77 = new wxFlexGridSizer(0, 4, 0, 0);
    itemBoxSizer75->Add(itemFlexGridSizer77, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);
    wxStaticText* itemStaticText78 = new wxStaticText( itemPanel5, wxID_STATIC, _("N&umbering style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer77->Add(itemStaticText78, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxArrayString m_numberStyleCtrlStrings;
    m_numberStyleCtrl = new wxChoice( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NUMBERING_STYLE, wxDefaultPosition, wxDefaultSize, m_numberStyleCtrlStrings, 0 );
    m_numberStyleCtrl->SetHelpText(_("The page numbering style."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_numberStyleCtrl->SetToolTip(_("The page numbering style."));
    itemFlexGridSizer77->Add(m_numberStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    m_specifyStartNumberCtrl = new wxCheckBox( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_PAGE_NUMBER, _("&Start number:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_specifyStartNumberCtrl->SetValue(false);
    m_specifyStartNumberCtrl->SetHelpText(_("Check to specify a start number for this section."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_specifyStartNumberCtrl->SetToolTip(_("Check to specify a start number for this section."));
    itemFlexGridSizer77->Add(m_specifyStartNumberCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl81 = new wxTextCtrl( itemPanel5, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_NUMBER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel5, wxSize(33, -1)), 0 );
    itemTextCtrl81->SetHelpText(_("The optional page start number."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemTextCtrl81->SetToolTip(_("The optional page start number."));
    itemFlexGridSizer77->Add(itemTextCtrl81, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel5, wxSize(3, -1)).x);

    itemNotebook4->AddPage(itemPanel5, _("General"));

    m_headerPanel = new wxPanel( itemNotebook4, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer83 = new wxBoxSizer(wxVERTICAL);
    m_headerPanel->SetSizer(itemBoxSizer83);

    wxBoxSizer* itemBoxSizer84 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer83->Add(itemBoxSizer84, 0, wxGROW|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer85 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer84->Add(itemBoxSizer85, 0, wxGROW, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    m_enableHeaderCtrl = new wxCheckBox( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_HEADER, _("Header"), wxDefaultPosition, wxDefaultSize, 0 );
    m_enableHeaderCtrl->SetValue(false);
    m_enableHeaderCtrl->SetHelpText(_("Check to specify a header."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_enableHeaderCtrl->SetToolTip(_("Check to specify a header."));
    m_enableHeaderCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer85->Add(m_enableHeaderCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine87 = new wxStaticLine( m_headerPanel, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer85->Add(itemStaticLine87, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer88 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer84->Add(itemBoxSizer88, 0, wxGROW, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    itemBoxSizer88->Add(wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_headerPanel, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer90 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer88->Add(itemBoxSizer90, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer91 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer90->Add(itemBoxSizer91, 0, wxGROW, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer92 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer91->Add(itemBoxSizer92, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);
    m_headerAutoFitHeight = new wxCheckBox( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_AUTO_FIT_HEIGHT, _("&Auto-fit height"), wxDefaultPosition, wxDefaultSize, 0 );
    m_headerAutoFitHeight->SetValue(false);
    m_headerAutoFitHeight->SetHelpText(_("Check to choose a suitable height based on content."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_headerAutoFitHeight->SetToolTip(_("Check to choose a suitable height based on content."));
    itemBoxSizer92->Add(m_headerAutoFitHeight, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox94 = new wxCheckBox( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_HEADER_SAME, _("&Same content on first page"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox94->SetValue(false);
    itemCheckBox94->SetHelpText(_("Clear to use different content for first and subsequent pages."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemCheckBox94->SetToolTip(_("Clear to use different content for first and subsequent pages."));
    itemBoxSizer92->Add(itemCheckBox94, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox95 = new wxCheckBox( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_HEADER_SAME, _("Same content on left and &right pages"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox95->SetValue(false);
    itemCheckBox95->SetHelpText(_("Clear to use different content for left and right pages."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemCheckBox95->SetToolTip(_("Clear to use different content for left and right pages."));
    itemBoxSizer92->Add(itemCheckBox95, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    itemBoxSizer91->Add(wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_headerPanel, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    m_headerMoreProperties = new wxButton( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES, _("&More Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_headerMoreProperties->SetHelpText(_("Click to edit margins and more."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_headerMoreProperties->SetToolTip(_("Click to edit margins and more."));
    itemBoxSizer91->Add(m_headerMoreProperties, 0, wxALIGN_TOP|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    itemBoxSizer90->Add(wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_headerPanel, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxTOP, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxArrayString m_headerSelectionCtrlStrings;
    m_headerSelectionCtrlStrings.Add(_("Header"));
    m_headerSelectionCtrlStrings.Add(_("First page header"));
    m_headerSelectionCtrlStrings.Add(_("Left page header"));
    m_headerSelectionCtrl = new wxChoice( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION, wxDefaultPosition, wxDefaultSize, m_headerSelectionCtrlStrings, 0 );
    m_headerSelectionCtrl->SetStringSelection(_("Header"));
    m_headerSelectionCtrl->SetHelpText(_("Choose the kind of header to edit."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_headerSelectionCtrl->SetToolTip(_("Choose the kind of header to edit."));
    itemBoxSizer90->Add(m_headerSelectionCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    m_headerRichTextCtrl = new wxRichTextCtrl( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_RICHTEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_headerPanel, wxSize(67, 49)), wxTE_READONLY|wxWANTS_CHARS );
    itemBoxSizer90->Add(m_headerRichTextCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    wxButton* itemButton101 = new wxButton( m_headerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER, _("&Edit Header"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton101->SetHelpText(_("Click to edit the header."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemButton101->SetToolTip(_("Click to edit the header."));
    itemBoxSizer90->Add(itemButton101, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_headerPanel, wxSize(3, -1)).x);

    itemNotebook4->AddPage(m_headerPanel, _("Header"));

    m_footerPanel = new wxPanel( itemNotebook4, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer103 = new wxBoxSizer(wxVERTICAL);
    m_footerPanel->SetSizer(itemBoxSizer103);

    wxBoxSizer* itemBoxSizer104 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer103->Add(itemBoxSizer104, 1, wxGROW|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer105 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer104->Add(itemBoxSizer105, 0, wxGROW, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    m_enableFooterCtrl = new wxCheckBox( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_FOOTER, _("Footer"), wxDefaultPosition, wxDefaultSize, 0 );
    m_enableFooterCtrl->SetValue(false);
    m_enableFooterCtrl->SetHelpText(_("Check to specify a footer."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_enableFooterCtrl->SetToolTip(_("Check to specify a footer."));
    m_enableFooterCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer105->Add(m_enableFooterCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine107 = new wxStaticLine( m_footerPanel, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer105->Add(itemStaticLine107, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer108 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer104->Add(itemBoxSizer108, 0, wxGROW, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    itemBoxSizer108->Add(wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_footerPanel, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer110 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer108->Add(itemBoxSizer110, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer111 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer110->Add(itemBoxSizer111, 0, wxGROW, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    wxBoxSizer* itemBoxSizer112 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer111->Add(itemBoxSizer112, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);
    m_footerAutoFitHeight = new wxCheckBox( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_AUTO_FIT_HEIGHT, _("&Auto-fit height"), wxDefaultPosition, wxDefaultSize, 0 );
    m_footerAutoFitHeight->SetValue(false);
    m_footerAutoFitHeight->SetHelpText(_("Check to choose a suitable height based on content."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_footerAutoFitHeight->SetToolTip(_("Check to choose a suitable height based on content."));
    itemBoxSizer112->Add(m_footerAutoFitHeight, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox114 = new wxCheckBox( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_FOOTER_SAME, _("&Same content on first page"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox114->SetValue(false);
    itemCheckBox114->SetHelpText(_("Clear to use different content for first and subsequent pages."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemCheckBox114->SetToolTip(_("Clear to use different content for first and subsequent pages."));
    itemBoxSizer112->Add(itemCheckBox114, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox115 = new wxCheckBox( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_FOOTER_SAME, _("Same content on left and &right pages"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox115->SetValue(false);
    itemCheckBox115->SetHelpText(_("Clear to use different content for left and right pages."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemCheckBox115->SetToolTip(_("Clear to use different content for left and right pages."));
    itemBoxSizer112->Add(itemCheckBox115, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    itemBoxSizer111->Add(wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_footerPanel, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    m_footerMoreProperties = new wxButton( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES, _("&More Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_footerMoreProperties->SetHelpText(_("Click to edit margins and more."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_footerMoreProperties->SetToolTip(_("Click to edit margins and more."));
    itemBoxSizer111->Add(m_footerMoreProperties, 0, wxALIGN_TOP|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    itemBoxSizer110->Add(wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x, wxDLG_UNIT(m_footerPanel, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxTOP, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxArrayString m_footerSelectionCtrlStrings;
    m_footerSelectionCtrlStrings.Add(_("Footer"));
    m_footerSelectionCtrlStrings.Add(_("First page footer"));
    m_footerSelectionCtrlStrings.Add(_("Left page footer"));
    m_footerSelectionCtrl = new wxChoice( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION, wxDefaultPosition, wxDefaultSize, m_footerSelectionCtrlStrings, 0 );
    m_footerSelectionCtrl->SetStringSelection(_("Footer"));
    m_footerSelectionCtrl->SetHelpText(_("Choose the kind of footer to edit."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        m_footerSelectionCtrl->SetToolTip(_("Choose the kind of footer to edit."));
    itemBoxSizer110->Add(m_footerSelectionCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    m_footerRichTextCtrl = new wxRichTextCtrl( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_RICHTEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(m_footerPanel, wxSize(67, 49)), wxTE_READONLY|wxWANTS_CHARS );
    itemBoxSizer110->Add(m_footerRichTextCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    wxButton* itemButton121 = new wxButton( m_footerPanel, ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER, _("&Edit Footer"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton121->SetHelpText(_("Click to edit the footer."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemButton121->SetToolTip(_("Click to edit the footer."));
    itemBoxSizer110->Add(itemButton121, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(m_footerPanel, wxSize(3, -1)).x);

    itemNotebook4->AddPage(m_footerPanel, _("Footer"));

    itemBoxSizer3->Add(itemNotebook4, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer122 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer122, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton123 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton123->SetDefault();
    itemButton123->SetHelpText(_("Applies any changes."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemButton123->SetToolTip(_("Applies any changes."));
    itemStdDialogButtonSizer122->AddButton(itemButton123);

    wxButton* itemButton124 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton124->SetHelpText(_("Cancels any changes."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemButton124->SetToolTip(_("Cancels any changes."));
    itemStdDialogButtonSizer122->AddButton(itemButton124);

    wxButton* itemButton125 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton125->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextPageLayoutDialog::ShowToolTips())
        itemButton125->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer122->AddButton(itemButton125);

    itemStdDialogButtonSizer122->Realize();

    // Set validators
    m_styleNameCtrl->SetValidator( wxGenericValidator(& m_properties.m_name) );
    m_nextStyleNameCtrl->SetValidator( wxGenericValidator(& m_properties.m_masterPageStyle.m_nextStyleName) );
    m_usePageSizeCtrl->SetValidator( wxGenericValidator(& m_properties.m_specifyPageSize) );
    itemChoice30->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_layoutMode) );
    m_registerTrueCtrl->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_registerTrue) );
    m_registerTrueParagraphStyleCtrl->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_registerTrueParagraphStyle) );
    m_specifyStartNumberCtrl->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_specifyStartNumber) );
    itemTextCtrl81->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_startNumber) );
    m_enableHeaderCtrl->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_headerStyle.m_enabled) );
    m_headerAutoFitHeight->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_headerStyle.m_autoFitHeight) );
    itemCheckBox94->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_headerStyle.m_sameFirst) );
    itemCheckBox95->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_headerStyle.m_sameLeftRight) );
    m_enableFooterCtrl->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_footerStyle.m_enabled) );
    m_footerAutoFitHeight->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_footerStyle.m_autoFitHeight) );
    itemCheckBox114->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_footerStyle.m_sameFirst) );
    itemCheckBox115->SetValidator( wxGenericValidator(& m_properties.m_pageLayoutStyle.m_footerStyle.m_sameLeftRight) );
////@end wxRichTextPageLayoutDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    m_paperSizeNames.Add(wxT("(custom)"));
    m_paperSizeIds.Add((int) wxPAPER_NONE);

    wxRichTextPaperUtilities::EnumerateNames(m_paperSizeNames, m_paperSizeIds, false /* custom only */);
    wxRichTextPaperUtilities::FilterOutNonBookSizes(m_paperSizeNames, m_paperSizeIds);

    m_paperSizeCtrl->Freeze();
    m_paperSizeCtrl->Append(m_paperSizeNames);
    m_paperSizeCtrl->Thaw();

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

    //m_properties.m_modified = false;

    m_headerRichTextCtrl->GetCaret()->Hide();
    m_footerRichTextCtrl->GetCaret()->Hide();
    
    m_styleNameCtrl->SetFocus();
}

bool wxRichTextPageLayoutDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();
    
    m_registerTrueParagraphStyleCtrl->Freeze();
    m_registerTrueParagraphStyleCtrl->Clear();
    m_registerTrueParagraphStyleCtrl->Append(m_paragraphStyleNames);
    m_registerTrueParagraphStyleCtrl->Thaw();
    
    int idx = -1;
    
    if (m_properties.m_pageLayoutStyle.m_paperSize != wxPAPER_NONE)
        idx = m_paperSizeIds.Index(m_properties.m_pageLayoutStyle.m_paperSize);

    if (idx == wxNOT_FOUND && !m_properties.m_pageLayoutStyle.m_paperSizeName.IsEmpty())
    {
        idx = m_paperSizeNames.Index(m_properties.m_pageLayoutStyle.m_paperSizeName);

        if (idx == wxNOT_FOUND)
        {
            m_paperSizeIds.Add((int) wxPAPER_NONE);
            m_paperSizeNames.Add(m_properties.m_pageLayoutStyle.m_paperSizeName);

            m_paperSizeCtrl->Append(m_properties.m_pageLayoutStyle.m_paperSizeName);
            idx = m_paperSizeCtrl->GetCount()-1;
        }
    }

    if (idx != wxNOT_FOUND)
        m_paperSizeCtrl->SetSelection(idx);
    else
        m_paperSizeCtrl->SetSelection(0);

    wxPrintPaperType* paperType = NULL;
    if (m_properties.m_pageLayoutStyle.m_paperSize != wxPAPER_NONE)
        paperType = wxRichTextPaperUtilities::FindPaperType(m_properties.m_pageLayoutStyle.m_paperSize);
    if (!paperType && !m_properties.m_pageLayoutStyle.m_paperSizeName.IsEmpty())
        paperType = wxRichTextPaperUtilities::FindPaperType(m_properties.m_pageLayoutStyle.m_paperSizeName);

    if (paperType)
    {
        m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth().SetValue(paperType->GetWidth(), wxTEXT_ATTR_UNITS_TENTHS_MM);
        m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight().SetValue(paperType->GetHeight(), wxTEXT_ATTR_UNITS_TENTHS_MM);
    }
    
    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth(), m_pageWidthCtrl);
    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight(), m_pageHeightCtrl);

    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetLeft(), m_pageLeftCtrl);
    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetRight(), m_pageRightCtrl);
    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetTop(), m_pageTopCtrl);
    TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetBottom(), m_pageBottomCtrl);

    idx = m_numberStyleIds.Index(m_properties.m_pageLayoutStyle.m_numberingStyle);
    if (idx != wxNOT_FOUND)
        m_numberStyleCtrl->SetSelection(idx);

    ShowSelectedHeader();
    ShowSelectedFooter();

    return true;
}

bool wxRichTextPageLayoutDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    if (m_paperSizeCtrl->GetSelection() == 0)
    {
        m_properties.m_pageLayoutStyle.m_paperSize = wxPAPER_NONE;
        m_properties.m_pageLayoutStyle.m_paperSizeName = wxEmptyString;
    }
    else if (m_paperSizeCtrl->GetSelection() != wxNOT_FOUND)
    {
        m_properties.m_pageLayoutStyle.m_paperSize = (wxPaperSize) m_paperSizeIds[m_paperSizeCtrl->GetSelection()];
        m_properties.m_pageLayoutStyle.m_paperSizeName = m_paperSizeNames[m_paperSizeCtrl->GetSelection()];
    }

    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth(), m_pageWidthCtrl);
    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight(), m_pageHeightCtrl);

    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetLeft(), m_pageLeftCtrl);
    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetRight(), m_pageRightCtrl);
    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetTop(), m_pageTopCtrl);
    TransferDimensionFromWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetMargins().GetBottom(), m_pageBottomCtrl);

    if (m_numberStyleCtrl->GetSelection() != wxNOT_FOUND)
        m_properties.m_pageLayoutStyle.m_numberingStyle = m_numberStyleIds[m_numberStyleCtrl->GetSelection()];

    return true;
}

// Transfer for cm dimensions
bool wxRichTextPageLayoutDialog::TransferDimensionToWindow(const wxTextAttrDimension& dim, wxTextCtrl* ctrl)
{
    if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
    {
        float value = float(dim.GetValue()) / 100.0;
        ctrl->SetValue(DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.2f"), value)));
    }
    return true;
}

bool wxRichTextPageLayoutDialog::TransferDimensionFromWindow(wxTextAttrDimension& dim, wxTextCtrl* ctrl)
{
    if (ctrl->GetValue().IsEmpty())
        dim.Reset();
    else
    {
        double value = DataUtilities::LocaleIndependentStringToDouble(ctrl->GetValue());
        dim.SetValue(int((value * 100.0) + 0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
    }
    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextPageLayoutDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

void wxRichTextPageLayoutDialog::SetDialogCustomisation(wxRichTextEditorDialogCustomisation* c)
{
    delete m_dialogCustomisation;
    m_dialogCustomisation = c;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextPageLayoutDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextPageLayoutDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextPageLayoutDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextPageLayoutDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextPageLayoutDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextPageLayoutDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextPageLayoutDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextPageLayoutDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_TITLE
 */

void wxRichTextPageLayoutDialog::OnUpdateDocumentWritable( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageCheckModeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCheckPageSizeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_usePageSizeCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for width and height
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogCustomSizeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_usePageSizeCtrl->GetValue() && m_paperSizeCtrl->GetSelection() == 0);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_enableHeaderCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_enableFooterCtrl->GetValue());
}

bool wxRichTextPageLayoutDialog::EditHeaderOrFooter(wxRichTextBuffer& buffer, const wxString& title, bool isHeader)
{
    wxRichTextEditorDialog dialog;

    if (m_dialogCustomisation)
        dialog.SetDialogCustomisation(m_dialogCustomisation->Clone());
        
    dialog.SetMessage(wxT("Content:"));

    dialog.Create(this, wxID_ANY, title);

    wxRichTextEditorContainerWindow* container = dialog.GetRichTextContainer();
    wxRichTextStyleSheet* sheet = container->GetDocumentStyleSheet();
    
    dialog.GetRichTextContainer()->SetEditorEnabled(!IsReadOnly());
    dialog.GetRichTextContainer()->GetRichTextCtrl()->SetEditable(!IsReadOnly());
    if (dialog.GetRichTextContainer()->GetToolBar())
        dialog.GetRichTextContainer()->GetToolBar()->Enable(container->GetEditorEnabled());
    
    // TODO: allow customisation of the dialog:
    // - default para style
    // - toolbar info
    // - rich text control
    // - image cache

    //wxRichTextAttr attr(buffer.GetAttributes());

    wxRichTextAttr attr(buffer.GetAttributes());
    attr.SetFontEncoding(wxFONTENCODING_DEFAULT);
    // Correct a bug where strikethrough was initialised previously. Won't have this buffer-wide.
    attr.SetFlags(attr.GetFlags() & (~wxTEXT_ATTR_FONT_ENCODING|wxTEXT_ATTR_FONT_STRIKETHROUGH));
    buffer.SetAttributes(attr);

    dialog.SetRichText(buffer, sheet);

    int ans = dialog.ShowModal();
    wxRichTextEditorDialog::SetSessionRect(dialog.GetRect());

    if (ans == wxID_OK && container->GetEditorEnabled())
    {
        wxRichTextBuffer buffer2;
        dialog.GetRichText(buffer2);

        buffer.wxRichTextParagraphLayoutBox::Copy(buffer2);

        attr = buffer.GetAttributes();
        attr.SetFontEncoding(wxFONTENCODING_DEFAULT);
        // Correct a bug where strikethrough was initialised previously. Won't have this buffer-wide.
        attr.SetFlags(attr.GetFlags() & (~wxTEXT_ATTR_FONT_ENCODING|wxTEXT_ATTR_FONT_STRIKETHROUGH));
        buffer.SetAttributes(attr);

        // Buffer attributes shouldn't change but editing might change the odd thing;
        // so set the attributes back.
        //buffer.SetAttributes(attr);

        // Ensure if we do an equality test later, adjacent text objects are merged.
        wxRichTextDrawingContext context(NULL);
        buffer.Defragment(context);
        buffer.UpdateRanges();
        
        wxRichTextStyleSheet* styleSheet = container->GetDocumentStyleSheet();
        if (isHeader)
            ShowHeaderFooter(buffer, styleSheet, m_headerRichTextCtrl);
        else
            ShowHeaderFooter(buffer, styleSheet, m_footerRichTextCtrl);

        return true;
    }
    else
        return false;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditHeaderClick( wxCommandEvent& event )
{
    wxRichTextBuffer* buf = NULL;
    if (m_headerSelectionCtrl->GetSelection() == 0)
        buf = & m_properties.m_masterPageStyle.m_header;
    else if (m_headerSelectionCtrl->GetSelection() == 1)
        buf = & m_properties.m_masterPageStyle.m_headerFirstPage;
    else if (m_headerSelectionCtrl->GetSelection() == 2)
        buf = & m_properties.m_masterPageStyle.m_headerLeftPage;
    
    if (buf && EditHeaderOrFooter(* buf, _("Edit Header"), true) && !IsReadOnly())
    {
        // No longer needed
        // m_properties.m_modified = true;
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageEditFooterClick( wxCommandEvent& event )
{
    wxRichTextBuffer* buf = NULL;
    if (m_footerSelectionCtrl->GetSelection() == 0)
        buf = & m_properties.m_masterPageStyle.m_footer;
    else if (m_footerSelectionCtrl->GetSelection() == 1)
        buf = & m_properties.m_masterPageStyle.m_footerFirstPage;
    else if (m_footerSelectionCtrl->GetSelection() == 2)
        buf = & m_properties.m_masterPageStyle.m_footerLeftPage;
    
    if (buf && EditHeaderOrFooter(* buf, _("Edit Footer"), false) && !IsReadOnly())
    {
        // No longer needed
        //m_properties.m_modified = true;
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageFooterMorePropertiesClick( wxCommandEvent& event )
{
    wxRichTextSizePage::ShowFloatingAndAlignmentControls(false);
    wxRichTextSizePage::ShowPositionControls(false);
    wxRichTextSizePage::ShowPositionModeControls(false);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::ShowMinMaxSizeControls(false);

    int pages = wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;
    wxRichTextFormattingDialog formatDlg(pages, this);
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(m_properties.m_pageLayoutStyle.m_footerStyle.m_attr);
    if (formatDlg.ShowModal() == wxID_OK && !IsReadOnly())
    {
        m_properties.m_pageLayoutStyle.m_footerStyle.m_attr = formatDlg.GetAttributes();
    }

    wxRichTextSizePage::ShowFloatingAndAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);
    wxRichTextSizePage::ShowMoveObjectControls(true);
    wxRichTextSizePage::ShowMinMaxSizeControls(true);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageHeaderMorePropertiesClick( wxCommandEvent& event )
{
    wxRichTextSizePage::ShowFloatingAndAlignmentControls(false);
    wxRichTextSizePage::ShowPositionControls(false);
    wxRichTextSizePage::ShowPositionModeControls(false);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::ShowMinMaxSizeControls(false);

    int pages = wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;
    wxRichTextFormattingDialog formatDlg(pages, this);
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(m_properties.m_pageLayoutStyle.m_headerStyle.m_attr);
    if (formatDlg.ShowModal() == wxID_OK && !IsReadOnly())
    {
        m_properties.m_pageLayoutStyle.m_headerStyle.m_attr = formatDlg.GetAttributes();
    }

    wxRichTextSizePage::ShowFloatingAndAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);
    wxRichTextSizePage::ShowMoveObjectControls(true);
    wxRichTextSizePage::ShowMinMaxSizeControls(true);
}

bool wxRichTextPageLayoutDialog::ShowHeaderFooter(wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet, wxRichTextCtrl* ctrl)
{
#if 0 // def __WXDEBUG__
    wxArrayString namesArr1;
    wxString names1;
    RichTextUtilities::GetParagraphStyleNames(styleSheet, namesArr1);
    names1 = DataUtilities::ArrayToString(namesArr1, wxT(", "));
    wxMessageBox(names1);
#endif

    ctrl->Clear();
    if (buffer.GetChildCount() > 0)
    {
        ctrl->GetBuffer().wxRichTextParagraphLayoutBox::Copy(buffer);
        if (styleSheet)
        {
            wxAutomaticStylesHelper helper(& ctrl->GetBuffer());
            helper.ApplyStyleSheet(styleSheet);
        }

        ctrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
        ctrl->Refresh();

        //ctrl->GetFocusObject()->InsertParagraphsWithUndo(& ctrl->GetBuffer(), 0, buffer, ctrl, 0);
    }
    return true;
}

bool wxRichTextPageLayoutDialog::ShowSelectedHeader()
{
    wxRichTextStyleSheet* styleSheet = NULL;
    if (GetDialogCustomisation())
        styleSheet = GetDialogCustomisation()->GetLocalStyleSheet();

    wxRichTextBuffer* buf = NULL;
    if (m_headerSelectionCtrl->GetSelection() == 0)
        buf = & m_properties.m_masterPageStyle.m_header;
    else if (m_headerSelectionCtrl->GetSelection() == 1)
        buf = & m_properties.m_masterPageStyle.m_headerFirstPage;
    else if (m_headerSelectionCtrl->GetSelection() == 2)
        buf = & m_properties.m_masterPageStyle.m_headerLeftPage;

    if (buf)
        ShowHeaderFooter(* buf, styleSheet, m_headerRichTextCtrl);
    return true;
}

bool wxRichTextPageLayoutDialog::ShowSelectedFooter()
{
    wxRichTextStyleSheet* styleSheet = NULL;
    if (GetDialogCustomisation())
        styleSheet = GetDialogCustomisation()->GetLocalStyleSheet();

    wxRichTextBuffer* buf = NULL;
    if (m_footerSelectionCtrl->GetSelection() == 0)
        buf = & m_properties.m_masterPageStyle.m_footer;
    else if (m_footerSelectionCtrl->GetSelection() == 1)
        buf = & m_properties.m_masterPageStyle.m_footerFirstPage;
    else if (m_footerSelectionCtrl->GetSelection() == 2)
        buf = & m_properties.m_masterPageStyle.m_footerLeftPage;

    if (buf)
        ShowHeaderFooter(* buf, styleSheet, m_footerRichTextCtrl);
    return true;
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageNumberUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_specifyStartNumberCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextPageLayoutDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_styleNameCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a name."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    else
    {
        TransferDataFromWindow();

        if (m_properties.m_pageLayoutStyle.GetHeaderStyle().GetEnabled() &&
            m_properties.m_pageLayoutStyle.GetFooterStyle().GetEnabled() &&
            (m_properties.m_pageLayoutStyle.GetHeaderStyle().GetSameFirst() !=  m_properties.m_pageLayoutStyle.GetFooterStyle().GetSameFirst()))
        {
            // LibreOffice won't let these values be different if header and footer are both present.
            wxMessageBox(_("If both header and footer are enabled, 'Same content on first page' must be the same value in the Header and Footer tabs."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, this);
            return;
        }

        event.Skip();
    }
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogHeaderSelectionSelected( wxCommandEvent& event )
{
    ShowSelectedHeader();
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogFooterSelectionSelected( wxCommandEvent& event )
{
    ShowSelectedFooter();
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPaperSizeSelected( wxCommandEvent& event )
{
    if (m_paperSizeNames.GetCount() == 0)
        return;
    
    int sel = event.GetSelection();
    if (sel == 0)
    {
        m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
        m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight().SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);

        TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth(), m_pageWidthCtrl);
        TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight(), m_pageHeightCtrl);
    }
    else if (sel > 0)
    {
        m_properties.m_pageLayoutStyle.m_paperSize = (wxPaperSize) m_paperSizeIds[sel];
        m_properties.m_pageLayoutStyle.m_paperSizeName = m_paperSizeNames[sel];
        
        wxPrintPaperType* paperType = NULL;
        if (m_properties.m_pageLayoutStyle.m_paperSize != wxPAPER_NONE)
            paperType = wxRichTextPaperUtilities::FindPaperType(m_properties.m_pageLayoutStyle.m_paperSize);
        if (!paperType && !m_properties.m_pageLayoutStyle.m_paperSizeName.IsEmpty())
            paperType = wxRichTextPaperUtilities::FindPaperType(m_properties.m_pageLayoutStyle.m_paperSizeName);

        if (paperType)
        {
            m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth().SetValue(paperType->GetWidth(), wxTEXT_ATTR_UNITS_TENTHS_MM);
            m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight().SetValue(paperType->GetHeight(), wxTEXT_ATTR_UNITS_TENTHS_MM);
        }

        TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetWidth(), m_pageWidthCtrl);
        TransferDimensionToWindow(m_properties.m_pageLayoutStyle.m_pageSize.GetTextBoxAttr().GetHeight(), m_pageHeightCtrl);
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_PAGE_STYLE_DIALOG_REGISTER_TRUE_REFERENCE_STYLE
 */

void wxRichTextPageLayoutDialog::OnPageStyleDialogRegisterTrueReferenceStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_registerTrueCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE
 */

void wxRichTextPageLayoutDialog::OnTextsectionpropertiesdialogPageSizeClick( wxCommandEvent& event )
{
    if (event.IsChecked())
    {
        TransferDataFromWindow();
        m_properties.GetPageLayoutStyle().SetPageSize(GetDefaultProperties().GetPageLayoutStyle().GetPageSize());
        m_properties.GetPageLayoutStyle().SetPaperSize(GetDefaultProperties().GetPageLayoutStyle().GetPaperSize());
        m_properties.GetPageLayoutStyle().SetLayoutMode(GetDefaultProperties().GetPageLayoutStyle().GetLayoutMode());
        TransferDataToWindow();
    }
}

#endif
    // wxHAVE_RICHTEXT2

