/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtextinsertrowcoldialog.cpp
// Purpose:     A dialog for column and row insertion.
// Author:      Julian Smart
// Modified by: 
// Created:     25/09/2013 16:59:45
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

#include "wx/sysopt.h"
#include "wx/richtext/richtextinsertrowcoldialog.h"

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

////@begin XPM images
////@end XPM images


/*!
 * wxRichTextInsertRowColDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextInsertRowColDialog, wxScrollingDialog )


/*!
 * wxRichTextInsertRowColDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextInsertRowColDialog, wxScrollingDialog )

////@begin wxRichTextInsertRowColDialog event table entries
////@end wxRichTextInsertRowColDialog event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextInsertRowColDialog constructors
 */

wxRichTextInsertRowColDialog::wxRichTextInsertRowColDialog()
{
    Init();
}

wxRichTextInsertRowColDialog::wxRichTextInsertRowColDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxRichTextRowColInsertionDialog creator
 */

bool wxRichTextInsertRowColDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption2, const wxPoint& pos, const wxSize& size, long style )
{
    wxString caption(caption2);
    if (caption.IsEmpty())
    {
        if (m_rowColMode == Undefined)
            caption = _("Insert Rows or Columns");
        else if (m_rowColMode == Rows)
            caption = _("Insert Rows");
        else
            caption = _("Insert Columns");
    }
    
////@begin wxRichTextInsertRowColDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextInsertRowColDialog creation
    return true;
}


/*!
 * wxRichTextInsertRowColDialog destructor
 */

wxRichTextInsertRowColDialog::~wxRichTextInsertRowColDialog()
{
////@begin wxRichTextInsertRowColDialog destruction
////@end wxRichTextInsertRowColDialog destruction
}

/*!
 * Member initialisation
 */

void wxRichTextInsertRowColDialog::Init()
{
    m_rowColMode = Undefined;
    m_rowOrColCount = 1;
    m_insertBefore = true;

////@begin wxRichTextInsertRowColDialog member initialisation
    m_labelCtrl = NULL;
    m_rowColCountCtrl = NULL;
    m_beforeCtrl = NULL;
    m_afterCtrl = NULL;
////@end wxRichTextInsertRowColDialog member initialisation
}


/*!
 * Control creation for wxRichTextRowColInsertionDialog
 */

void wxRichTextInsertRowColDialog::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextInsertRowColDialog content construction
    wxRichTextInsertRowColDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(itemFlexGridSizer4, 0, wxALIGN_LEFT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Number:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(m_labelCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_rowColCountCtrl = new wxSpinCtrl( itemDialog1, ID_RICHTEXTROWCOLINSERT_COUNT, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(47, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    m_rowColCountCtrl->SetHelpText(_("The number of rows or columns."));
    if (wxRichTextInsertRowColDialog::ShowToolTips())
        m_rowColCountCtrl->SetToolTip(_("The number of rows or columns."));
    itemFlexGridSizer4->Add(m_rowColCountCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Position:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer4->Add(itemBoxSizer8, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_beforeCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTDIMENSIONDIALOG_BEFORE, _("&Before"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_beforeCtrl->SetValue(true);
    m_beforeCtrl->SetHelpText(_("Insert before the current position."));
    if (wxRichTextInsertRowColDialog::ShowToolTips())
        m_beforeCtrl->SetToolTip(_("Insert before the current position."));
    itemBoxSizer8->Add(m_beforeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_afterCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTDIMENSIONDIALOG_AFTER, _("&After"), wxDefaultPosition, wxDefaultSize, 0 );
    m_afterCtrl->SetValue(false);
    m_afterCtrl->SetHelpText(_("Insert after the current position."));
    if (wxRichTextInsertRowColDialog::ShowToolTips())
        m_afterCtrl->SetToolTip(_("Insert after the current position."));
    itemBoxSizer8->Add(m_afterCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(160, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine12 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine12, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer13 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer13, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton14 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton14->SetDefault();
    itemButton14->SetHelpText(_("Confirms your changes."));
    if (wxRichTextInsertRowColDialog::ShowToolTips())
        itemButton14->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer13->AddButton(itemButton14);

    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Cancels this operation."));
    if (wxRichTextInsertRowColDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer13->AddButton(itemButton15);

    itemStdDialogButtonSizer13->Realize();

    // Set validators
    m_rowColCountCtrl->SetValidator( wxGenericValidator(& m_rowOrColCount) );
    m_beforeCtrl->SetValidator( wxGenericValidator(& m_insertBefore) );
////@end wxRichTextInsertRowColDialog content construction

    if (m_rowColMode == Rows)
        m_labelCtrl->SetLabel(_("&Number of rows:"));
    else if (m_rowColMode == Columns)
        m_labelCtrl->SetLabel(_("&Number of columns:"));
}

/*!
 * Should we show tooltips?
 */

bool wxRichTextInsertRowColDialog::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextInsertRowColDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextInsertRowColDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextInsertRowColDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextInsertRowColDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextInsertRowColDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextInsertRowColDialog icon retrieval
}
