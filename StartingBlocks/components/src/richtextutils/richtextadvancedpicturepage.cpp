/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedpicturepage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/11/2013 19:29:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "wx/richtext/richtextformatdlg.h"
#include "richtextutils/richtextadvancedpicturepage.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextAdvancedPicturePage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextAdvancedPicturePage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextAdvancedPicturePage)

/*
 * wxRichTextAdvancedPicturePage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextAdvancedPicturePage, wxRichTextDialogPage )

////@begin wxRichTextAdvancedPicturePage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_ID, wxRichTextAdvancedPicturePage::OnRichtextimagepropertiesEnableIfEditable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_CLASS, wxRichTextAdvancedPicturePage::OnRichtextimagepropertiesEnableIfEditable )
    EVT_UPDATE_UI( ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT, wxRichTextAdvancedPicturePage::OnRichtextimagepropertiesEnableIfEditable )
    EVT_UPDATE_UI( ID_RICHTEXTIMAGEPROPERTIES_SVG, wxRichTextAdvancedPicturePage::OnRichtextimagepropertiesEnableIfEditable )
////@end wxRichTextAdvancedPicturePage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextAdvancedPicturePage constructors
 */

wxRichTextAdvancedPicturePage::wxRichTextAdvancedPicturePage()
{
    Init();
}

wxRichTextAdvancedPicturePage::wxRichTextAdvancedPicturePage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextPicturePage creator
 */

bool wxRichTextAdvancedPicturePage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextAdvancedPicturePage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextAdvancedPicturePage creation
    return true;
}


/*
 * wxRichTextAdvancedPicturePage destructor
 */

wxRichTextAdvancedPicturePage::~wxRichTextAdvancedPicturePage()
{
////@begin wxRichTextAdvancedPicturePage destruction
////@end wxRichTextAdvancedPicturePage destruction
}


/*
 * Member initialisation
 */

void wxRichTextAdvancedPicturePage::Init()
{
    m_info = NULL;
    m_readOnly = false;

////@begin wxRichTextAdvancedPicturePage member initialisation
    m_staticTOCHeader = NULL;
    m_flexGridSizer = NULL;
    m_idCtrl = NULL;
    m_classCtrl = NULL;
    m_altTextCtrl = NULL;
    m_svgCtrl = NULL;
////@end wxRichTextAdvancedPicturePage member initialisation
}


/*
 * Control creation for wxRichTextPicturePage
 */

void wxRichTextAdvancedPicturePage::CreateControls()
{    
////@begin wxRichTextAdvancedPicturePage content construction
    wxRichTextAdvancedPicturePage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Id:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_idCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_ID, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(100, -1)), 0 );
    m_idCtrl->SetHelpText(_("Optional unique identifier. Can distinguish between images with the same name."));
    if (wxRichTextAdvancedPicturePage::ShowToolTips())
        m_idCtrl->SetToolTip(_("Optional unique identifier. Can distinguish between images with the same name."));
    m_flexGridSizer->Add(m_idCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Cl&ass:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_classCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_CLASS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(100, -1)), 0 );
    m_classCtrl->SetHelpText(_("Optional CSS class."));
    if (wxRichTextAdvancedPicturePage::ShowToolTips())
        m_classCtrl->SetToolTip(_("Optional CSS class."));
    m_flexGridSizer->Add(m_classCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("A&lternative text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(100, -1)), 0 );
    m_altTextCtrl->SetHelpText(_("Optional alternative text for the image."));
    if (wxRichTextAdvancedPicturePage::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional alternative text for the image."));
    m_flexGridSizer->Add(m_altTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&SVG alternative:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_svgCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTIMAGEPROPERTIES_SVG, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(100, -1)), 0 );
    m_svgCtrl->SetHelpText(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    if (wxRichTextAdvancedPicturePage::ShowToolTips())
        m_svgCtrl->SetToolTip(_("An optional SVG file to use instead of the bitmap image (HTML formats only). Example: media/myimage.svg"));
    m_flexGridSizer->Add(m_svgCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

////@end wxRichTextAdvancedPicturePage content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextAdvancedPicturePage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextAdvancedPicturePage::TransferDataToWindow()
{
    wxRichTextDialogPage::TransferDataToWindow();
    
    if (m_info)
    {
        m_idCtrl->SetValue(m_info->m_id);
        m_classCtrl->SetValue(m_info->m_class);
        m_svgCtrl->SetValue(m_info->m_svg);
        m_altTextCtrl->SetValue(m_info->m_altText);
    }
    
    return true;
}

bool wxRichTextAdvancedPicturePage::TransferDataFromWindow()
{
    wxRichTextDialogPage::TransferDataFromWindow();
    
    if (m_info)
    {
        m_info->m_id = m_idCtrl->GetValue();
        m_info->m_class = m_classCtrl->GetValue();
        m_info->m_svg = m_svgCtrl->GetValue();
        m_info->m_altText = m_altTextCtrl->GetValue();
    }
    
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextAdvancedPicturePage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextAdvancedPicturePage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextAdvancedPicturePage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextAdvancedPicturePage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextAdvancedPicturePage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextAdvancedPicturePage icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_ID
 */

void wxRichTextAdvancedPicturePage::OnRichtextimagepropertiesEnableIfEditable( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

#endif
    // wxHAVE_RICHTEXT2
