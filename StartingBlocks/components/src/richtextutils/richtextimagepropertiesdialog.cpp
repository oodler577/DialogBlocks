/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimagepropertiesdialog.cpp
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

#include "imageutils/imageblock.h"
#include "fileutils/fileutils.h"
#include "richtextutils/richtextimagepropertiesdialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextImagePropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextImagePropertiesDialog, wxDialog )

wxUICustomization* wxRichTextImagePropertiesDialog::sm_uiCustomization = NULL;
long               wxRichTextImagePropertiesDialog::sm_helpId = -1;

/*
 * wxRichTextImagePropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextImagePropertiesDialog, wxDialog )

////@begin wxRichTextImagePropertiesDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_LEFT_PADDING, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_RIGHT_PADDING, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_TOP_PADDING, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_BOTTOM_PADDING, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_WIDTH, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_HEIGHT, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_MAX_WIDTH, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_MAX_HEIGHT, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_ALTTEXT, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_URL, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_NAME, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_PRESERVE_FORMAT, wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_RICHTEXTIMAGEPROPERTIES_EXPORT, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesExportClick )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_EXPORT, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesExportUpdate )
    EVT_BUTTON( ID_RICHTEXTIMAGEPROPERTIES_IMPORT, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesImportClick )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_IMPORT, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesImportUpdate )
    EVT_BUTTON( ID_RICHTEXTIMAGEPROPERTIES_UNDO, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesUndoClick )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_UNDO, wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesUndoUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextImagePropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextImagePropertiesDialog::OnHelpUpdate )
////@end wxRichTextImagePropertiesDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextImagePropertiesDialog constructors
 */

wxRichTextImagePropertiesDialog::wxRichTextImagePropertiesDialog()
{
    Init();
}

wxRichTextImagePropertiesDialog::wxRichTextImagePropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextImagePropertiesDialog creator
 */

bool wxRichTextImagePropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextImagePropertiesDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextImagePropertiesDialog creation
    return true;
}


/*
 * wxRichTextImagePropertiesDialog destructor
 */

wxRichTextImagePropertiesDialog::~wxRichTextImagePropertiesDialog()
{
////@begin wxRichTextImagePropertiesDialog destruction
////@end wxRichTextImagePropertiesDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextImagePropertiesDialog::Init()
{
    m_imageObject = NULL;
    m_richTextCtrl = NULL;
    m_alignment = 0;

////@begin wxRichTextImagePropertiesDialog member initialisation
    m_alignmentCtrl = NULL;
    m_leftPaddingCtrl = NULL;
    m_rightPaddingCtrl = NULL;
    m_topPaddingCtrl = NULL;
    m_bottomPaddingCtrl = NULL;
    m_widthCtrl = NULL;
    m_heightCtrl = NULL;
    m_maxWidthCtrl = NULL;
    m_maxHeightCtrl = NULL;
    m_altTextCtrl = NULL;
    m_urlCtrl = NULL;
    m_svgCtrl = NULL;
    m_nameCtrl = NULL;
    m_idCtrl = NULL;
    m_classCtrl = NULL;
    m_currentFormatCtrl = NULL;
    m_preserveFormatCtrl = NULL;
////@end wxRichTextImagePropertiesDialog member initialisation
}


/*
 * Control creation for wxRichTextImagePropertiesDialog
 */

void wxRichTextImagePropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextImagePropertiesDialog content construction
    wxRichTextImagePropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("These image properties will only show in some export formats and will not have an effect within the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->Wrap(wxDLG_UNIT(itemDialog1, wxSize(233, -1)).x);
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer6 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer6, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Float mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_alignmentCtrlStrings;
    m_alignmentCtrlStrings.Add(_("none"));
    m_alignmentCtrlStrings.Add(_("left"));
    m_alignmentCtrlStrings.Add(_("right"));
    m_alignmentCtrl = new wxChoice( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), m_alignmentCtrlStrings, 0 );
    m_alignmentCtrl->SetStringSelection(_("none"));
    m_alignmentCtrl->SetHelpText(_("Determines wrapping around the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_alignmentCtrl->SetToolTip(_("Determines wrapping around the image."));
    itemFlexGridSizer6->Add(m_alignmentCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("L&eft padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_leftPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_LEFT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_leftPaddingCtrl->SetHelpText(_("Padding on the left side of the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_leftPaddingCtrl->SetToolTip(_("Padding on the left side of the image."));
    itemBoxSizer10->Add(m_leftPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer10->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Right padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemStaticText13, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_rightPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_RIGHT_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_rightPaddingCtrl->SetHelpText(_("Padding on the right side of the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_rightPaddingCtrl->SetToolTip(_("Padding on the right side of the image."));
    itemBoxSizer10->Add(m_rightPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Top padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer16, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_topPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_TOP_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_topPaddingCtrl->SetHelpText(_("Padding on the top side of the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_topPaddingCtrl->SetToolTip(_("Padding on the top side of the image."));
    itemBoxSizer16->Add(m_topPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer16->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText19 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Bottom padding:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer16->Add(itemStaticText19, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_bottomPaddingCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_BOTTOM_PADDING, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_bottomPaddingCtrl->SetHelpText(_("Padding on the bottom side of the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_bottomPaddingCtrl->SetToolTip(_("Padding on the bottom side of the image."));
    itemBoxSizer16->Add(m_bottomPaddingCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText21 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText21, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer22, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_widthCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_widthCtrl->SetHelpText(_("The optional width of the image, for example 90% or 400px."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_widthCtrl->SetToolTip(_("The optional width of the image, for example 90% or 400px."));
    itemBoxSizer22->Add(m_widthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer22->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText25 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText25, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_heightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_heightCtrl->SetHelpText(_("The optional height of the image, for example 90% or 400px."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_heightCtrl->SetToolTip(_("The optional height of the image, for example 90% or 400px."));
    itemBoxSizer22->Add(m_heightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText27 = new wxStaticText( itemDialog1, wxID_STATIC, _("Max &width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText27, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer28, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_maxWidthCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_MAX_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_maxWidthCtrl->SetHelpText(_("The optional maximum width of the image, for example 90% or 400px."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_maxWidthCtrl->SetToolTip(_("The optional maximum width of the image, for example 90% or 400px."));
    itemBoxSizer28->Add(m_maxWidthCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer28->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText31 = new wxStaticText( itemDialog1, wxID_STATIC, _("Max &height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer28->Add(itemStaticText31, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_maxHeightCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_MAX_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), 0 );
    m_maxHeightCtrl->SetHelpText(_("The optional maximum height of the image, for example 90% or 400px."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_maxHeightCtrl->SetToolTip(_("The optional maximum height of the image, for example 90% or 400px."));
    itemBoxSizer28->Add(m_maxHeightCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText33 = new wxStaticText( itemDialog1, wxID_STATIC, _("A&lternative text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText33, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), 0 );
    m_altTextCtrl->SetHelpText(_("Optional alternative text for the image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional alternative text for the image."));
    itemFlexGridSizer6->Add(m_altTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText35 = new wxStaticText( itemDialog1, wxID_STATIC, _("&URL:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText35, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_urlCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_URL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_urlCtrl->SetHelpText(_("Optional link from this image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_urlCtrl->SetToolTip(_("Optional link from this image."));
    itemFlexGridSizer6->Add(m_urlCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText37 = new wxStaticText( itemDialog1, wxID_STATIC, _("&SVG alternative:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText37, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_svgCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_SVG, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_svgCtrl->SetHelpText(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_svgCtrl->SetToolTip(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    itemFlexGridSizer6->Add(m_svgCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText39 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText39, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, -1)), 0 );
    m_nameCtrl->SetHelpText(_("Optional unique name to eliminate duplicate images."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_nameCtrl->SetToolTip(_("Optional unique name to eliminate duplicate images."));
    itemFlexGridSizer6->Add(m_nameCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText41 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Id:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText41, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer42, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_idCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_ID, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_idCtrl->SetHelpText(_("Optional unique identifier. Can distinguish between images with the same name."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_idCtrl->SetToolTip(_("Optional unique identifier. Can distinguish between images with the same name."));
    itemBoxSizer42->Add(m_idCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText44 = new wxStaticText( itemDialog1, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer42->Add(itemStaticText44, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_classCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_CLASS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(80, -1)), 0 );
    m_classCtrl->SetHelpText(_("Optional CSS class."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_classCtrl->SetToolTip(_("Optional CSS class."));
    itemBoxSizer42->Add(m_classCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText46 = new wxStaticText( itemDialog1, wxID_STATIC, _("Original format:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText46, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer47, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_currentFormatCtrl = new wxStaticText( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_CURRENT_FORMAT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(67, -1)), wxALIGN_LEFT|wxST_NO_AUTORESIZE );
    m_currentFormatCtrl->SetHelpText(_("The internal format of this image."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_currentFormatCtrl->SetToolTip(_("The internal format of this image."));
    itemBoxSizer47->Add(m_currentFormatCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer47->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_preserveFormatCtrl = new wxCheckBox( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_PRESERVE_FORMAT, _("&Preserve original format"), wxDefaultPosition, wxDefaultSize, 0 );
    m_preserveFormatCtrl->SetValue(false);
    m_preserveFormatCtrl->SetHelpText(_("Check to prevent conversion of this image to JPEG."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        m_preserveFormatCtrl->SetToolTip(_("Check to prevent conversion of this image to JPEG."));
    itemBoxSizer47->Add(m_preserveFormatCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText51 = new wxStaticText( itemDialog1, wxID_STATIC, _("&File operations:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer6->Add(itemStaticText51, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer52 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer6->Add(itemBoxSizer52, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton53 = new wxButton( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton53->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton53->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer52->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton54 = new wxButton( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton54->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton54->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer52->Add(itemButton54, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton55 = new wxButton( itemDialog1, ID_RICHTEXTIMAGEPROPERTIES_UNDO, _("&Undo"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton55->SetHelpText(_("Reverts the last import."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton55->SetToolTip(_("Reverts the last import."));
    itemBoxSizer52->Add(itemButton55, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer6->AddGrowableCol(1);

    wxStaticLine* itemStaticLine56 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine56, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer57 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer57, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton58 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton58->SetDefault();
    itemButton58->SetHelpText(_("Confirms your changes."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton58->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer57->AddButton(itemButton58);

    wxButton* itemButton59 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton59->SetHelpText(_("Cancels your changes."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton59->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer57->AddButton(itemButton59);

    wxButton* itemButton60 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton60->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextImagePropertiesDialog::ShowToolTips())
        itemButton60->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer57->AddButton(itemButton60);

    itemStdDialogButtonSizer57->Realize();

    // Set validators
    m_alignmentCtrl->SetValidator( wxGenericValidator(& m_alignment) );
    m_leftPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_leftPadding) );
    m_rightPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_rightPadding) );
    m_topPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_topPadding) );
    m_bottomPaddingCtrl->SetValidator( wxGenericValidator(& m_info.m_bottomPadding) );
    m_widthCtrl->SetValidator( wxGenericValidator(& m_info.m_width) );
    m_heightCtrl->SetValidator( wxGenericValidator(& m_info.m_height) );
    m_maxWidthCtrl->SetValidator( wxGenericValidator(& m_info.m_maxWidth) );
    m_maxHeightCtrl->SetValidator( wxGenericValidator(& m_info.m_maxHeight) );
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
    m_urlCtrl->SetValidator( wxGenericValidator(& m_info.m_url) );
    m_svgCtrl->SetValidator( wxGenericValidator(& m_info.m_svg) );
    m_nameCtrl->SetValidator( wxGenericValidator(& m_info.m_name) );
    m_idCtrl->SetValidator( wxGenericValidator(& m_info.m_id) );
    m_classCtrl->SetValidator( wxGenericValidator(& m_info.m_class) );
    m_preserveFormatCtrl->SetValidator( wxGenericValidator(& m_info.m_preserveOriginalFormat) );
////@end wxRichTextImagePropertiesDialog content construction
}

bool wxRichTextImagePropertiesDialog::TransferDataToWindow()
{
    if (m_info.m_alignment == wxT("left"))
        m_alignment = 1;
    else if (m_info.m_alignment == wxT("right"))
        m_alignment = 2;
    else
        m_alignment = 0;
    
    wxDialog::TransferDataToWindow();

    ShowImageInfo();

    return true;
}

void wxRichTextImagePropertiesDialog::ShowImageInfo()
{
    if (!m_imageObject)
        return;

    wxString ext = wxImageBlock::DetermineExtension(m_imageObject->GetImageBlock().GetImageType()).Upper();
    wxString info = ext;

    // In wxRTC2, we have a completely different image dialog anyway
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
    if (m_imageObject->GetImage().IsOk())
    {
        info += wxT(" (");
        info += wxString::Format(wxT("%d x %d"), m_imageObject->GetImage().GetWidth(), m_imageObject->GetImage().GetHeight());
        info += wxT(")");
    }
#endif

    m_currentFormatCtrl->SetLabel(info);

}

bool wxRichTextImagePropertiesDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    if (m_alignment == 0)
        m_info.m_alignment = wxT("none");
    else if (m_alignment == 1)
        m_info.m_alignment = wxT("left");
    else if (m_alignment == 2)
        m_info.m_alignment = wxT("right");

    return true;
}


/*
 * Should we show tooltips?
 */

bool wxRichTextImagePropertiesDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextImagePropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextImagePropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextImagePropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextImagePropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextImagePropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextImagePropertiesDialog icon retrieval
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextImagePropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextImagePropertiesDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesExportClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString filter;
    filter += _("JPEG Files (*.jpg)|*.jpg;*.jpeg");
    filter += wxT("|");
    filter += _("PNG Files (*.png)|*.png");
    filter += wxT("|");
    filter += _("GIF Files (*.gif)|*.gif");
    filter += wxT("|");
    filter += _("TIFF Files (*.tiff)|*.tiff;*.tif");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    int filterIdx = 0;

    if (m_imageObject->GetImageBlock().GetImageType() == wxBITMAP_TYPE_JPEG)
        filterIdx = 0;
    else if (m_imageObject->GetImageBlock().GetImageType() == wxBITMAP_TYPE_PNG)
        filterIdx = 1;
    else if (m_imageObject->GetImageBlock().GetImageType() == wxBITMAP_TYPE_GIF)
        filterIdx = 2;
    else if (m_imageObject->GetImageBlock().GetImageType() == wxBITMAP_TYPE_TIF)
        filterIdx = 3;

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Export Image"),            
        wxEmptyString,
        m_info.GetName(),
        filter,
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    dialog.SetFilterIndex(filterIdx);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return;

    wxString path = dialog.GetPath();

    wxString ext = FileUtilities::GetExtension(path);
    if (ext.IsEmpty())
    {
        if (dialog.GetFilterIndex() == 0)
            ext = wxT("jpg");
        else if (dialog.GetFilterIndex() == 1)
            ext = wxT("gif");
        else if (dialog.GetFilterIndex() == 2)
            ext = wxT("tif");
        else if (dialog.GetFilterIndex() == 1)
            ext = wxT("gif");
        else
            ext = wxT("jpg");
        path += wxT(".");
        path += ext;
    }

    int imageType = wxImageBlock::DetermineImageType(path);
    if (imageType == m_imageObject->GetImageBlock().GetImageType())
        m_imageObject->GetImageBlock().Write(path);
    else
    {
        wxImage image;
        if (m_imageObject->GetImageBlock().Load(image))
        {
            // TODO: quality
            image.SaveFile(path, (wxBitmapType) imageType);
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_imageObject != NULL && m_imageObject->GetImageBlock().Ok());
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_IMPORT
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesImportClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString filter;
    filter += _("Image Files (*.jpg;*.jpeg;*.png;*.gif;*.tiff)|*.jpg;*.jpeg;*.png;*.gif;*.tiff");
    filter += wxT("|");
    filter += _("All Files (*.*)|*.*");

    wxString name = m_info.GetName();

    wxFileDialog dialog(wxGetTopLevelParent(this),
        _("Import Image"),            
        wxEmptyString,
        name,
        filter,
        wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_CANCEL)
        return;

    wxString path = dialog.GetPath();

    if (wxFileExists(path))
    {
        wxImage image(path);
        if (image.IsOk())
        {
            wxBusyCursor busy;
            
            m_imageBlocks.Add(m_imageObject->GetImageBlock());

            wxImage image;
            m_imageObject->GetImageBlock().MakeImageBlock(path, (wxBitmapType) wxImageBlock::DetermineImageType(path), image, false);

            // TODO: scale

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
            m_imageObject->ResetImageCache();
#else
            m_imageObject->LoadFromBlock();
#endif
            m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
            m_richTextCtrl->SendTextUpdatedEvent();
            m_richTextCtrl->Refresh();
            m_richTextCtrl->Update();

            wxString name = wxFileNameFromPath(path);
            m_info.SetName(name);
            m_nameCtrl->SetValue(name);

            ShowImageInfo();
        }
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_IMPORT
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_imageObject != NULL && m_richTextCtrl != NULL && m_richTextCtrl->IsEditable());
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_UNDO
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesUndoClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_imageBlocks.GetCount() > 0)
    {
        wxRichTextImageBlock& block = m_imageBlocks[m_imageBlocks.GetCount()-1];
        wxBusyCursor busy;

        m_imageObject->GetImageBlock() = block;

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        m_imageObject->ResetImageCache();
#else
        m_imageObject->LoadFromBlock();
#endif
        m_imageBlocks.RemoveAt(m_imageBlocks.GetCount()-1);

        m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
        m_richTextCtrl->SendTextUpdatedEvent();
        m_richTextCtrl->Refresh();
        m_richTextCtrl->Update();        

        ShowImageInfo();
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_UNDO
 */

void wxRichTextImagePropertiesDialog::OnRichtextimagepropertiesUndoUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_imageBlocks.GetCount() > 0);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT
 */

void wxRichTextImagePropertiesDialog::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_richTextCtrl || m_richTextCtrl->IsEditable());
}

