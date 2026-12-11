/////////////////////////////////////////////////////////////////////////////
// Name:        imageshapepropertiesdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     31/05/2008 19:00:40
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "thumbnail/cachedimagebrowser.h"
#include "pinboard/imageshapepropertiesdialog.h"
#include "pinboard/pinboardimage.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

wxImageBrowserSettings* wxPinboardImageShapePropertiesDialog::sm_imageBrowserSettings = NULL;

/*!
 * wxPinboardImageShapePropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxPinboardImageShapePropertiesDialog, wxScrollingDialog )


/*!
 * wxPinboardImageShapePropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxPinboardImageShapePropertiesDialog, wxScrollingDialog )

////@begin wxPinboardImageShapePropertiesDialog event table entries
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_WIDTH, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesWidthUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_HEIGHT, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesHeightUpdate )
    EVT_BUTTON( ID_PICTURESHAPEPROPERTIES_SAVE, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesSaveClick )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_SAVE, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesSaveUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_REPLACE_FILENAME, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceFilenameUpdate )
    EVT_BUTTON( ID_PICTURESHAPEPROPERTIES_REPLACE, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceClick )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_REPLACE, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_FOLDER, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesFolderUpdate )
    EVT_BUTTON( ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesBrowseFolderClick )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesBrowseFolderUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_INTERVAL, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesIntervalUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_RANDOM, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesRandomUpdate )
    EVT_UPDATE_UI( ID_PICTURESHAPEPROPERTIES_ALPHA, wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesAlphaUpdate )
////@end wxPinboardImageShapePropertiesDialog event table entries

END_EVENT_TABLE()


/*!
 * wxPinboardImageShapePropertiesDialog constructors
 */

wxPinboardImageShapePropertiesDialog::wxPinboardImageShapePropertiesDialog()
{
    Init();
}

wxPinboardImageShapePropertiesDialog::wxPinboardImageShapePropertiesDialog( wxImagePinboardShape* imageShape, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(imageShape, parent, id, caption, pos, size, style);
}


/*!
 * wxPinboardImageShapePropertiesDialog creator
 */

bool wxPinboardImageShapePropertiesDialog::Create( wxImagePinboardShape* imageShape, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

    m_imageShape = imageShape;
    
////@begin wxPinboardImageShapePropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxPinboardImageShapePropertiesDialog creation
    return true;
}


/*!
 * wxPinboardImageShapePropertiesDialog destructor
 */

wxPinboardImageShapePropertiesDialog::~wxPinboardImageShapePropertiesDialog()
{
////@begin wxPinboardImageShapePropertiesDialog destruction
////@end wxPinboardImageShapePropertiesDialog destruction
}


/*!
 * Member initialisation
 */

void wxPinboardImageShapePropertiesDialog::Init()
{
    m_imageShape = NULL;
    
////@begin wxPinboardImageShapePropertiesDialog member initialisation
    m_showAlphabetically = false;
    m_showRandomOrder = false;
    m_slideshow = false;
    m_staticPicture = true;
    m_staticPictureCtrl = NULL;
    m_replacementFilenameCtrl = NULL;
    m_slideshowCtrl = NULL;
    m_folderCtrl = NULL;
////@end wxPinboardImageShapePropertiesDialog member initialisation
}


/*!
 * Control creation for wxPinboardImageShapePropertiesDialog
 */

void wxPinboardImageShapePropertiesDialog::CreateControls()
{    
////@begin wxPinboardImageShapePropertiesDialog content construction
    wxPinboardImageShapePropertiesDialog* itemScrollingDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrollingDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Picture properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_staticPictureCtrl = new wxRadioButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_STATICPICTURE, _("&Static picture"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_staticPictureCtrl->SetValue(true);
    m_staticPictureCtrl->SetHelpText(_("Check to show a static picture."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        m_staticPictureCtrl->SetToolTip(_("Check to show a static picture."));
    itemBoxSizer3->Add(m_staticPictureCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer7->Add(itemBoxSizer9, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer9->Add(itemBoxSizer10, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Size:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemStaticText11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl12 = new wxTextCtrl( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_WIDTH, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(40, -1)), wxTE_READONLY );
    itemTextCtrl12->SetHelpText(_("The original width of the picture."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemTextCtrl12->SetToolTip(_("The original width of the picture."));
    itemBoxSizer10->Add(itemTextCtrl12, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("X"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemStaticText13, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl14 = new wxTextCtrl( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_HEIGHT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(40, -1)), wxTE_READONLY );
    itemTextCtrl14->SetHelpText(_("The original height of the picture."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemTextCtrl14->SetToolTip(_("The original height of the picture."));
    itemBoxSizer10->Add(itemTextCtrl14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_SAVE, _("&Save"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Save the picture to a new file."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Save the picture to a new file."));
    itemBoxSizer10->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer9->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Replace with:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer16->Add(itemStaticText17, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_replacementFilenameCtrl = new wxTextCtrl( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_REPLACE_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_replacementFilenameCtrl->SetHelpText(_("The file that will replace the current picture."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        m_replacementFilenameCtrl->SetToolTip(_("The file that will replace the current picture."));
    itemBoxSizer16->Add(m_replacementFilenameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton19 = new wxButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_REPLACE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Select a file to replace the current picture."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Select a file to replace the current picture."));
    itemBoxSizer16->Add(itemButton19, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_slideshowCtrl = new wxRadioButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_SLIDESHOW, _("S&lideshow"), wxDefaultPosition, wxDefaultSize, 0 );
    m_slideshowCtrl->SetValue(false);
    m_slideshowCtrl->SetHelpText(_("Check to show a slideshow from a folder of pictures."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        m_slideshowCtrl->SetToolTip(_("Check to show a slideshow from a folder of pictures."));
    itemBoxSizer3->Add(m_slideshowCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer22, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    itemBoxSizer22->Add(wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemScrollingDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer22->Add(itemBoxSizer24, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer25, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText26 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("&Folder:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer25->Add(itemStaticText26, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    m_folderCtrl = new wxTextCtrl( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_FOLDER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(133, -1)), 0 );
    m_folderCtrl->SetHelpText(_("A folder containing pictures to show."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        m_folderCtrl->SetToolTip(_("A folder containing pictures to show."));
    itemBoxSizer25->Add(m_folderCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxButton* itemButton28 = new wxButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton28->SetHelpText(_("Choose a folder containing pictures."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemButton28->SetToolTip(_("Choose a folder containing pictures."));
    itemBoxSizer25->Add(itemButton28, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer29, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText30 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("Advance every"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(itemStaticText30, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl31 = new wxSpinCtrl( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_INTERVAL, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemScrollingDialog1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100000, 0 );
    itemSpinCtrl31->SetHelpText(_("The number of seconds between slides."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemSpinCtrl31->SetToolTip(_("The number of seconds between slides."));
    itemBoxSizer29->Add(itemSpinCtrl31, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText32 = new wxStaticText( itemScrollingDialog1, wxID_STATIC, _("seconds"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(itemStaticText32, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer33, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxRadioButton* itemRadioButton34 = new wxRadioButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_RANDOM, _("Show at &random"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    itemRadioButton34->SetValue(true);
    itemRadioButton34->SetHelpText(_("Check to show in random order."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemRadioButton34->SetToolTip(_("Check to show in random order."));
    itemBoxSizer33->Add(itemRadioButton34, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxRadioButton* itemRadioButton35 = new wxRadioButton( itemScrollingDialog1, ID_PICTURESHAPEPROPERTIES_ALPHA, _("Show in alphabetical &order"), wxDefaultPosition, wxDefaultSize, 0 );
    itemRadioButton35->SetValue(false);
    itemRadioButton35->SetHelpText(_("Check to show in alphabetical order."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemRadioButton35->SetToolTip(_("Check to show in alphabetical order."));
    itemBoxSizer33->Add(itemRadioButton35, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine36 = new wxStaticLine( itemScrollingDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine36, 0, wxGROW|wxALL, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer37 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer37, 0, wxGROW, wxDLG_UNIT(itemScrollingDialog1, wxSize(3, -1)).x);
    wxButton* itemButton38 = new wxButton( itemScrollingDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton38->SetDefault();
    itemButton38->SetHelpText(_("Click to confirm your changes."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemButton38->SetToolTip(_("Click to confirm your changes."));
    itemStdDialogButtonSizer37->AddButton(itemButton38);

    wxButton* itemButton39 = new wxButton( itemScrollingDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton39->SetHelpText(_("Click to cancel your changes."));
    if (wxPinboardImageShapePropertiesDialog::ShowToolTips())
        itemButton39->SetToolTip(_("Click to cancel your changes."));
    itemStdDialogButtonSizer37->AddButton(itemButton39);

    itemStdDialogButtonSizer37->Realize();

    // Set validators
    m_staticPictureCtrl->SetValidator( wxGenericValidator(& m_staticPicture) );
    itemTextCtrl12->SetValidator( wxGenericValidator(& m_imageShape->m_size.x) );
    itemTextCtrl14->SetValidator( wxGenericValidator(& m_imageShape->m_size.y) );
    m_replacementFilenameCtrl->SetValidator( wxGenericValidator(& m_replacementImageFilename) );
    m_slideshowCtrl->SetValidator( wxGenericValidator(& m_slideshow) );
    m_folderCtrl->SetValidator( wxGenericValidator(& m_imageShape->m_browseFolder) );
    itemSpinCtrl31->SetValidator( wxGenericValidator(& m_imageShape->m_slideShowInterval) );
    itemRadioButton34->SetValidator( wxGenericValidator(& m_showRandomOrder) );
    itemRadioButton35->SetValidator( wxGenericValidator(& m_showAlphabetically) );
////@end wxPinboardImageShapePropertiesDialog content construction

    UIUtilities::FixBoldHeadings(this, true);
}

/// Data transfer
bool wxPinboardImageShapePropertiesDialog::TransferDataToWindow()
{
    m_staticPicture = (m_imageShape->GetBrowseMode() & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER) == 0;
    m_slideshow = (m_imageShape->GetBrowseMode() & wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER) != 0;    
    
    m_showRandomOrder = (m_imageShape->GetBrowseMode() & wxPINBOARD_IMAGE_SHAPE_BROWSE_RANDOM) != 0;
    m_showAlphabetically = (m_imageShape->GetBrowseMode() & wxPINBOARD_IMAGE_SHAPE_BROWSE_ALPHABETICAL) != 0;

    if (!m_showRandomOrder && !m_showAlphabetically)
    {
        m_showRandomOrder = true;
        m_showAlphabetically = false;
    }

    wxDialog::TransferDataToWindow();
    
    return true;
}

bool wxPinboardImageShapePropertiesDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    int flags = 0;
    if (m_slideshow)
        flags |= wxPINBOARD_IMAGE_SHAPE_BROWSE_FOLDER;
    if (m_showRandomOrder)
        flags |= wxPINBOARD_IMAGE_SHAPE_BROWSE_RANDOM;
    if (m_showAlphabetically)
        flags |= wxPINBOARD_IMAGE_SHAPE_BROWSE_ALPHABETICAL;

    m_imageShape->SetBrowseMode(flags);

    m_imageShape->SetSlideshowActive(m_slideshow);
    if (!m_slideshow)
        m_imageShape->EndSlideshow();

    if (m_slideshow && m_imageShape->GetBrowseFolder().IsEmpty())
    {
        wxMessageBox(_("Please specify a folder containing pictures."), _("Picture Properties"), wxOK|wxICON_INFORMATION, this);
        return false;
    }

    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxPinboardImageShapePropertiesDialog::ShowToolTips()
{
    // TODO
    return true;
    // return wxGetApp().GetSettings().m_useToolTips;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxPinboardImageShapePropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxPinboardImageShapePropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxPinboardImageShapePropertiesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxPinboardImageShapePropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxPinboardImageShapePropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxPinboardImageShapePropertiesDialog icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_WIDTH
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesWidthUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_staticPictureCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_HEIGHT
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesHeightUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_staticPictureCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_SAVE
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesSaveUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_staticPictureCtrl->GetValue() && m_imageShape->GetImageBlock().Ok());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_REPLACE
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_staticPictureCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_FOLDER
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_slideshowCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesBrowseFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_slideshowCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_INTERVAL
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesIntervalUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_slideshowCtrl->GetValue());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_SAVE
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesSaveClick( wxCommandEvent& event )
{
    if (m_imageShape->GetImageBlock().Ok())
    {
        wxString ext(wxImageBlock::DetermineExtension(m_imageShape->GetImageBlock().GetImageType()));
        wxString extUpper(ext.Upper());
        
        wxString wildcard(wxString::Format(_("%s file (*.%s)"), extUpper.c_str(), ext.c_str()));
        wxFileDialog dialog(this, _("Save Image"), wxEmptyString, wxEmptyString, wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
        if (dialog.ShowModal() == wxID_OK)
        {
            m_imageShape->GetImageBlock().Write(dialog.GetPath());
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_REPLACE
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetImageBrowserSettings())
    {
        wxString browserPath = GetImageBrowserSettings()->GetImageDir();
        wxRect rect = GetImageBrowserSettings()->GetImageBrowserRect();
        
        if (!GetImageBrowserSettings()->GetUseImageBrowser())
        {
            wxString filter = _("Image Files|*.png;*.gif;*.jpeg;*.jpg;*.tif;*.tiff;*.bmp;*.xpm|All Files|*.*");
            wxFileDialog dialog(this, _("Browse for Image"), browserPath, wxEmptyString, filter, wxFD_OPEN);
            if (dialog.ShowModal() == wxID_OK)
            {
                m_replacementImageFilename = dialog.GetPath();
                m_replacementFilenameCtrl->SetValue(m_replacementImageFilename);
            }
        }
        else
        {
            wxCachedImageBrowserDialog dlg;
            dlg.SetSashSize(GetImageBrowserSettings()->GetImageBrowserSashSize());
            dlg.Create(GetImageBrowserSettings()->GetImageCache(), this, wxID_ANY, _("Choose Picture"), rect.GetPosition(), rect.GetSize());
            
            if (m_replacementImageFilename.IsEmpty())
                dlg.SetSelection(browserPath);
            else
                dlg.SetSelection(m_replacementImageFilename);
            
            int ans = dlg.ShowModal();
            dlg.StoreSettings(* GetImageBrowserSettings());
            if (ans == wxID_OK)
            {
                m_replacementImageFilename = dlg.GetSelection();
                m_replacementFilenameCtrl->SetValue(m_replacementImageFilename);
            }
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PICTURESHAPEPROPERTIES_BROWSE_FOLDER
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesBrowseFolderClick( wxCommandEvent& WXUNUSED(event) )
{
    wxString value = m_folderCtrl->GetValue();
    wxDirDialog dialog(wxGetTopLevelParent(this), _("Image Folder"), value);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_folderCtrl->SetValue(dialog.GetPath());
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_REPLACE_FILENAME
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesReplaceFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_staticPictureCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_RANDOM
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesRandomUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_slideshowCtrl->GetValue());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_PICTURESHAPEPROPERTIES_ALPHA
 */

void wxPinboardImageShapePropertiesDialog::OnPictureshapepropertiesAlphaUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_slideshowCtrl->GetValue());
}
