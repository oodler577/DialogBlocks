/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediapropertiesdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2010 05:26:15
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "richtextutils/richtextmediapropertiesdialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextMediaPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextMediaPropertiesDialog, wxScrollingDialog )

wxUICustomization* wxRichTextMediaPropertiesDialog::sm_uiCustomization = NULL;
long               wxRichTextMediaPropertiesDialog::sm_helpId = -1;
wxRichTextSpecialObjectTemplates* wxRichTextMediaPropertiesDialog::sm_templates = NULL;

/*
 * wxRichTextMediaPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextMediaPropertiesDialog, wxScrollingDialog )

////@begin wxRichTextMediaPropertiesDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_FILENAME, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_TITLE, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS, wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_BUTTON( wxID_HELP, wxRichTextMediaPropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextMediaPropertiesDialog::OnHelpUpdate )
////@end wxRichTextMediaPropertiesDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextMediaPropertiesDialog constructors
 */

wxRichTextMediaPropertiesDialog::wxRichTextMediaPropertiesDialog()
{
    Init();
}

wxRichTextMediaPropertiesDialog::wxRichTextMediaPropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextImagePropertiesDialog creator
 */

bool wxRichTextMediaPropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextMediaPropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextMediaPropertiesDialog creation
    return true;
}


/*
 * wxRichTextMediaPropertiesDialog destructor
 */

wxRichTextMediaPropertiesDialog::~wxRichTextMediaPropertiesDialog()
{
////@begin wxRichTextMediaPropertiesDialog destruction
////@end wxRichTextMediaPropertiesDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextMediaPropertiesDialog::Init()
{
    m_readOnly = false;
////@begin wxRichTextMediaPropertiesDialog member initialisation
    m_mediaKindCtrl = NULL;
    m_filesCtrl = NULL;
    m_posterFileCtrl = NULL;
    m_altTextCtrl = NULL;
    m_urlCtrl = NULL;
    m_alignmentCtrl = NULL;
    m_leftPaddingCtrl = NULL;
    m_rightPaddingCtrl = NULL;
    m_topPaddingCtrl = NULL;
    m_bottomPaddingCtrl = NULL;
    m_widthCtrl = NULL;
    m_heightCtrl = NULL;
    m_maxWidthCtrl = NULL;
    m_maxHeightCtrl = NULL;
    m_idCtrl = NULL;
    m_classCtrl = NULL;
////@end wxRichTextMediaPropertiesDialog member initialisation
}

/*
 * Control creation for wxRichTextImagePropertiesDialog
 */

void wxRichTextMediaPropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextMediaPropertiesDialog content construction
    wxRichTextMediaPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("These media properties will only show in some export formats and will not have an effect within the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->Wrap(wxDLG_UNIT(itemDialog1, wxSize(233, -1)).x);
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer6, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Media kind:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_mediaKindCtrlStrings;
    m_mediaKindCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_mediaKindCtrlStrings, wxCB_READONLY );
    m_mediaKindCtrl->SetHelpText(_("The kind of media."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_mediaKindCtrl->SetToolTip(_("The kind of media."));
    itemFlexGridSizer6->Add(m_mediaKindCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&File name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_filesCtrlStrings;
    m_filesCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_FILENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), m_filesCtrlStrings, wxCB_DROPDOWN );
    m_filesCtrl->SetHelpText(_("The media file name."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_filesCtrl->SetToolTip(_("The media file name."));
    itemFlexGridSizer6->Add(m_filesCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Poster file name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText11, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_posterFileCtrlStrings;
    m_posterFileCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_posterFileCtrlStrings, wxCB_DROPDOWN );
    m_posterFileCtrl->SetHelpText(_("An optional image to show the first frame of a video."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_posterFileCtrl->SetToolTip(_("An optional image to show the first frame of a video."));
    itemFlexGridSizer6->Add(m_posterFileCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl14 = new wxTextCtrl( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl14->SetHelpText(_("The media object title."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        itemTextCtrl14->SetToolTip(_("The media object title."));
    itemFlexGridSizer6->Add(itemTextCtrl14, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Fallback text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), 0 );
    m_altTextCtrl->SetHelpText(_("Optional fallback text for readers that do not support media."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional fallback text for readers that do not support media."));
    itemFlexGridSizer6->Add(m_altTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemDialog1, wxID_STATIC, _("&URL:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText17->Show(false);
    itemFlexGridSizer6->Add(itemStaticText17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_urlCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_URL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_urlCtrl->SetToolTip(_("Optional link from this media object."));
    m_urlCtrl->Show(false);
    itemFlexGridSizer6->Add(m_urlCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer6->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer20, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox21 = new wxCheckBox( itemDialog1, ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS, _("Show c&ontrols"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox21->SetValue(false);
    itemCheckBox21->SetHelpText(_("Check to show the media controls."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        itemCheckBox21->SetToolTip(_("Check to show the media controls."));
    itemBoxSizer20->Add(itemCheckBox21, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer20->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText23 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Float mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer20->Add(itemStaticText23, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_alignmentCtrlStrings;
    m_alignmentCtrlStrings.Add(_("none"));
    m_alignmentCtrlStrings.Add(_("left"));
    m_alignmentCtrlStrings.Add(_("right"));
    m_alignmentCtrl = new wxChoice( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), m_alignmentCtrlStrings, 0 );
    m_alignmentCtrl->SetStringSelection(_("none"));
    m_alignmentCtrl->SetHelpText(_("Determines wrapping around the object."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_alignmentCtrl->SetToolTip(_("Determines wrapping around the object."));
    itemBoxSizer20->Add(m_alignmentCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText25 = new wxStaticText( itemDialog1, wxID_STATIC, _("L&eft padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText25, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer26, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_leftPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_LEFT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_leftPaddingCtrl->SetHelpText(_("Padding on the left side of the object."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_leftPaddingCtrl->SetToolTip(_("Padding on the left side of the object."));
    itemBoxSizer26->Add(m_leftPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer26->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Right padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_rightPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_RIGHT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_rightPaddingCtrl->SetHelpText(_("Padding on the right side of the object."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_rightPaddingCtrl->SetToolTip(_("Padding on the right side of the object."));
    itemBoxSizer26->Add(m_rightPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText31 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Top padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText31, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer32, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_topPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_TOP_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_topPaddingCtrl->SetHelpText(_("Padding on the top side of the object."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_topPaddingCtrl->SetToolTip(_("Padding on the top side of the object."));
    itemBoxSizer32->Add(m_topPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer32->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText35 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Bottom padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer32->Add(itemStaticText35, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_bottomPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_BOTTOM_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_bottomPaddingCtrl->SetHelpText(_("Padding on the bottom side of the object."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_bottomPaddingCtrl->SetToolTip(_("Padding on the bottom side of the object."));
    itemBoxSizer32->Add(m_bottomPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText37 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText37, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer38 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer38, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_widthCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_widthCtrl->SetHelpText(_("The optional width of the object, for example 90% or 400px."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_widthCtrl->SetToolTip(_("The optional width of the object, for example 90% or 400px."));
    itemBoxSizer38->Add(m_widthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer38->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText41 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer38->Add(itemStaticText41, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_heightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_heightCtrl->SetHelpText(_("The optional height of the object, for example 90% or 400px."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_heightCtrl->SetToolTip(_("The optional height of the object, for example 90% or 400px."));
    itemBoxSizer38->Add(m_heightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText43 = new wxStaticText( itemDialog1, wxID_STATIC, _("Max &width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText43, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer44, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_maxWidthCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_MAX_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_maxWidthCtrl->SetHelpText(_("The optional maximum width of the object, for example 90% or 400px."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_maxWidthCtrl->SetToolTip(_("The optional maximum width of the object, for example 90% or 400px."));
    itemBoxSizer44->Add(m_maxWidthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer44->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText47 = new wxStaticText( itemDialog1, wxID_STATIC, _("Max &height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer44->Add(itemStaticText47, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_maxHeightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_MAX_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_maxHeightCtrl->SetHelpText(_("The optional maximum height of the object, for example 90% or 400px."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_maxHeightCtrl->SetToolTip(_("The optional maximum height of the object, for example 90% or 400px."));
    itemBoxSizer44->Add(m_maxHeightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText49 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Id:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText49, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer50 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer50, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_idCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_ID, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_idCtrl->SetHelpText(_("Optional unique identifier."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_idCtrl->SetToolTip(_("Optional unique identifier."));
    itemBoxSizer50->Add(m_idCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText52 = new wxStaticText( itemDialog1, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer50->Add(itemStaticText52, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_classCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_CLASS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_classCtrl->SetHelpText(_("Optional CSS class."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        m_classCtrl->SetToolTip(_("Optional CSS class."));
    itemBoxSizer50->Add(m_classCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer6->AddGrowableCol(1);

    wxStaticLine* itemStaticLine54 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine54, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer55 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer55, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton56 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton56->SetDefault();
    itemButton56->SetHelpText(_("Confirms your changes."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        itemButton56->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer55->AddButton(itemButton56);

    wxButton* itemButton57 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton57->SetHelpText(_("Cancels your changes."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        itemButton57->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer55->AddButton(itemButton57);

    wxButton* itemButton58 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton58->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextMediaPropertiesDialog::ShowToolTips())
        itemButton58->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer55->AddButton(itemButton58);

    itemStdDialogButtonSizer55->Realize();

    // Set validators
    m_mediaKindCtrl->SetValidator( wxGenericValidator(& m_info.m_mediaKind) );
    m_filesCtrl->SetValidator( wxGenericValidator(& m_info.m_filename) );
    m_posterFileCtrl->SetValidator( wxGenericValidator(& m_info.m_posterFilename) );
    itemTextCtrl14->SetValidator( wxGenericValidator(& m_info.m_title) );
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
    m_urlCtrl->SetValidator( wxGenericValidator(& m_info.m_url) );
    itemCheckBox21->SetValidator( wxGenericValidator(& m_info.m_showControls) );
    m_alignmentCtrl->SetValidator( wxGenericValidator(& m_info.m_alignment) );
    m_leftPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_leftPadding) );
    m_rightPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_rightPadding) );
    m_topPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_topPadding) );
    m_bottomPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_bottomPadding) );
    m_widthCtrl->SetValidator( wxGenericValidator(& m_info.m_width) );
    m_heightCtrl->SetValidator( wxGenericValidator(& m_info.m_height) );
    m_maxWidthCtrl->SetValidator( wxGenericValidator(& m_info.m_maxWidth) );
    m_maxHeightCtrl->SetValidator( wxGenericValidator(& m_info.m_maxHeight) );
    m_idCtrl->SetValidator( wxGenericValidator(& m_info.m_id) );
    m_classCtrl->SetValidator( wxGenericValidator(& m_info.m_class) );
////@end wxRichTextMediaPropertiesDialog content construction

    m_mediaKindCtrl->Append(wxT("Audio"));
    m_mediaKindCtrl->Append(wxT("Video"));
    m_mediaKindCtrl->Append(wxT("Image"));

    if (GetTemplates())
    {
        wxRichTextMediaObjectTemplate* templ = wxDynamicCast(GetTemplates()->FindObjectTemplate(wxT("media-object")), wxRichTextMediaObjectTemplate);
        if (templ)
        {
            wxArrayString files = templ->GetFiles();
            m_filesCtrl->Append(files);
            m_posterFileCtrl->Append(files);
            
            m_filesCtrl->SetInitialSize(wxSize(200, -1));
            m_posterFileCtrl->SetInitialSize(wxSize(200, -1));
        }
    }
    
    m_mediaKindCtrl->SetFocus();
}

/*
 * Should we show tooltips?
 */

bool wxRichTextMediaPropertiesDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextMediaPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextMediaPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextMediaPropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextMediaPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextMediaPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextMediaPropertiesDialog icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextMediaPropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextMediaPropertiesDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND
 */

void wxRichTextMediaPropertiesDialog::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}
