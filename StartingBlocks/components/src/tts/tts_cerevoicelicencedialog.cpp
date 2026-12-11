/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoicelicencedialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 18:34:39
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

////@begin includes
////@end includes

#include "wx/textfile.h"

#include "tts/tts_cerevoicelicencedialog.h"
#include "tts/tts_cerevoice_common.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxTTSCereVoiceLicenceDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTTSCereVoiceLicenceDialog, wxScrollingDialog )


/*!
 * wxTTSCereVoiceLicenceDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTTSCereVoiceLicenceDialog, wxScrollingDialog )

////@begin wxTTSCereVoiceLicenceDialog event table entries
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE, wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogBrowseFileClick )
    EVT_UPDATE_UI( ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE, wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogBrowseFileUpdate )
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE_BROWSE, wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogLicenceBrowseClick )
    EVT_BUTTON( wxID_OK, wxTTSCereVoiceLicenceDialog::OnOkClick )
////@end wxTTSCereVoiceLicenceDialog event table entries

END_EVENT_TABLE()

/*!
 * wxTTSCereVoiceLicenceDialog constructors
 */

wxTTSCereVoiceLicenceDialog::wxTTSCereVoiceLicenceDialog()
{
    Init();
}

wxTTSCereVoiceLicenceDialog::wxTTSCereVoiceLicenceDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wxTTSCereVoiceLicenceDialog creator
 */

bool wxTTSCereVoiceLicenceDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxTTSCereVoiceLicenceDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTTSCereVoiceLicenceDialog creation
    return true;
}

/*!
 * wxTTSCereVoiceLicenceDialog destructor
 */

wxTTSCereVoiceLicenceDialog::~wxTTSCereVoiceLicenceDialog()
{
////@begin wxTTSCereVoiceLicenceDialog destruction
////@end wxTTSCereVoiceLicenceDialog destruction
}

/*!
 * Member initialisation
 */

void wxTTSCereVoiceLicenceDialog::Init()
{
    m_handler = NULL;

////@begin wxTTSCereVoiceLicenceDialog member initialisation
    m_nameCtrl = NULL;
    m_voiceFilenameCtrl = NULL;
    m_licenceCtrl = NULL;
    m_propertiesCtrl = NULL;
////@end wxTTSCereVoiceLicenceDialog member initialisation
}

/*!
 * Control creation for wxTTSCereVoiceLicenceDialog
 */

void wxTTSCereVoiceLicenceDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxTTSCereVoiceLicenceDialog content construction
    wxTTSCereVoiceLicenceDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_nameCtrl = new wxTextCtrl( itemDialog1, ID_TEXTCTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_nameCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("V&oice file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_voiceFilenameCtrl = new wxTextCtrl( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_VOICE_FILE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(227, -1)), 0 );
    itemBoxSizer7->Add(m_voiceFilenameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Licence:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_licenceCtrl = new wxTextCtrl( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 55)), wxTE_MULTILINE|wxTE_RICH2 );
    itemBoxSizer3->Add(m_licenceCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemButton12, 0, wxALIGN_RIGHT|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_propertiesCtrl = new wxTextCtrl( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_PROPERTIES, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(-1, 37)), wxTE_MULTILINE|wxTE_READONLY );
    itemBoxSizer3->Add(m_propertiesCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine15 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine15, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer16 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer16, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton17->SetDefault();
    itemStdDialogButtonSizer16->AddButton(itemButton17);

    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer16->AddButton(itemButton18);

    itemStdDialogButtonSizer16->Realize();

    // Set validators
    m_nameCtrl->SetValidator( wxGenericValidator(& m_voiceName) );
    m_voiceFilenameCtrl->SetValidator( wxGenericValidator(& m_voiceFilename) );
    m_licenceCtrl->SetValidator( wxGenericValidator(& m_voiceLicence) );
    m_propertiesCtrl->SetValidator( wxGenericValidator(& m_info) );
////@end wxTTSCereVoiceLicenceDialog content construction

    m_nameCtrl->SetFocus();
}

/*!
 * Should we show tooltips?
 */

bool wxTTSCereVoiceLicenceDialog::ShowToolTips()
{
    return true;
}

bool wxTTSCereVoiceLicenceDialog::TryRegister()
{
    wxTTSCereVoiceVoiceData data;
    data.m_licence = m_licenceCtrl->GetValue();
    data.m_location = m_voiceFilenameCtrl->GetValue();
    if (!data.m_licence.IsEmpty() && !data.m_location.IsEmpty())
    {
        if (!m_handler->LoadDataTemporarily(& data))
        {
            wxMessageBox(wxString::Format(_("Sorry, unable to load voice file %s."), data.m_location.c_str()),
                wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
            return false;
        }
        else
        {
            TransferDataFromWindow();
            if (!data.m_name.IsEmpty())
                m_voiceName = data.m_name;
            m_info = data.GetReadableProperties();
            TransferDataToWindow();

            return true;
        }
    }

    return false;
}

bool wxTTSCereVoiceLicenceDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    return true;
}

bool wxTTSCereVoiceLicenceDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxTTSCereVoiceLicenceDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTTSCereVoiceLicenceDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTTSCereVoiceLicenceDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxTTSCereVoiceLicenceDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTTSCereVoiceLicenceDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTTSCereVoiceLicenceDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE
 */

void wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogBrowseFileClick( wxCommandEvent& event )
{
    wxString msg = _("Choose a file");
    wxWindow* parent = wxGetTopLevelParent(this);
    wxString filename(m_voiceFilenameCtrl->GetValue());

    wxString file(wxFileNameFromPath(filename));
    wxString path(wxPathOnly(filename));
    wxString wildcard(wxT("CereVoice Voice Files (*.voice)|*.voice"));
    wildcard << wxT("|") << _("All Files (*.*)|*.*");

    wxFileDialog fileDlg(parent, msg, path, file, wildcard);
    if (fileDlg.ShowModal() == wxID_OK)
    {
        path = fileDlg.GetPath();

        m_voiceFilenameCtrl->SetValue(path);

        wxString licenceFile = wxPathOnly(path) + wxFILE_SEP_PATH + wxT("license.lic");
        if (wxFileExists(licenceFile))
        {
            wxString str = wxTTSCereVoiceVoiceData::DoReadLicence(licenceFile);
            if (!str.IsEmpty())
            {
                m_licenceCtrl->SetValue(str);
                TryRegister();
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE
 */

void wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogBrowseFileUpdate( wxUpdateUIEvent& event )
{
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE_BROWSE
 */

void wxTTSCereVoiceLicenceDialog::OnTtscerevoicepropertiesdialogLicenceBrowseClick( wxCommandEvent& event )
{
    wxString msg = _("Choose a file");
    wxWindow* parent = wxGetTopLevelParent(this);
    wxString filename(m_voiceFilenameCtrl->GetValue());

    wxString file(wxFileNameFromPath(filename));
    wxString path(wxPathOnly(filename));
    wxString wildcard(wxT("CereVoice Licence Files (*.txt;*.lic)|*.txt;*.lic"));
    wildcard << wxT("|") << _("All Files (*.*)|*.*");

    wxFileDialog fileDlg(parent, msg, path, file, wildcard);
    if (fileDlg.ShowModal() == wxID_OK)
    {
        path = fileDlg.GetPath();

        wxString str = wxTTSCereVoiceVoiceData::DoReadLicence(path);
        m_licenceCtrl->SetValue(str);
        if (!str.IsEmpty() && !m_voiceFilenameCtrl->GetValue().IsEmpty())
        {
            TryRegister();
        }
    }    
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxTTSCereVoiceLicenceDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_nameCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please enter a name."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, this);
        return;
    }
    TransferDataFromWindow();

    // Register, if we didn't already (e.g. we pasted text)
    if (m_info.IsEmpty() && !m_voiceLicence.IsEmpty() && !m_voiceFilename.IsEmpty())
    {
        if (!TryRegister())
            return;
    }

    event.Skip();
}

