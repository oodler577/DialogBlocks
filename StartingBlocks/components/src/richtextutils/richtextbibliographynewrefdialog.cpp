/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographynewrefdialog.cpp
// Purpose:     A prompt for creating or using a citation.
// Author:      Julian Smart
// Modified by: 
// Created:     06/01/2015 10:39:01
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
#include "wx/imaglist.h"
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "uiutils/uiutils.h"
#include "richtextutils/richtextbibliographynewrefdialog.h"

// For DB list control
#include "richtextutils/richtextbibliographyeditor.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextBibliographyNewRefDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBibliographyNewRefDialog, wxScrollingDialog )

/*
 * wxRichTextBibliographyNewRefDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBibliographyNewRefDialog, wxScrollingDialog )

////@begin wxRichTextBibliographyNewRefDialog event table entries
    EVT_RADIOBUTTON( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_NEW, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogNewSelected )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SHORTNAME, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogShortnameUpdate )
    EVT_RADIOBUTTON( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogFromDocumentSelected )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogFromDocumentUpdate )
    EVT_CHOICE( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabasesSelected )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabasesUpdate )
    EVT_LIST_COL_CLICK( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabaseColLeftClick )
    EVT_UPDATE_UI( ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE, wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabaseUpdate )
    EVT_BUTTON( wxID_HELP, wxRichTextBibliographyNewRefDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextBibliographyNewRefDialog::OnHelpUpdate )
    EVT_BUTTON( wxID_OK, wxRichTextBibliographyNewRefDialog::OnOkClick )
////@end wxRichTextBibliographyNewRefDialog event table entries

END_EVENT_TABLE()

wxUICustomization* wxRichTextBibliographyNewRefDialog::sm_uiCustomization = NULL;
long               wxRichTextBibliographyNewRefDialog::sm_helpId = -1;

/*
 * wxRichTextBibliographyNewRefDialog constructors
 */

wxRichTextBibliographyNewRefDialog::wxRichTextBibliographyNewRefDialog()
{
    Init();
}

wxRichTextBibliographyNewRefDialog::wxRichTextBibliographyNewRefDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextBibliographyNewRefDialog creator
 */

bool wxRichTextBibliographyNewRefDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBibliographyNewRefDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBibliographyNewRefDialog creation
    return true;
}

/*
 * wxRichTextBibliographyNewRefDialog destructor
 */

wxRichTextBibliographyNewRefDialog::~wxRichTextBibliographyNewRefDialog()
{
////@begin wxRichTextBibliographyNewRefDialog destruction
////@end wxRichTextBibliographyNewRefDialog destruction
}

/*
 * Member initialisation
 */

void wxRichTextBibliographyNewRefDialog::Init()
{
    m_disableUpdates = false;
    m_info = NULL;
    
////@begin wxRichTextBibliographyNewRefDialog member initialisation
    m_newCitationCtrl = NULL;
    m_shortNameCtrl = NULL;
    m_fromDocumentCtrl = NULL;
    m_dbChoiceCtrl = NULL;
    m_dbLabelCtrl = NULL;
    m_dbCtrl = NULL;
////@end wxRichTextBibliographyNewRefDialog member initialisation
}

/*
 * Control creation for wxRichTextBibliographyNewRefDialog
 */

void wxRichTextBibliographyNewRefDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextBibliographyNewRefDialog content construction
    wxRichTextBibliographyNewRefDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Create a new citation, or use an existing one."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_newCitationCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_NEW, _("&New citation"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
    m_newCitationCtrl->SetValue(true);
    m_newCitationCtrl->SetHelpText(_("Select to create a new citation."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        m_newCitationCtrl->SetToolTip(_("Select to create a new citation."));
    itemBoxSizer3->Add(m_newCitationCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer7->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("Short &name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    m_shortNameCtrl = new wxTextCtrl( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SHORTNAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(100, -1)), 0 );
    m_shortNameCtrl->SetHelpText(_("The mandatory short name for this item, such as Smart2014."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        m_shortNameCtrl->SetToolTip(_("The mandatory short name for this item, such as Smart2014."));
    itemBoxSizer7->Add(m_shortNameCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    m_fromDocumentCtrl = new wxRadioButton( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT, _("From a &database of entries"), wxDefaultPosition, wxDefaultSize, 0 );
    m_fromDocumentCtrl->SetValue(false);
    m_fromDocumentCtrl->SetHelpText(_("Select to choose an existing item from a database."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        m_fromDocumentCtrl->SetToolTip(_("Select to choose an existing item from a database."));
    itemBoxSizer3->Add(m_fromDocumentCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer12, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer12->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_dbChoiceCtrlStrings;
    m_dbChoiceCtrl = new wxChoice( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(147, -1)), m_dbChoiceCtrlStrings, 0 );
    m_dbChoiceCtrl->SetHelpText(_("A list of databases available in this project."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        m_dbChoiceCtrl->SetToolTip(_("A list of databases available in this project."));
    itemBoxSizer12->Add(m_dbChoiceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 2)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_dbLabelCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("&Entries:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_dbLabelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    m_dbCtrl = new wxRichTextBibliographyEditorCtrl( itemDialog1, ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(300, 122)), wxLC_REPORT|wxLC_VIRTUAL );
    itemBoxSizer3->Add(m_dbCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer18 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer18, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(4, -1)).x);
    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetHelpText(_("Cancels this operation."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        itemButton19->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer18->AddButton(itemButton19);

    wxButton* itemButton20 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton20->SetHelpText(_("Shows help for this dialog."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        itemButton20->SetToolTip(_("Shows help for this dialog."));
    itemStdDialogButtonSizer18->AddButton(itemButton20);

    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetDefault();
    itemButton21->SetHelpText(_("Confirms your changes."));
    if (wxRichTextBibliographyNewRefDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer18->AddButton(itemButton21);

    itemStdDialogButtonSizer18->Realize();

////@end wxRichTextBibliographyNewRefDialog content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextBibliographyNewRefDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

bool wxRichTextBibliographyNewRefDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    FillDatabases();
    
    return true;
}

bool wxRichTextBibliographyNewRefDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    
    return true;
}

// Get the properties that this returns
wxRichTextProperties wxRichTextBibliographyNewRefDialog::GetProperties() const
{
    wxRichTextProperties properties;
    properties.SetProperty(wxT("Type"), wxT("Article"));
    if (m_newCitationCtrl->GetValue())
    {
        properties.SetProperty(wxT("Short name"), m_shortNameCtrl->GetValue());
    }
    else
    {
        if (m_info)
        {
            if (m_dbChoiceCtrl->GetCount() > 0)
            {
                int idx = m_dbChoiceCtrl->GetSelection();
                if (idx != -1)
                {
                    int sel = ListCtrlUtilities::GetSelection(* m_dbCtrl);
                    if (sel != -1)
                    {
                        const wxRichTextBibRef& bib = m_info->GetBibs()[idx].GetBibRefs()[sel];
                        properties = bib.GetProperties();
                    }
                }
            }
        }
    }
    return properties;
}

void wxRichTextBibliographyNewRefDialog::FillDatabases()
{
    m_disableUpdates = true;
    
    if (m_info)
    {
        m_dbChoiceCtrl->Freeze();
        
        size_t i;
        for (i = 0; i < m_info->GetBibs().GetCount(); i++)
        {
            m_dbChoiceCtrl->Append(m_info->GetBibs()[i].GetName());
        }
        
        m_dbChoiceCtrl->Thaw();
        
        if (m_info->GetBibs().GetCount() > 0)
        {
            m_dbChoiceCtrl->SetSelection(0);
            FillDatabase(0);
        }
    }

    m_disableUpdates = false;
}

void wxRichTextBibliographyNewRefDialog::FillDatabase(int idx)
{
    m_dbCtrl->DeleteAllItems();
    m_dbCtrl->SetItemCount(0);
    while (m_dbCtrl->GetColumnCount() > 0)
        m_dbCtrl->DeleteColumn(0);
    m_dbCtrl->SetDB(NULL);

    // TODO: adapt to resolution
    int width = 100;

    if (m_info && idx > -1 && idx < (int) m_info->GetBibs().GetCount())
    {
        wxRichTextBibRefDB* db = & (m_info->GetBibs()[idx]);
        size_t i;
        for (i = 0; i < db->GetTemplate().GetFieldTemplates().GetCount(); i++)
        {
            wxString name = db->GetTemplate().GetFieldTemplates()[i].GetName();
            m_dbCtrl->InsertColumn(i, name, wxLIST_FORMAT_LEFT, width);
        }

        m_dbCtrl->SetDB(db);
        m_dbCtrl->SetItemCount(db->GetBibRefs().GetCount());
        m_dbCtrl->RefreshItems(0, db->GetBibRefs().GetCount()-1);
    }
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextBibliographyNewRefDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBibliographyNewRefDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBibliographyNewRefDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextBibliographyNewRefDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBibliographyNewRefDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBibliographyNewRefDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextBibliographyNewRefDialog::OnHelpClick( wxCommandEvent& event )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextBibliographyNewRefDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextBibliographyNewRefDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_newCitationCtrl->GetValue())
    {
        wxString shortName = m_shortNameCtrl->GetValue();
        if (shortName.IsEmpty())
        {
            wxMessageBox(_("Please enter a short, unique name."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
            return;
        }
    }
    else
    {
        int sel = ListCtrlUtilities::GetSelection(* m_dbCtrl);
        if (sel == -1)
        {
            wxMessageBox(_("Please select an item."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
            return;
        }
    }

    event.Skip();
}

/*
 * wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_NEW
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogNewSelected( wxCommandEvent& event )
{
}

/*
 * wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogFromDocumentSelected( wxCommandEvent& event )
{
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogFromDocumentUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info && m_info->GetBibs().GetCount() > 0);
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabasesSelected( wxCommandEvent& event )
{
    if (m_disableUpdates)
        return;
    int idx = event.GetSelection();
    FillDatabase(idx);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabasesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info && m_info->GetBibs().GetCount() > 0 && m_fromDocumentCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SHORTNAME
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogShortnameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_newCitationCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabaseUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info && m_info->GetBibs().GetCount() > 0 && m_fromDocumentCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE
 */

void wxRichTextBibliographyNewRefDialog::OnRichtextbibliographynewrefdialogDatabaseColLeftClick( wxListEvent& event )
{
    int idx = m_dbChoiceCtrl->GetSelection();

    if (m_info && idx > -1 && idx < (int) m_info->GetBibs().GetCount())
    {
        wxRichTextBibRefDB* db = & (m_info->GetBibs()[idx]);

        int col = event.GetColumn();
        if (col >= 0 && col < (int) db->GetTemplate().GetFieldTemplates().GetCount())
        {
            wxRichTextBibFieldTemplate& fieldTempl = db->GetTemplate().GetFieldTemplates()[col];
            db->SortDatabase(fieldTempl.GetName());            
            m_dbCtrl->SetItemCount(db->GetBibRefs().GetCount());
            m_dbCtrl->RefreshItems(0, db->GetBibRefs().GetCount()-1);
        }
    }
}

#endif
    // wxHAVE_RICHTEXT2

