/////////////////////////////////////////////////////////////////////////////
// Name:        richtextresampledialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/03/2013 10:11:35
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtextresampledialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

void wxRichTextResampleDialogInfo::Copy(const wxRichTextResampleDialogInfo& info)
{
    m_width = info.m_width;
    m_height = info.m_height;
    m_quality = info.m_quality;
    m_imageType = info.m_imageType;
}

void wxRichTextResampleDialogInfo::Init()
{
    m_width = 0;
    m_height = 0;
    m_quality = 80;
    m_imageType = wxBITMAP_TYPE_ANY;
}

/*
 * wxRichTextResampleImageDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextResampleImageDialog, wxScrollingDialog )


/*
 * wxRichTextResampleImageDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextResampleImageDialog, wxScrollingDialog )

////@begin wxRichTextResampleImageDialog event table entries
    EVT_SPINCTRL( ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH, wxRichTextResampleImageDialog::OnRichtextresampleimagedialogWidthUpdated )
    EVT_TEXT( ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH, wxRichTextResampleImageDialog::OnRichtextresampleimagedialogWidthTextUpdated )
    EVT_SPINCTRL( ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT, wxRichTextResampleImageDialog::OnRichtextresampleimagedialogHeightUpdated )
    EVT_TEXT( ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT, wxRichTextResampleImageDialog::OnRichtextresampleimagedialogHeightTextUpdated )
    EVT_BUTTON( wxID_OK, wxRichTextResampleImageDialog::OnOkClick )
    EVT_UPDATE_UI( wxID_OK, wxRichTextResampleImageDialog::OnOkUpdate )
////@end wxRichTextResampleImageDialog event table entries

END_EVENT_TABLE()


/*
 * wxRichTextResampleImageDialog constructors
 */

wxRichTextResampleImageDialog::wxRichTextResampleImageDialog()
{
    Init();
}

wxRichTextResampleImageDialog::wxRichTextResampleImageDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextResampleImageDialog creator
 */

bool wxRichTextResampleImageDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextResampleImageDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextResampleImageDialog creation
    return true;
}


/*
 * wxRichTextResampleImageDialog destructor
 */

wxRichTextResampleImageDialog::~wxRichTextResampleImageDialog()
{
////@begin wxRichTextResampleImageDialog destruction
////@end wxRichTextResampleImageDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextResampleImageDialog::Init()
{
    m_ignoreUpdates = false;
    
////@begin wxRichTextResampleImageDialog member initialisation
    m_imageWidth = NULL;
    m_imageHeight = NULL;
    m_formatCtrl = NULL;
////@end wxRichTextResampleImageDialog member initialisation
}


/*
 * Control creation for wxRichTextResampleImageDialog
 */

void wxRichTextResampleImageDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextResampleImageDialog content construction
    wxRichTextResampleImageDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Resize the image, for example to shrink the image to conserve space. You can also change the format to reduce the space it takes in your project.\n\nThese changes are permanent, and affect the way the images are stored and not necessarily how they are output to your ebook."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText4->Wrap(wxDLG_UNIT(itemDialog1, wxSize(227, -1)).x);
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer5 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_imageWidth = new wxSpinCtrl( itemDialog1, ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), wxSP_ARROW_KEYS, 0, 999999, 0 );
    m_imageWidth->SetHelpText(_("A dimension in pixels."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        m_imageWidth->SetToolTip(_("A dimension in pixels."));
    itemFlexGridSizer5->Add(m_imageWidth, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_imageHeight = new wxSpinCtrl( itemDialog1, ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), wxSP_ARROW_KEYS, 0, 999999, 0 );
    m_imageHeight->SetHelpText(_("A dimension in pixels."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        m_imageHeight->SetToolTip(_("A dimension in pixels."));
    itemFlexGridSizer5->Add(m_imageHeight, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Format:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText10, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_formatCtrlStrings;
    m_formatCtrl = new wxChoice( itemDialog1, ID_RICHTEXTRESAMPLEIMAGEDIALOG_FORMAT, wxDefaultPosition, wxDefaultSize, m_formatCtrlStrings, 0 );
    m_formatCtrl->SetHelpText(_("Choose a new image format."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        m_formatCtrl->SetToolTip(_("Choose a new image format."));
    itemFlexGridSizer5->Add(m_formatCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Quality:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer5->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl13 = new wxSpinCtrl( itemDialog1, ID_RICHTEXTRESAMPLEIMAGEDIALOG_QUALITY, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(53, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    itemSpinCtrl13->SetHelpText(_("The image quality, for JPEG only."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        itemSpinCtrl13->SetToolTip(_("The image quality, for JPEG only."));
    itemFlexGridSizer5->Add(itemSpinCtrl13, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine14 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine14, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer15 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer15, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_OK, _("&Resample"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetDefault();
    itemButton16->SetHelpText(_("Resamples the image."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Resamples the image."));
    itemStdDialogButtonSizer15->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Cancels this operation."));
    if (wxRichTextResampleImageDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer15->AddButton(itemButton17);

    itemStdDialogButtonSizer15->Realize();

    // Set validators
    itemSpinCtrl13->SetValidator( wxGenericValidator(& m_info.m_quality) );
////@end wxRichTextResampleImageDialog content construction

    m_imageFormatTypes.Add(wxBITMAP_TYPE_PNG);
    m_imageFormatNames.Add(wxT("PNG"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_JPEG);
    m_imageFormatNames.Add(wxT("JPEG"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_GIF);
    m_imageFormatNames.Add(wxT("GIF"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_TIF);
    m_imageFormatNames.Add(wxT("TIFF"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_PCX);
    m_imageFormatNames.Add(wxT("PCX"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_BMP);
    m_imageFormatNames.Add(wxT("BMP"));
    m_imageFormatTypes.Add(wxBITMAP_TYPE_XPM);
    m_imageFormatNames.Add(wxT("XPM"));
    
    m_formatCtrl->Append(m_imageFormatNames);
    
    m_imageWidth->SetFocus();
}


/*
 * Should we show tooltips?
 */

bool wxRichTextResampleImageDialog::ShowToolTips()
{
    return true;
}

bool wxRichTextResampleImageDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    m_info.m_width = m_imageWidth->GetValue();
    m_info.m_height = m_imageHeight->GetValue();
    int sel = m_formatCtrl->GetSelection();
    if (sel != -1)
        m_info.m_imageType = m_imageFormatTypes[sel];
    
    return true;
}

bool wxRichTextResampleImageDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();
    
    m_ignoreUpdates = true;
    
    m_imageWidth->SetValue(m_info.m_width);
    m_imageHeight->SetValue(m_info.m_height);
    
    int idx = m_imageFormatTypes.Index(m_info.m_imageType);
    if (idx != -1)
        m_formatCtrl->SetSelection(idx);

    m_ignoreUpdates = false;
    
    return true;
}

int wxRichTextResampleImageDialog::GetWidthForChangedHeight(int height)
{
    int w = (int) ((double(height)*double(m_info.m_width) / double(m_info.m_height)) + 0.5);
    return w;
}

int wxRichTextResampleImageDialog::GetHeightForChangedWidth(int width)
{
    int h = (int) ((double(width)*double(m_info.m_height) / double(m_info.m_width)) + 0.5);
    return h;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextResampleImageDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextResampleImageDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextResampleImageDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextResampleImageDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextResampleImageDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextResampleImageDialog icon retrieval
}

/*
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH
 */

void wxRichTextResampleImageDialog::OnRichtextresampleimagedialogWidthUpdated( wxSpinEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    m_ignoreUpdates = true;
    int h = GetHeightForChangedWidth(m_imageWidth->GetValue());
    m_imageHeight->SetValue(h);
    m_ignoreUpdates = false;
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH
 */

void wxRichTextResampleImageDialog::OnRichtextresampleimagedialogWidthTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    m_ignoreUpdates = true;
    int h = GetHeightForChangedWidth(m_imageWidth->GetValue());
    m_imageHeight->SetValue(h);
    m_ignoreUpdates = false;
}

/*
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT
 */

void wxRichTextResampleImageDialog::OnRichtextresampleimagedialogHeightUpdated( wxSpinEvent& event )
{
    if (m_ignoreUpdates)
        return;

    m_ignoreUpdates = true;
    int w = GetWidthForChangedHeight(m_imageHeight->GetValue());
    m_imageWidth->SetValue(w);
    m_ignoreUpdates = false;
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT
 */

void wxRichTextResampleImageDialog::OnRichtextresampleimagedialogHeightTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    m_ignoreUpdates = true;
    int w = GetWidthForChangedHeight(m_imageHeight->GetValue());
    m_imageWidth->SetValue(w);
    m_ignoreUpdates = false;
}


/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextResampleImageDialog::OnOkClick( wxCommandEvent& event )
{
#if 0
    // Now done by OnOkUpdate
    int sel = m_formatCtrl->GetSelection();
    if (sel != -1)
    {
        int bitmapType = m_imageFormatTypes[sel];
        if (bitmapType == wxBITMAP_TYPE_GIF)
        {
            wxMessageBox(wxT("Sorry, cannot create a new image in this format."), wxT("Resample"), wxOK|wxICON_INFORMATION, this);
            return;
        }
    }
#endif

    event.Skip();
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_OK
 */

void wxRichTextResampleImageDialog::OnOkUpdate( wxUpdateUIEvent& event )
{
    int sel = m_formatCtrl->GetSelection();
    if (sel != -1)
    {
        int bitmapType = m_imageFormatTypes[sel];
        if (bitmapType == wxBITMAP_TYPE_GIF)
        {
            event.Enable(false);
            return;
        }
    }
    event.Enable(m_imageWidth->GetValue() > 0 && m_imageHeight->GetValue() > 0);
}

