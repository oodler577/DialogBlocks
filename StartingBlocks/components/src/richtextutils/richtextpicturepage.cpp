/////////////////////////////////////////////////////////////////////////////
// Name:        richtextpicturepage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/01/2012 12:29:12
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "wx/clipbrd.h"
#include "imageutils/imageblock.h"
#include "fileutils/fileutils.h"
#include "richtextutils/richtextpicturepage.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextresampledialog.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/richtext/richtextmarginspage.h"
#include "wx/richtext/richtextborderspage.h"
#include "wx/richtext/richtextbackgroundpage.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextPicturePage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextPicturePage, wxRichTextDialogPage )
IMPLEMENT_HELP_PROVISION(wxRichTextPicturePage)

/*
 * wxRichTextPicturePage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextPicturePage, wxRichTextDialogPage )

////@begin wxRichTextPicturePage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_NAME, wxRichTextPicturePage::OnUpdateName )
    EVT_COMBOBOX( ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE, wxRichTextPicturePage::OnRichtextimagepropertiesBoxStyleSelected )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE, wxRichTextPicturePage::OnRichtextimagepropertiesBoxStyleUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT, wxRichTextPicturePage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_SVG, wxRichTextPicturePage::OnUpdateEnableIfWritable )
    EVT_CHECKBOX( ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE, wxRichTextPicturePage::OnRichtextimagepropertiesDecorativeClick )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE, wxRichTextPicturePage::OnRichtextimagepropertiesDecorativeUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, wxRichTextPicturePage::OnUpdateEnableIfWritable )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, wxRichTextPicturePage::OnRichtextpicturepropertiesResampleClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, wxRichTextPicturePage::OnRichtextpicturepropertiesResampleUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_EXPORT, wxRichTextPicturePage::OnRichtextpicturepropertiesExportClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_EXPORT, wxRichTextPicturePage::OnRichtextpicturepropertiesExportUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_IMPORT, wxRichTextPicturePage::OnRichtextpicturepropertiesImportClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_IMPORT, wxRichTextPicturePage::OnRichtextpicturepropertiesImportUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_PASTE, wxRichTextPicturePage::OnRichtextpicturepropertiesPasteClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_PASTE, wxRichTextPicturePage::OnRichtextpicturepropertiesPasteUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_EDIT, wxRichTextPicturePage::OnRichtextpicturepropertiesEditClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_EDIT, wxRichTextPicturePage::OnRichtextpicturepropertiesEditUpdate )
    EVT_BUTTON( ID_RICHTEXTPICTUREPROPERTIES_UNDO, wxRichTextPicturePage::OnRichtextpicturepropertiesUndoClick )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_UNDO, wxRichTextPicturePage::OnRichtextpicturepropertiesUndoUpdate )
////@end wxRichTextPicturePage event table entries

    EVT_IDLE(wxRichTextPicturePage::OnIdle)

END_EVENT_TABLE()


/*
 * wxRichTextPicturePage constructors
 */

wxRichTextPicturePage::wxRichTextPicturePage()
{
    Init();
}

wxRichTextPicturePage::wxRichTextPicturePage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxRichTextPicturePage creator
 */

bool wxRichTextPicturePage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextPicturePage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextPicturePage creation
    return true;
}


/*
 * wxRichTextPicturePage destructor
 */

wxRichTextPicturePage::~wxRichTextPicturePage()
{
////@begin wxRichTextPicturePage destruction
////@end wxRichTextPicturePage destruction
}


/*
 * Member initialisation
 */

void wxRichTextPicturePage::Init()
{
    //m_imageObject = NULL;
    m_imageBlock = NULL;
    m_richTextCtrl = NULL;
    m_changedImageBlock = false;
    m_bitmapType = wxBITMAP_TYPE_ANY;
    m_imageSize = wxSize(0, 0);
    m_ignoreEvents = false;
    m_fileSize = 0;
	m_imageWasEdited = false;
    m_lastSelectedPage = -1;

////@begin wxRichTextPicturePage member initialisation
    m_innerSizer = NULL;
    m_staticTOCHeader = NULL;
    m_flexGridSizer = NULL;
    m_nameCtrl = NULL;
#if defined(__NONE__)
    m_idCtrl = NULL;
#endif
#if defined(__NONE__)
    m_classCtrl = NULL;
#endif
    m_boxStyleLabel = NULL;
    m_boxStyleCtrl = NULL;
    m_altTextCtrl = NULL;
#if defined(__NONE__)
    m_urlCtrl = NULL;
#endif
    m_svgCtrl = NULL;
    m_decorativeCtrl = NULL;
    m_currentFormatCtrl = NULL;
    m_preserveFormatCtrl = NULL;
    m_originalSizeCtrl = NULL;
    m_fileOperationsSizer = NULL;
    m_pasteCtrl = NULL;
    m_editCtrl = NULL;
////@end wxRichTextPicturePage member initialisation
}


/*
 * Control creation for wxRichTextPicturePage
 */

void wxRichTextPicturePage::CreateControls()
{    
////@begin wxRichTextPicturePage content construction
    wxRichTextPicturePage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, -1)), 0 );
    m_nameCtrl->SetHelpText(_("Optional unique name to eliminate duplicate images."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_nameCtrl->SetToolTip(_("Optional unique name to eliminate duplicate images."));
    m_flexGridSizer->Add(m_nameCtrl, 1, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxStaticText* itemStaticText10 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Id:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#endif

#if defined(__NONE__)
    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(itemBoxSizer11, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_idCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_ID, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_idCtrl->SetHelpText(_("Optional unique identifier. Can distinguish between images with the same name."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_idCtrl->SetToolTip(_("Optional unique identifier. Can distinguish between images with the same name."));
    itemBoxSizer11->Add(m_idCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxStaticText* itemStaticText13 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemStaticText13, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#endif

#if defined(__NONE__)
    m_classCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_CLASS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_classCtrl->SetHelpText(_("Optional CSS class."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_classCtrl->SetToolTip(_("Optional CSS class."));
    itemBoxSizer11->Add(m_classCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#endif

#endif

    m_boxStyleLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Box &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_boxStyleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_boxStyleCtrlStrings;
    m_boxStyleCtrl = new wxComboBox( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, -1)), m_boxStyleCtrlStrings, wxCB_READONLY );
    m_boxStyleCtrl->SetHelpText(_("An optional box style name."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_boxStyleCtrl->SetToolTip(_("An optional box style name."));
    m_flexGridSizer->Add(m_boxStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("A&lternative text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText17, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, 28)), wxTE_MULTILINE|wxTE_RICH );
    m_altTextCtrl->SetHelpText(_("Optional alternative text for the image."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional alternative text for the image."));
    m_flexGridSizer->Add(m_altTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#if defined(__NONE__)
    wxStaticText* itemStaticText19 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&URL:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#endif

#if defined(__NONE__)
    m_urlCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_URL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, -1)), 0 );
    m_urlCtrl->SetHelpText(_("Optional link from this image."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_urlCtrl->SetToolTip(_("Optional link from this image."));
    m_flexGridSizer->Add(m_urlCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

#endif

    wxStaticText* itemStaticText21 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&SVG alternative:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText21, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_svgCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_SVG, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, -1)), 0 );
    m_svgCtrl->SetHelpText(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    if (wxRichTextPicturePage::ShowToolTips())
        m_svgCtrl->SetToolTip(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    m_flexGridSizer->Add(m_svgCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(5, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 5)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_decorativeCtrl = new wxCheckBox( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE, _("&Decorative"), wxDefaultPosition, wxDefaultSize, 0 );
    m_decorativeCtrl->SetValue(false);
    m_decorativeCtrl->SetHelpText(_("Check to mark this image as decorative."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_decorativeCtrl->SetToolTip(_("Check to mark this image as decorative."));
    m_flexGridSizer->Add(m_decorativeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

    m_innerSizer->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer24, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText25 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Format"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText25->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer24->Add(itemStaticText25, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine26 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer24->Add(itemStaticLine26, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer27 = new wxFlexGridSizer(0, 2, 0, 0);
    m_innerSizer->Add(itemFlexGridSizer27, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText28 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Original format:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer27->Add(itemStaticText28, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_currentFormatCtrl = new wxStaticText( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_CURRENT_FORMAT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(67, -1)), wxALIGN_LEFT|wxST_NO_AUTORESIZE );
    m_currentFormatCtrl->SetHelpText(_("The internal format of this image."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_currentFormatCtrl->SetToolTip(_("The internal format of this image."));
    itemFlexGridSizer27->Add(m_currentFormatCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemFlexGridSizer27->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_preserveFormatCtrl = new wxCheckBox( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT, _("&Preserve original format"), wxDefaultPosition, wxDefaultSize, 0 );
    m_preserveFormatCtrl->SetValue(false);
    m_preserveFormatCtrl->SetHelpText(_("Check to prevent conversion of this image to JPEG."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_preserveFormatCtrl->SetToolTip(_("Check to prevent conversion of this image to JPEG."));
    itemFlexGridSizer27->Add(m_preserveFormatCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText32 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Original size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer27->Add(itemStaticText32, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer27->Add(itemBoxSizer33, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_originalSizeCtrl = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    itemBoxSizer33->Add(m_originalSizeCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxButton* itemButton35 = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE, _("&Resample"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton35->SetHelpText(_("Changes the resolution of the picture."));
    if (wxRichTextPicturePage::ShowToolTips())
        itemButton35->SetToolTip(_("Changes the resolution of the picture."));
    itemBoxSizer33->Add(itemButton35, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemFlexGridSizer27->AddGrowableCol(1);

    m_innerSizer->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_fileOperationsSizer = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(m_fileOperationsSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer38 = new wxBoxSizer(wxHORIZONTAL);
    m_fileOperationsSizer->Add(itemBoxSizer38, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText39 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("File operations"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText39->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer38->Add(itemStaticText39, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine40 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer38->Add(itemStaticLine40, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer41 = new wxFlexGridSizer(0, 2, 0, 0);
    m_fileOperationsSizer->Add(itemFlexGridSizer41, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemFlexGridSizer41->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(27, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer43 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer41->Add(itemBoxSizer43, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxButton* itemButton44 = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_EXPORT, _("E&xport"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton44->SetHelpText(_("Exports the image to a file."));
    if (wxRichTextPicturePage::ShowToolTips())
        itemButton44->SetToolTip(_("Exports the image to a file."));
    itemBoxSizer43->Add(itemButton44, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxButton* itemButton45 = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_IMPORT, _("&Import"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton45->SetHelpText(_("Imports an image from a file."));
    if (wxRichTextPicturePage::ShowToolTips())
        itemButton45->SetToolTip(_("Imports an image from a file."));
    itemBoxSizer43->Add(itemButton45, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_pasteCtrl = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_PASTE, _("Pas&te"), wxDefaultPosition, wxDefaultSize, 0 );
    m_pasteCtrl->SetHelpText(_("Pastes an image from the clipboard."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_pasteCtrl->SetToolTip(_("Pastes an image from the clipboard."));
    itemBoxSizer43->Add(m_pasteCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_editCtrl = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    m_editCtrl->SetHelpText(_("Edits the image in an external application."));
    if (wxRichTextPicturePage::ShowToolTips())
        m_editCtrl->SetToolTip(_("Edits the image in an external application."));
    itemBoxSizer43->Add(m_editCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxButton* itemButton48 = new wxButton( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_UNDO, _("&Undo"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton48->SetHelpText(_("Reverts the last import."));
    if (wxRichTextPicturePage::ShowToolTips())
        itemButton48->SetToolTip(_("Reverts the last import."));
    itemBoxSizer43->Add(itemButton48, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    // Set validators
    m_nameCtrl->SetValidator( wxGenericValidator(& m_info.m_name) );
#if defined(__NONE__)
    m_idCtrl->SetValidator( wxGenericValidator(& m_info.m_id) );
#endif
#if defined(__NONE__)
    m_classCtrl->SetValidator( wxGenericValidator(& m_info.m_class) );
#endif
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
#if defined(__NONE__)
    m_urlCtrl->SetValidator( wxGenericValidator(& m_info.m_url) );
#endif
    m_svgCtrl->SetValidator( wxGenericValidator(& m_info.m_svg) );
    m_preserveFormatCtrl->SetValidator( wxGenericValidator(& m_info.m_preserveOriginalFormat) );
////@end wxRichTextPicturePage content construction

    m_nameCtrl->SetFocus();
}

void wxRichTextPicturePage::HideFileOperationControls()
{
    //m_flexGridSizer->Show(m_fileOperationsLabel, false);
    m_innerSizer->Show(m_fileOperationsSizer, false);
}

void wxRichTextPicturePage::HideBoxStyleControls()
{
    m_flexGridSizer->Show(m_boxStyleLabel, false);
    m_flexGridSizer->Show(m_boxStyleCtrl, false);
}

void wxRichTextPicturePage::PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName)
{
    m_ignoreEvents = true;
    
    m_boxStyleCtrl->Freeze();
    m_boxStyleCtrl->Append(_("(none)"));
    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        m_boxStyleCtrl->Append(sheet->GetBoxStyle(i)->GetName());
    }
    if (existingBoxStyleName.IsEmpty())
        m_boxStyleCtrl->SetSelection(0);
    else
    {
        int found = m_boxStyleCtrl->FindString(existingBoxStyleName);
        if (found == wxNOT_FOUND)
        {
            m_boxStyleCtrl->Append(existingBoxStyleName);
            m_boxStyleCtrl->SetSelection(m_boxStyleCtrl->GetCount()-1);
        }
        else
            m_boxStyleCtrl->SetSelection(found);
    }
    m_boxStyleCtrl->Thaw();

    m_ignoreEvents = false;
}

// Get the image block, either explicitly passed, or from the image object if any.
wxRichTextImageBlock* wxRichTextPicturePage::GetCurrentImageBlock()
{
    if (m_imageBlock)
        return m_imageBlock;
    else if (GetImageObject())
        return & GetImageObject()->GetImageBlock();
    else
        return NULL;
}

/*
 * Should we show tooltips?
 */

bool wxRichTextPicturePage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextPicturePage::TransferDataToWindow()
{
    wxPanel::TransferDataToWindow();

    SetOriginalSizeMessage();

    return true;
}

void wxRichTextPicturePage::SetOriginalSizeMessage()
{
    wxRichTextImage* imageObject = GetImageObject();
    wxSize sz = GetImageSize();
    if (imageObject)
    {
        sz = imageObject->GetOriginalImageSize();
    }
    wxString msg;
    if (sz.x == -1 && sz.y == -1)
        msg = _("Unknown");
    else
        msg = wxString::Format(wxT("%d x %d"), (int) sz.x, (int) sz.y);

    long fileSize = 0;
    if (imageObject && imageObject->GetImageBlock().IsOk())
        fileSize = imageObject->GetImageBlock().GetDataSize();
    else if (!imageObject)
        fileSize = GetFileSize();

    if (fileSize > 0)
    {
        msg += wxString::Format(wxT(" (%ld bytes)"), fileSize);
    }
    m_originalSizeCtrl->SetLabel(msg);

    wxBitmapType bitmapType = GetBitmapType();
    if (GetCurrentImageBlock())
    {
        bitmapType = GetCurrentImageBlock()->GetImageType();
    }

    if (bitmapType != wxBITMAP_TYPE_ANY)
    {
        wxString ext = wxImageBlock::DetermineExtension(bitmapType).Upper();
        m_currentFormatCtrl->SetLabel(ext);
    }
}

wxRichTextImage* wxRichTextPicturePage::GetImageObject()
{
    return wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->GetObject(), wxRichTextImage);
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextPicturePage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextPicturePage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextPicturePage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextPicturePage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextPicturePage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextPicturePage icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_UNDO
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesUndoClick( wxCommandEvent& event )
{
    if (GetCurrentImageBlock() && m_imageBlocks.GetCount() > 0)
    {
        wxRichTextImageBlock& block = m_imageBlocks[m_imageBlocks.GetCount()-1];
        wxBusyCursor busy;

        (*GetCurrentImageBlock()) = block;
         m_changedImageBlock = true;

        m_imageBlocks.RemoveAt(m_imageBlocks.GetCount()-1);

		if (m_imageBlocks.GetCount() == 0)
			m_imageWasEdited = false;

        if (GetImageObject())
        {
#if defined(wxHAVE_RICHTEXT2)
            GetImageObject()->ResetImageCache();
#else
            GetImageObject()->LoadFromBlock();
#endif
            if (m_richTextCtrl)
            {
                m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                m_richTextCtrl->SendTextUpdatedEvent();
                m_richTextCtrl->Refresh();
                m_richTextCtrl->Update();
            }
            
            SetOriginalSizeMessage();
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_UNDO
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesUndoUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_imageBlocks.GetCount() > 0);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_PRESERVE_FORMAT
 */

void wxRichTextPicturePage::OnUpdateName( wxUpdateUIEvent& event )
{
    event.Enable(!m_richTextCtrl || m_richTextCtrl->IsEditable());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesExportClick( wxCommandEvent& event )
{
    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
    if (!imageBlock)
        return;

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

    if (imageBlock->GetImageType() == wxBITMAP_TYPE_JPEG)
        filterIdx = 0;
    else if (imageBlock->GetImageType() == wxBITMAP_TYPE_PNG)
        filterIdx = 1;
    else if (imageBlock->GetImageType() == wxBITMAP_TYPE_GIF)
        filterIdx = 2;
    else if (imageBlock->GetImageType() == wxBITMAP_TYPE_TIF)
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
            ext = wxT("png");
        else if (dialog.GetFilterIndex() == 2)
            ext = wxT("gif");
        else if (dialog.GetFilterIndex() == 3)
            ext = wxT("tif");
        else
            ext = wxT("jpg");
        path += wxT(".");
        path += ext;
    }

    wxBusyCursor busy;

    int imageType = wxImageBlock::DetermineImageType(path);
    if (imageType == imageBlock->GetImageType())
        imageBlock->Write(path);
    else
    {
        if (imageType == wxBITMAP_TYPE_GIF)
        {
            wxMessageBox(_("Sorry, could not convert the image to GIF."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return;
        }
        wxImage image;
        if (imageBlock->Load(image))
        {
            // TODO: quality
            image.SaveFile(path, (wxBitmapType) imageType);
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesExportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentImageBlock() && GetCurrentImageBlock()->Ok());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_IMPORT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesImportClick( wxCommandEvent& event )
{
    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
    if (!imageBlock)
        return;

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

            m_changedImageBlock = true;
            
            m_imageBlocks.Add(* imageBlock);

            wxImage image;
            imageBlock->MakeImageBlock(path, (wxBitmapType) wxImageBlock::DetermineImageType(path), image, false);

            wxString name = wxFileNameFromPath(path);
            m_info.SetName(name);
            m_nameCtrl->SetValue(name);

            // TODO: scale

            if (GetImageObject())
            {
#if defined(wxHAVE_RICHTEXT2)
                GetImageObject()->ResetImageCache();
#else
                GetImageObject()->LoadFromBlock();
#endif
                if (m_richTextCtrl)
                {
                    m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                    m_richTextCtrl->SendTextUpdatedEvent();
                    m_richTextCtrl->Refresh();
                    m_richTextCtrl->Update();
                }
                SetOriginalSizeMessage();

				m_imageWasEdited = true;
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_IMPORT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_PASTE
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesPasteClick( wxCommandEvent& event )
{
    bool hasClipboardData = false;
#ifdef __WXGTK__
    // Too expensive on wxGTK to keep testing the clipboard
    hasClipboardData = true;
#else
    hasClipboardData = CanPasteFromClipboard();
#endif
    if (hasClipboardData && GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()))
    {
        if (wxTheClipboard->Open())
        {
            if (wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
            {
                wxPNGDataObject data;
                wxTheClipboard->GetData(data);
                wxTheClipboard->Close();

                if (data.GetImageBlock().IsOk())
                {
                    wxBusyCursor busy;
                    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
                    m_changedImageBlock = true;                
                    m_imageBlocks.Add(* imageBlock);
                    (*imageBlock) = data.GetImageBlock();

                    // TODO: scale

                    if (GetImageObject())
                    {
#if defined(wxHAVE_RICHTEXT2)
                        GetImageObject()->ResetImageCache();
#else
                        GetImageObject()->LoadFromBlock();
#endif
                        if (m_richTextCtrl)
                        {
                            m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                            m_richTextCtrl->SendTextUpdatedEvent();
                            m_richTextCtrl->Refresh();
                            m_richTextCtrl->Update();
                        }
                        SetOriginalSizeMessage();

						m_imageWasEdited = true;
                    }
                }
            }
            else
            if (wxTheClipboard->IsSupported(wxDF_BITMAP))
            {
                wxBitmapDataObject data;
                wxTheClipboard->GetData(data);
                wxBitmap bitmap(data.GetBitmap());
                wxTheClipboard->Close();

                wxBusyCursor busy;
                
                wxImage image(bitmap.ConvertToImage());                
                if (image.IsOk())
                {
                    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
                    m_changedImageBlock = true;                
                    m_imageBlocks.Add(* imageBlock);
                    // Better to paste as PNG
                    // imageBlock->MakeImageBlock(image, imageBlock->GetImageType());
                    imageBlock->MakeImageBlock(image, wxBITMAP_TYPE_PNG);

                    // TODO: scale

                    if (GetImageObject())
                    {
#if defined(wxHAVE_RICHTEXT2)
                        GetImageObject()->ResetImageCache();
#else
                        GetImageObject()->LoadFromBlock();
#endif
                        if (m_richTextCtrl)
                        {
                            m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                            m_richTextCtrl->SendTextUpdatedEvent();
                            m_richTextCtrl->Refresh();
                            m_richTextCtrl->Update();
                        }
                        SetOriginalSizeMessage();

						m_imageWasEdited = true;
                    }
                }
            }
            else
                wxTheClipboard->Close();            
        }
    }
}

/// Can we paste from the clipboard?
bool wxRichTextPicturePage::CanPasteFromClipboard() const
{
    bool canPaste = false;
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_BITMAP) || wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_PASTE
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesPasteUpdate( wxUpdateUIEvent& event )
{
    bool hasClipboardData = false;
#ifdef __WXGTK__
    // Too expensive on wxGTK to keep testing the clipboard
    hasClipboardData = true;
#else
    hasClipboardData = CanPasteFromClipboard();
#endif
    event.Enable(hasClipboardData && GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()));
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesResampleClick( wxCommandEvent& event )
{
    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
    if (imageBlock && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()))
    {
        wxRichTextImage* imageObject = GetImageObject();
        wxSize sz = GetImageSize();
        if (imageObject)
            sz = imageObject->GetOriginalImageSize();
        if (sz.x == -1 && sz.y == -1)
            sz = wxSize(0, 0);

        wxRichTextResampleDialogInfo info;
        info.m_width = sz.x;
        info.m_height = sz.y;
        info.m_imageType = imageBlock->GetImageType();

        wxRichTextResampleImageDialog dialog(wxGetTopLevelParent(this));
        dialog.SetInfo(info);

        if (dialog.ShowModal() == wxID_OK && !(info == dialog.GetInfo()))
        {
            wxRichTextResampleDialogInfo newInfo = dialog.GetInfo();

            bool success = true;

            wxImage image;
            if ((info.m_imageType != newInfo.m_imageType || info.m_width != newInfo.m_width || info.m_height != newInfo.m_height) && info.m_width > 0 && info.m_height > 0)
            {
                wxBusyCursor busy;

                wxImage image;
                if (!imageBlock->Load(image))
                    success = false;
                else if (info.m_width != newInfo.m_width || info.m_height != newInfo.m_height)
                {
                    int maxWidthForOptimization = 1000;
                    if (info.m_width < maxWidthForOptimization)
                    {
                        image.Rescale(2*image.GetWidth(), 2*image.GetHeight(), wxIMAGE_QUALITY_HIGH);
                        image.Rescale(newInfo.m_width, newInfo.m_height, wxIMAGE_QUALITY_HIGH);
                    }
                    else
                        image.Rescale(newInfo.m_width, newInfo.m_height, wxIMAGE_QUALITY_HIGH);

                    if (!image.IsOk())
                        success = false;
                }
                if (success)
                {
                    wxBusyCursor busy;
                    m_changedImageBlock = true;                
                    m_imageBlocks.Add(* imageBlock);

                    imageBlock->MakeImageBlock(image, (wxBitmapType) newInfo.m_imageType, newInfo.m_quality);

#if 0 // def __WXDEBUG__
                    wxString ext = wxImageBlock::DetermineExtension(newInfo.m_imageType);
                    imageBlock->Write(wxString(wxT("c:\\temp\\image.") + ext));
#endif

#if defined(wxHAVE_RICHTEXT2)
                    GetImageObject()->ResetImageCache();
#else
                    GetImageObject()->LoadFromBlock();
#endif
                    if (m_richTextCtrl)
                    {
                        m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                        m_richTextCtrl->SendTextUpdatedEvent();
                        m_richTextCtrl->Refresh();
                        m_richTextCtrl->Update();
                    }
                    SetOriginalSizeMessage();

                    m_imageWasEdited = true;
                }
            }

            if (!success)
            {
                wxMessageBox(_("Sorry, image resampling failed."), wxTheApp->GetAppName(), wxICON_INFORMATION|wxOK, wxGetTopLevelParent(this));
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_RESAMPLE
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesResampleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()));
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE
 */

void wxRichTextPicturePage::OnRichtextimagepropertiesBoxStyleSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        if (GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
        {
            int boxStyleCount = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyleCount();
            wxRichTextSizePage* sizePage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextSizePage)), wxRichTextSizePage);
            wxRichTextBordersPage* bordersPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBordersPage)), wxRichTextBordersPage);
            wxRichTextMarginsPage* marginsPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextMarginsPage)), wxRichTextMarginsPage);
            wxRichTextBackgroundPage* backgroundPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBackgroundPage)), wxRichTextBackgroundPage);
            if (sizePage)
                sizePage->TransferDataFromWindow();
            if (marginsPage)
                marginsPage->TransferDataFromWindow();
            if (bordersPage)
                bordersPage->TransferDataFromWindow();
            if (backgroundPage)
                backgroundPage->TransferDataFromWindow();                    
            wxRichTextAttr attr = wxRichTextFormattingDialog::GetDialog(this)->GetAttributes();
            
            // First selection is 'none'
            int sel = event.GetSelection();
            if (sel == 0)
            {
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                return;
            }
            
            // Must be a style
            sel --;
            if (sel == boxStyleCount)
            {
                // Is a style that wasn't in the sheet. Apply the name and do nothing else.
                attr.GetTextBoxAttr().SetBoxStyleName(m_boxStyleCtrl->GetString(sel));
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                return;                
            }
            else
            {
                wxRichTextBoxStyleDefinition* boxDef = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyle(sel);
                if (boxDef)
                {
                    wxRichTextAttr boxAttr = boxDef->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());
                    boxAttr.GetTextBoxAttr().SetBoxStyleName(boxDef->GetName());
                    wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(boxAttr);
                    
                    // TODO: is it OK to override size? I guess so.

                    if (sizePage)
                        sizePage->TransferDataToWindow();
                    if (marginsPage)
                        marginsPage->TransferDataToWindow();
                    if (bordersPage)
                    {
                        bordersPage->TransferDataToWindow();
                        //bordersPage->UpdateSyncControls();
                    }
                    if (backgroundPage)
                        backgroundPage->TransferDataToWindow();                    
                }
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_BOX_STYLE
 */

void wxRichTextPicturePage::OnRichtextimagepropertiesBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_richTextCtrl != NULL && m_richTextCtrl->IsEditable());
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_PRESERVE_FORMAT
 */

void wxRichTextPicturePage::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_richTextCtrl || m_richTextCtrl->IsEditable());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPICTUREPROPERTIES_EDIT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesEditClick( wxCommandEvent& event )
{
    wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
    wxBitmapType bitmapType = imageBlock->GetImageType();
    wxString ext = wxImageBlock::DetermineExtension(bitmapType);
    if (ext.IsEmpty())
        ext = wxT("png");
    wxString tempFolder = FileUtilities::GetTempDirectory();
    wxString filename;
    int i = 1;
    do
    {
        filename = tempFolder + wxFILE_SEP_PATH + wxString::Format(wxT("image%d.%s"), i, ext.c_str());
        i ++;
    } while (wxFileExists(filename));
    
    {
        wxBusyCursor busy;
        if (!imageBlock->Write(filename))
            return;
    }

    if (wxRichTextDrawingObjectTemplate::EditFile(filename, wxT("Image files"), wxGetTopLevelParent(this)))
    {
        if (wxFileExists(filename))
        {
            wxRichTextImageBlock newImageBlock;
            wxImage im;
            if (newImageBlock.MakeImageBlock(filename, bitmapType, im, false))
            {
                wxBusyCursor busy;

                wxRichTextImageBlock* imageBlock = GetCurrentImageBlock();
                m_changedImageBlock = true;                
                m_imageBlocks.Add(* imageBlock);
                (*imageBlock) = newImageBlock;

				m_imageWasEdited = true;

                if (GetImageObject())
                {
#if defined(wxHAVE_RICHTEXT2)
                    GetImageObject()->ResetImageCache();
#else
                    GetImageObject()->LoadFromBlock();
#endif
                    if (m_richTextCtrl)
                    {
                        m_richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
                        m_richTextCtrl->SendTextUpdatedEvent();
                        m_richTextCtrl->Refresh();
                        m_richTextCtrl->Update();
                    }
                    SetOriginalSizeMessage();
                }
            }
        }
        wxRemoveFile(filename);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTPICTUREPROPERTIES_EDIT
 */

void wxRichTextPicturePage::OnRichtextpicturepropertiesEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()));
}

// Initialize Decorative checkbox from Role property
void wxRichTextPicturePage::InitializeDecorative()
{
    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage)
    {
        m_ignoreEvents = true;
        if (advancedPage->GetData().m_htmlPropertyData.GetProperties().FindPropertyValueString(wxT("Role")).Find(wxT("presentation")) != wxNOT_FOUND)        
            m_decorativeCtrl->SetValue(true);
        else
            m_decorativeCtrl->SetValue(false);
        m_ignoreEvents = false;
    }
}

void wxRichTextPicturePage::OnIdle(wxIdleEvent& event)
{
    // Changing to this page
    wxNotebook* nb = wxDynamicCast(GetParent(), wxNotebook);
    if (nb)
    {
        int currentSel = nb->GetSelection();
        if (currentSel != m_lastSelectedPage && m_lastSelectedPage != -1)
        {
            wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(nb->GetPage(m_lastSelectedPage), wxRichTextObjectPropertiesPage);
            if (advancedPage && currentSel == 0)
            {
                // Change from advanced properties to this page, so make decorative control
                // consistent with Role change
                advancedPage->TransferDataFromWindow();
                InitializeDecorative();
            }
        }

        m_lastSelectedPage = currentSel;
    }
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE
 */

void wxRichTextPicturePage::OnRichtextimagepropertiesDecorativeClick( wxCommandEvent& event )
{
    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage && !m_ignoreEvents)
    {
        bool isChecked = event.IsChecked();
        advancedPage->TransferDataFromWindow();
        if (isChecked)
            advancedPage->GetData().m_htmlPropertyData.GetProperties().SetProperty(wxT("Role"), wxString(wxT("presentation")));
        else
            advancedPage->GetData().m_htmlPropertyData.GetProperties().SetProperty(wxT("Role"), wxString());
        advancedPage->TransferDataToWindow();
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_DECORATIVE
 */

void wxRichTextPicturePage::OnRichtextimagepropertiesDecorativeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentImageBlock() && (m_richTextCtrl == NULL || m_richTextCtrl->IsEditable()));
}

#endif
    // wxHAVE_RICHTEXT2

