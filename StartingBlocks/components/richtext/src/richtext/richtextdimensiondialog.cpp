/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtextdimensiondialog.cpp
// Purpose:     A dialog for entering a dimension, such as row height.
// Author:      Julian Smart
// Modified by: 
// Created:     25/09/2013 16:33:49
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
////@end includes

#include "wx/richtext/richtextdimensiondialog.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/sysopt.h"

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

////@begin XPM images
////@end XPM images


/*!
 * wxRichTextDimensionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextDimensionDialog, wxScrollingDialog )


/*!
 * wxRichTextDimensionDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextDimensionDialog, wxScrollingDialog )

////@begin wxRichTextDimensionDialog event table entries
////@end wxRichTextDimensionDialog event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextDimensionDialog constructors
 */

wxRichTextDimensionDialog::wxRichTextDimensionDialog()
{
    Init();
}

wxRichTextDimensionDialog::wxRichTextDimensionDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxRichTextDimensionDialog creator
 */

bool wxRichTextDimensionDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextDimensionDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextDimensionDialog creation
    return true;
}


/*!
 * wxRichTextDimensionDialog destructor
 */

wxRichTextDimensionDialog::~wxRichTextDimensionDialog()
{
////@begin wxRichTextDimensionDialog destruction
////@end wxRichTextDimensionDialog destruction
}

/*!
 * Member initialisation
 */

void wxRichTextDimensionDialog::Init()
{
    m_label = _("Value:");
    m_dimension.SetValue(0, wxTEXT_ATTR_UNITS_TENTHS_MM);
    
////@begin wxRichTextDimensionDialog member initialisation
    m_labelCtrl = NULL;
    m_dimensionText = NULL;
    m_dimensionUnits = NULL;
////@end wxRichTextDimensionDialog member initialisation
}

/*!
 * Control creation for wxRichTextDimensionDialog
 */

void wxRichTextDimensionDialog::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextDimensionDialog content construction
    wxRichTextDimensionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_labelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_dimensionText = new wxTextCtrl( itemDialog1, ID_RICHTEXTDIMENSIONDIALOG_WIDTH_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(33, -1)), 0 );
    m_dimensionText->SetHelpText(_("The dimension value."));
    if (wxRichTextDimensionDialog::ShowToolTips())
        m_dimensionText->SetToolTip(_("The dimension value."));
    itemBoxSizer4->Add(m_dimensionText, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_dimensionUnitsStrings;
    m_dimensionUnitsStrings.Add(_("px"));
    m_dimensionUnitsStrings.Add(_("cm"));
    m_dimensionUnitsStrings.Add(_("percent"));
    m_dimensionUnits = new wxComboBox( itemDialog1, ID_RICHTEXTDIMENSIONDIALOG_WIDTH_UNITS, _("px"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), m_dimensionUnitsStrings, wxCB_READONLY );
    m_dimensionUnits->SetStringSelection(_("px"));
    m_dimensionUnits->SetHelpText(_("The dimension units."));
    if (wxRichTextDimensionDialog::ShowToolTips())
        m_dimensionUnits->SetToolTip(_("The dimension units."));
    itemBoxSizer4->Add(m_dimensionUnits, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(167, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine9 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine9, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer10 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer10, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Cancels this operation."));
    if (wxRichTextDimensionDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer10->AddButton(itemButton11);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetDefault();
    itemButton12->SetHelpText(_("Confirms your changes."));
    if (wxRichTextDimensionDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer10->AddButton(itemButton12);

    itemStdDialogButtonSizer10->Realize();

////@end wxRichTextDimensionDialog content construction

    m_dimensionText->SetFocus();
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextDimensionDialog::ShowToolTips()
{
    return true;
}

bool wxRichTextDimensionDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();

    wxRichTextFormattingDialog::GetDimensionValue(m_dimension,
        m_dimensionText, m_dimensionUnits, NULL);
    
    return true;
}

bool wxRichTextDimensionDialog::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();
    
    wxRichTextFormattingDialog::SetDimensionValue(m_dimension,
        m_dimensionText, m_dimensionUnits, NULL);

    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextDimensionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextDimensionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextDimensionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextDimensionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextDimensionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextDimensionDialog icon retrieval
}
