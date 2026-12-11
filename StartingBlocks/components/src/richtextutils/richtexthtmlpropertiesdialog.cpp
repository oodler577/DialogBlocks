/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthtmlpropertiesdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/09/2012 11:06:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "uiutils/uiutils.h"
#include "richtextutils/richtexthtmlpropertiesdialog.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextHTMLPropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextHTMLPropertiesDialog, wxScrollingDialog )


/*
 * wxRichTextHTMLPropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextHTMLPropertiesDialog, wxScrollingDialog )

////@begin wxRichTextHTMLPropertiesDialog event table entries
    EVT_UPDATE_UI( ID_RICHTEXTHTMLPROPERTIES_CONFIGURATIONS, wxRichTextHTMLPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTHTMLPROPERTIES_PARA_ALWAYS, wxRichTextHTMLPropertiesDialog::OnUpdateEnableIfWritable )
    EVT_BUTTON( wxID_HELP, wxRichTextHTMLPropertiesDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextHTMLPropertiesDialog::OnHelpUpdate )
////@end wxRichTextHTMLPropertiesDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextHTMLPropertiesDialog::sm_uiCustomization = NULL;
long               wxRichTextHTMLPropertiesDialog::sm_helpId = -1;
wxRichTextSpecialObjectTemplates* wxRichTextHTMLPropertiesDialog::sm_templates = NULL;
wxCodeEditorSettings* wxRichTextHTMLPropertiesDialog::sm_codeEditorSettings = NULL;
wxString wxRichTextHTMLPropertiesDialog::sm_customMessage;
wxRect wxRichTextHTMLPropertiesDialog::sm_dialogRect = wxRect(-1, -1, -1, -1);

/*
 * wxRichTextHTMLPropertiesDialog constructors
 */

wxRichTextHTMLPropertiesDialog::wxRichTextHTMLPropertiesDialog()
{
    Init();
}

wxRichTextHTMLPropertiesDialog::wxRichTextHTMLPropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * wxRichTextMediaPropertiesDialog creator
 */

bool wxRichTextHTMLPropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }

    if (GetDialogRect().GetPosition() != wxDefaultPosition)
        Move(GetDialogRect().GetPosition());
    else
        Centre();

    if (GetDialogRect().GetSize() != wxDefaultSize)
    {
        wxSize sz = GetDialogRect().GetSize();
        if (sz.x < GetSize().x)
            sz.x = GetSize().x;
        if (sz.y < GetSize().y)
            sz.y = GetSize().y;

        SetSize(sz);
    }

    return true;
}


/*
 * wxRichTextHTMLPropertiesDialog destructor
 */

wxRichTextHTMLPropertiesDialog::~wxRichTextHTMLPropertiesDialog()
{
////@begin wxRichTextHTMLPropertiesDialog destruction
////@end wxRichTextHTMLPropertiesDialog destruction
}


/*
 * Member initialisation
 */

void wxRichTextHTMLPropertiesDialog::Init()
{
    m_readOnly = false;
////@begin wxRichTextHTMLPropertiesDialog member initialisation
    m_codeParentSizer = NULL;
    m_configurationsCtrl = NULL;
    m_msgCtrl = NULL;
    m_codeCtrl = NULL;
////@end wxRichTextHTMLPropertiesDialog member initialisation
}


/*
 * Control creation for wxRichTextMediaPropertiesDialog
 */

void wxRichTextHTMLPropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextHTMLPropertiesDialog content construction
    wxRichTextHTMLPropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_codeParentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_codeParentSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer4 = new wxFlexGridSizer(0, 2, 0, 0);
    m_codeParentSizer->Add(itemFlexGridSizer4, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("C&onfigurations:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer4->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_configurationsCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTHTMLPROPERTIES_CONFIGURATIONS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_configurationsCtrl->SetHelpText(_("A comma-separated list of applicable configurations. Leave empty to apply to all configurations."));
    if (wxRichTextHTMLPropertiesDialog::ShowToolTips())
        m_configurationsCtrl->SetToolTip(_("A comma-separated list of applicable configurations. Leave empty to apply to all configurations."));
    itemFlexGridSizer4->Add(m_configurationsCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer4->Add(itemBoxSizer8, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox9 = new wxCheckBox( itemDialog1, ID_RICHTEXTHTMLPROPERTIES_PARA_ALWAYS, _("&Always wrap with paragraph tag"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox9->SetValue(false);
    itemCheckBox9->SetHelpText(_("Normally an HTML object on its own will not be wrapped in a paragraph or div tag."));
    if (wxRichTextHTMLPropertiesDialog::ShowToolTips())
        itemCheckBox9->SetToolTip(_("Normally an HTML object on its own will not be wrapped in a paragraph or div tag."));
    itemBoxSizer8->Add(itemCheckBox9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemFlexGridSizer4->AddGrowableCol(1);

    m_codeParentSizer->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_msgCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&HTML code:"), wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    m_msgCtrl->Wrap(wxDLG_UNIT(itemDialog1, wxSize(233, -1)).x);
    m_codeParentSizer->Add(m_msgCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_codeCtrl = new wxHTMLPropertiesEditorCodeEditorCtrl( itemDialog1, ID_RICHTEXTHTMLPROPERTIES_CODE, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(267, 154)), UIUtilities::GetControlBorderStyle() );
    m_codeParentSizer->Add(m_codeCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine13 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_codeParentSizer->Add(itemStaticLine13, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer14 = new wxStdDialogButtonSizer;

    m_codeParentSizer->Add(itemStdDialogButtonSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemButton15->SetHelpText(_("Confirms your changes."));
    if (wxRichTextHTMLPropertiesDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer14->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Cancels your changes."));
    if (wxRichTextHTMLPropertiesDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Cancels your changes."));
    itemStdDialogButtonSizer14->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextHTMLPropertiesDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Shows help on this dialog."));
    itemStdDialogButtonSizer14->AddButton(itemButton17);

    itemStdDialogButtonSizer14->Realize();

    // Set validators
    m_configurationsCtrl->SetValidator( wxGenericValidator(& m_info.m_configurations) );
    itemCheckBox9->SetValidator( wxGenericValidator(& m_info.m_forceParagraphTag) );
////@end wxRichTextHTMLPropertiesDialog content construction

    m_codeCtrl->SetHelpText(_("Type HTML here, to be placed in the ebook for appropriate formats."));

    if (!sm_customMessage.IsEmpty())
        m_msgCtrl->SetLabel(sm_customMessage);
        
    m_codeCtrl->SetFocus();
}

void wxRichTextHTMLPropertiesDialog::EndModal(int retCode)
{
#ifdef __WXMSW__
    // Stop code editor caret implementation interfering with other controls
    // by deleting it before a wxRTC control gets the focus again.
    // Otherwise the wxRTC caret disappears after dismissing this dialog.
    m_codeParentSizer->Detach(m_codeCtrl);
    delete m_codeCtrl;
    m_codeCtrl = NULL;
#endif

    // Save the size
    SetDialogRect(GetRect());

    wxScrollingDialog::EndModal(retCode);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTHTMLPROPERTIES_CONFIGURATIONS
 */

void wxRichTextHTMLPropertiesDialog::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

bool wxRichTextHTMLPropertiesDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    m_codeCtrl->SetValue(m_info.m_code);
    m_codeCtrl->AdjustHorizontalScrolling();
    m_codeCtrl->SetFocus();
    if (m_readOnly)
        m_codeCtrl->SetReadOnly(true);
    
    return true;
}

bool wxRichTextHTMLPropertiesDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    if (!m_readOnly)
        m_info.m_code = m_codeCtrl->GetValue();
    
    return true;
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextHTMLPropertiesDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}


/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextHTMLPropertiesDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextHTMLPropertiesDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextHTMLPropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextHTMLPropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextHTMLPropertiesDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextHTMLPropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextHTMLPropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextHTMLPropertiesDialog icon retrieval
}

/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxHTMLPropertiesEditorCodeEditorCtrl, wxCodeEditorCtrl )


/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl event table definition
 */

BEGIN_EVENT_TABLE( wxHTMLPropertiesEditorCodeEditorCtrl, wxCodeEditorCtrl )

END_EVENT_TABLE()


/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl constructors
 */

wxHTMLPropertiesEditorCodeEditorCtrl::wxHTMLPropertiesEditorCodeEditorCtrl()
{
    Init();
}

wxHTMLPropertiesEditorCodeEditorCtrl::wxHTMLPropertiesEditorCodeEditorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl creator
 */

bool wxHTMLPropertiesEditorCodeEditorCtrl::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxCodeEditorCtrl::Create(parent, id, pos, size, style);

    SetLanguage(wxT("HTML"), true);

    return true;
}

/*!
 * wxHTMLPropertiesEditorCodeEditorCtrl destructor
 */

wxHTMLPropertiesEditorCodeEditorCtrl::~wxHTMLPropertiesEditorCodeEditorCtrl()
{
}

/*!
 * Member initialisation
 */

void wxHTMLPropertiesEditorCodeEditorCtrl::Init()
{
}

// Override to provide storage for editor settings
wxCodeEditorSettings* wxHTMLPropertiesEditorCodeEditorCtrl::GetEditorSettings()
{
    return wxRichTextHTMLPropertiesDialog::GetCodeEditorSettings();
}

// Editing notification
void wxHTMLPropertiesEditorCodeEditorCtrl::OnModify()
{
}
