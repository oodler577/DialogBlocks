/////////////////////////////////////////////////////////////////////////////
// Name:        src/richtext/richtextinserttabledialog.cpp
// Purpose:     A dialog for inserting a table into a rich text control.
// Author:      Julian Smart
// Modified by: 
// Created:     04/09/2013 10:23:54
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

#include "wx/richtext/richtextinserttabledialog.h"
#include "wx/richtext/richtexttablegallerydialog.h"
#include "wx/sysopt.h"

#include "../../include/uiutils/buttonsizer.h"
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

////@begin XPM images
////@end XPM images

void wxRichTextInsertTableDialogData::Init()
{
    m_rows = 2;
    m_cols = 2;
    m_styleSheet = NULL;
    m_separator = wxT(",");
    m_addBorders = true;
    m_breakAtNewLine = false;
}

void wxRichTextInsertTableDialogData::Copy(const wxRichTextInsertTableDialogData& data)
{
    m_rows = data.m_rows;
    m_cols = data.m_cols;
    m_template = data.m_template;
    m_filter = data.m_filter;
    m_styleSheet = data.m_styleSheet;
    m_data = data.m_data;
    m_separator = data.m_separator;
    m_name = data.m_name;
    m_addBorders = data.m_addBorders;
    m_breakAtNewLine = data.m_breakAtNewLine;
}

bool wxRichTextInsertTableDialogData::operator==(const wxRichTextInsertTableDialogData& data) const
{
    return (m_name == data.m_name) &&
        (m_rows == data.m_rows) &&
        (m_cols == data.m_cols) &&
        (m_filter == data.m_filter) &&
        (m_template == data.m_template) &&
        (m_name == data.m_name) &&
        (m_data == data.m_data) &&
        (m_addBorders == data.m_addBorders) &&
        (m_breakAtNewLine == data.m_breakAtNewLine) &&
        (m_separator == data.m_separator);
}

/*!
 * wxRichTextInsertTableDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextInsertTableDialog, wxScrollingDialog )
IMPLEMENT_HELP_PROVISION( wxRichTextInsertTableDialog )

bool wxRichTextInsertTableDialog::sm_showToolTips = false;

/*!
 * wxRichTextInsertTableDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextInsertTableDialog, wxScrollingDialog )

////@begin wxRichTextInsertTableDialog event table entries
    EVT_COMBOBOX( ID_RICHTEXTINSERTTABLEDIALOG_TEMPLATES, wxRichTextInsertTableDialog::OnRichtextinserttabledialogTemplatesSelected )
    EVT_BUTTON( ID_RICHTEXTINSERTTABLEDIALOG_GALLERY, wxRichTextInsertTableDialog::OnRichtextinserttabledialogGalleryClick )
    EVT_UPDATE_UI( ID_RICHTEXTINSERTTABLEDIALOG_GALLERY, wxRichTextInsertTableDialog::OnRichtextinserttabledialogGalleryUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextInsertTableDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextInsertTableDialog::OnHelpUpdate )
////@end wxRichTextInsertTableDialog event table entries

END_EVENT_TABLE()


/*!
 * wxRichTextInsertTableDialog constructors
 */

wxRichTextInsertTableDialog::wxRichTextInsertTableDialog()
{
    Init();
}

wxRichTextInsertTableDialog::wxRichTextInsertTableDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxRichTextInsertTableDialog creator
 */

bool wxRichTextInsertTableDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextInsertTableDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextInsertTableDialog creation
    return true;
}


/*!
 * wxRichTextInsertTableDialog destructor
 */

wxRichTextInsertTableDialog::~wxRichTextInsertTableDialog()
{
////@begin wxRichTextInsertTableDialog destruction
////@end wxRichTextInsertTableDialog destruction
}


/*!
 * Member initialisation
 */

void wxRichTextInsertTableDialog::Init()
{
    m_templateManager = NULL;
    m_galleryEditable = false;
    m_ignoreEvents = false;
    m_templateIsCustom = false;

////@begin wxRichTextInsertTableDialog member initialisation
    m_flexGridSizer = NULL;
    m_labelCtrl = NULL;
    m_tableTemplateLabel = NULL;
    m_gallerySizer = NULL;
    m_templatesCtrl = NULL;
    m_dataCtrl = NULL;
    m_separatorCtrl = NULL;
    m_stdButtonSizer = NULL;
////@end wxRichTextInsertTableDialog member initialisation
}


/*!
 * Control creation for wxRichTextInsertTableDialog
 */

void wxRichTextInsertTableDialog::CreateControls()
{    
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

////@begin wxRichTextInsertTableDialog content construction
    wxRichTextInsertTableDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_flexGridSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_labelCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_TABLE_LABEL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(120, -1)), 0 );
    m_labelCtrl->SetHelpText(_("An optional table identifier."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        m_labelCtrl->SetToolTip(_("An optional table identifier."));
    m_flexGridSizer->Add(m_labelCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Col&umns:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(itemBoxSizer8, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl9 = new wxSpinCtrl( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_COLS, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(43, -1)), wxSP_ARROW_KEYS, 1, 10000, 2 );
    itemSpinCtrl9->SetHelpText(_("The number of columns."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemSpinCtrl9->SetToolTip(_("The number of columns."));
    itemBoxSizer8->Add(itemSpinCtrl9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer8->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Rows:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer8->Add(itemStaticText11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl12 = new wxSpinCtrl( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_ROWS, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(43, -1)), wxSP_ARROW_KEYS, 1, 10000, 2 );
    itemSpinCtrl12->SetHelpText(_("The number of rows."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemSpinCtrl12->SetToolTip(_("The number of rows."));
    itemBoxSizer8->Add(itemSpinCtrl12, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Options:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(itemBoxSizer14, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer14->Add(itemBoxSizer15, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox16 = new wxCheckBox( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_BORDER, _("&Border"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox16->SetValue(false);
    itemCheckBox16->SetHelpText(_("Check to add a border and divisions."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemCheckBox16->SetToolTip(_("Check to add a border and divisions."));
    itemBoxSizer15->Add(itemCheckBox16, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_tableTemplateLabel = new wxStaticText( itemDialog1, wxID_STATIC, _("&Table template:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_tableTemplateLabel, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_gallerySizer = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(m_gallerySizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_templatesCtrlStrings;
    m_templatesCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_TEMPLATES, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_templatesCtrlStrings, wxCB_READONLY );
    m_templatesCtrl->SetHelpText(_("Available table templates."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        m_templatesCtrl->SetToolTip(_("Available table templates."));
    m_gallerySizer->Add(m_templatesCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton20 = new wxButton( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_GALLERY, _("&Gallery"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Shows a gallery of available table templates."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Shows a gallery of available table templates."));
    m_gallerySizer->Add(itemButton20, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText21 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Data:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText21, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    m_flexGridSizer->Add(itemBoxSizer22, 1, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_dataCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_DATA_CTRL, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(227, 74)), wxTE_MULTILINE|wxWANTS_CHARS );
    m_dataCtrl->SetHelpText(_("Optional data to add to the table."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        m_dataCtrl->SetToolTip(_("Optional data to add to the table."));
    itemBoxSizer22->Add(m_dataCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer22->Add(itemBoxSizer24, 0, wxALIGN_RIGHT, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText25 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Separator:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer24->Add(itemStaticText25, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_separatorCtrlStrings;
    m_separatorCtrl = new wxComboBox( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_SEPARATOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(40, -1)), m_separatorCtrlStrings, wxCB_DROPDOWN );
    m_separatorCtrl->SetHelpText(_("The separator used when entering table data."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        m_separatorCtrl->SetToolTip(_("The separator used when entering table data."));
    itemBoxSizer24->Add(m_separatorCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox27 = new wxCheckBox( itemDialog1, ID_RICHTEXTINSERTTABLEDIALOG_BREAK_ROW_AT_LINELINE, _("Ne&wlines separate rows"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox27->SetValue(false);
    itemCheckBox27->SetHelpText(_("Check if newlines separate rows."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemCheckBox27->SetToolTip(_("Check if newlines separate rows."));
    itemBoxSizer24->Add(itemCheckBox27, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableRow(4);
    m_flexGridSizer->AddGrowableCol(1);

    wxStaticLine* itemStaticLine28 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine28, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_stdButtonSizer = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(m_stdButtonSizer, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton30 = new wxButton( itemDialog1, wxID_OK, _("&Insert"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton30->SetDefault();
    itemButton30->SetHelpText(_("Inserts the table into the document."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemButton30->SetToolTip(_("Inserts the table into the document."));
    m_stdButtonSizer->AddButton(itemButton30);

    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Cancels this operation."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemButton31->SetToolTip(_("Cancels this operation."));
    m_stdButtonSizer->AddButton(itemButton31);

    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextInsertTableDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Shows help for this dialog."));
    m_stdButtonSizer->AddButton(itemButton32);

    m_stdButtonSizer->Realize();

    // Set validators
    m_labelCtrl->SetValidator( wxGenericValidator(& m_data.m_name) );
    itemSpinCtrl9->SetValidator( wxGenericValidator(& m_data.m_cols) );
    itemSpinCtrl12->SetValidator( wxGenericValidator(& m_data.m_rows) );
    itemCheckBox16->SetValidator( wxGenericValidator(& m_data.m_addBorders) );
    m_dataCtrl->SetValidator( wxGenericValidator(& m_data.m_data) );
    m_separatorCtrl->SetValidator( wxGenericValidator(& m_data.m_separator) );
    itemCheckBox27->SetValidator( wxGenericValidator(& m_data.m_breakAtNewLine) );
////@end wxRichTextInsertTableDialog content construction

    if (m_templateManager)
    {
        FillTemplates();

        m_ignoreEvents = true;
        int sel = 0;
        if (!m_data.m_template.GetName().IsEmpty())
        {
            int idx = m_templatesCtrl->FindString(m_data.m_template.GetName());
            if (idx != wxNOT_FOUND)
                sel = idx;
        }
        m_templatesCtrl->SetSelection(sel);
        m_ignoreEvents = false;
    }
    else
    {
        m_flexGridSizer->Show(m_tableTemplateLabel, false);
        m_flexGridSizer->Show(m_gallerySizer, false);
    }

    m_separatorCtrl->Freeze();
    m_separatorCtrl->Append(wxT(","));
    m_separatorCtrl->Append(wxT("|"));
    m_separatorCtrl->Append(wxT("Tab"));
    m_separatorCtrl->Append(wxT("Line"));
    m_separatorCtrl->Thaw();
    
    if (GetHelpId() == -1)
    {
        wxWindow* button = FindWindowById(wxID_HELP);
        if (button)
            m_stdButtonSizer->Show(button, false);
    }

    m_labelCtrl->SetFocus();
}

// Fill the template control
void wxRichTextInsertTableDialog::FillTemplates()
{
    wxString oldSel;
    if (m_templatesCtrl->GetSelection() != -1)
        oldSel = m_templatesCtrl->GetString(m_templatesCtrl->GetSelection());

    m_ignoreEvents = true;
    
    m_templatesCtrl->Freeze();
    m_templatesCtrl->Clear();
    m_templatesCtrl->Append(_("(none)"));
    m_templatesCtrl->Append(_("(custom)"));
    size_t i;
    for (i = 0; i < GetTemplateManager()->GetTemplates().GetCount(); i++)
    {
        wxString name = GetTemplateManager()->GetTemplates().GetTemplates()[i].GetName();
        m_templatesCtrl->Append(name);
    }    
    m_templatesCtrl->Thaw();
    
    if (!oldSel.IsEmpty())
    {
        int idx = m_templatesCtrl->FindString(oldSel);
        if (idx != -1)
            m_templatesCtrl->SetSelection(idx);
    }

    m_ignoreEvents = false;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxRichTextInsertTableDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextInsertTableDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextInsertTableDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxRichTextInsertTableDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextInsertTableDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextInsertTableDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTINSERTTABLEDIALOG_GALLERY
 */

void wxRichTextInsertTableDialog::OnRichtextinserttabledialogGalleryClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_templateManager != NULL)
    {
        TransferDataFromWindow();

        wxRichTextTableGalleryDialog dialog;
        dialog.SetTemplateManager(GetTemplateManager());
        dialog.SetFilter(m_data.m_filter);
        dialog.SetStyleSheet(m_data.m_styleSheet);
        dialog.SetInitialTemplateName(m_data.m_template.m_name);
        if (m_templateIsCustom)
            dialog.SetInitialCustomTemplate(m_data.m_template);
        dialog.Create(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            m_data.m_filter = dialog.GetFilter();
            m_data.m_template = dialog.GetTemplateSelection();
            m_templateIsCustom = dialog.IsCustomTemplateSelected();
            if (m_data.m_template.IsValid())
            {
                TransferDataToWindow();
                FillTemplates();

                int idx = m_templatesCtrl->FindString(m_data.m_template.GetName());
                if (m_templateIsCustom)
                    idx = 1; // (custom)
                if (idx != -1)
                {
                    m_ignoreEvents = true;
                    m_templatesCtrl->SetSelection(idx);
                    m_ignoreEvents = false;
                }
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTINSERTTABLEDIALOG_GALLERY
 */

void wxRichTextInsertTableDialog::OnRichtextinserttabledialogGalleryUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_templateManager != NULL);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextInsertTableDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if ((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization())
        ShowHelp(this);
}

/*!
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextInsertTableDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable((GetHelpInfo().GetHelpId() != -1) && GetHelpInfo().GetUICustomization());
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTINSERTTABLEDIALOG_TEMPLATES
 */

void wxRichTextInsertTableDialog::OnRichtextinserttabledialogTemplatesSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        if (event.GetSelection() == 0)
        {
            m_data.m_template = wxRichTextTableTemplate();
            m_templateIsCustom = false;
        }
        else if (event.GetSelection() == 1)
        {
            m_templateIsCustom = true;
        }
        else if (GetTemplateManager())
        {
            m_templateIsCustom = false;

            int sel = event.GetSelection();
            wxString name = m_templatesCtrl->GetString(sel);
            int idx = GetTemplateManager()->GetTemplates().FindByName(name);
            if (idx != -1)
            {
                m_data.m_template = GetTemplateManager()->GetTemplates().GetTemplates()[idx];                
            }
        }
    }
}
