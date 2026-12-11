/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoicepropertiesdialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 12:04:56
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

////@begin includes
////@end includes

#include "tts/tts_cerevoice.h"

#include "tts/tts_cerevoicepropertiesdialog.h"
#include "tts/tts_cerevoicelicencedialog.h"
#include "tts/tts_cerevoice_common.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wxTTSCereVoicePropertiesDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTTSCereVoicePropertiesDialog, wxScrollingDialog )


/*!
 * wxTTSCereVoicePropertiesDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTTSCereVoicePropertiesDialog, wxScrollingDialog )

////@begin wxTTSCereVoicePropertiesDialog event table entries
    EVT_LISTBOX( ID_TTSCEREVOICEPROPERTIESDIALOG_LISTBOX, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogListboxSelected )
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_ADD, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogAddClick )
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogEditClick )
    EVT_UPDATE_UI( ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogEditUpdate )
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogDeleteClick )
    EVT_UPDATE_UI( ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogDeleteUpdate )
    EVT_BUTTON( ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogBrowseClick )
    EVT_UPDATE_UI( ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE, wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogBrowseUpdate )
////@end wxTTSCereVoicePropertiesDialog event table entries

END_EVENT_TABLE()

/*!
 * wxTTSCereVoicePropertiesDialog constructors
 */

wxTTSCereVoicePropertiesDialog::wxTTSCereVoicePropertiesDialog()
{
    Init();
}

wxTTSCereVoicePropertiesDialog::wxTTSCereVoicePropertiesDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wxTTSCereVoicePropertiesDialog creator
 */

bool wxTTSCereVoicePropertiesDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxTTSCereVoicePropertiesDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTTSCereVoicePropertiesDialog creation
    return true;
}


/*!
 * wxTTSCereVoicePropertiesDialog destructor
 */

wxTTSCereVoicePropertiesDialog::~wxTTSCereVoicePropertiesDialog()
{
////@begin wxTTSCereVoicePropertiesDialog destruction
////@end wxTTSCereVoicePropertiesDialog destruction
}


/*!
 * Member initialisation
 */

void wxTTSCereVoicePropertiesDialog::Init()
{
    m_currentVoice = -1;
    m_handler = NULL;

////@begin wxTTSCereVoicePropertiesDialog member initialisation
    m_innerSizer = NULL;
    m_listCtrl = NULL;
    m_programLocationSizer = NULL;
    m_engineProgramLocation = NULL;
////@end wxTTSCereVoicePropertiesDialog member initialisation
}


/*!
 * Control creation for wxTTSCereVoicePropertiesDialog
 */

void wxTTSCereVoicePropertiesDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxTTSCereVoicePropertiesDialog content construction
    wxTTSCereVoicePropertiesDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("V&oices:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer5, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxArrayString m_listCtrlStrings;
    m_listCtrl = new wxListBox( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_LISTBOX, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(173, 98)), m_listCtrlStrings, wxLB_SINGLE );
    itemBoxSizer5->Add(m_listCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxALIGN_TOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton8 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton8, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton9, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemButton10, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_programLocationSizer = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(m_programLocationSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Program location:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_programLocationSizer->Add(itemStaticText12, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    m_programLocationSizer->Add(itemBoxSizer13, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_engineProgramLocation = new wxTextCtrl( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_PROGRAM_LOCATION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(213, -1)), 0 );
    m_engineProgramLocation->SetHelpText(_("The full executable path for the current speech engine."));
    if (wxTTSCereVoicePropertiesDialog::ShowToolTips())
        m_engineProgramLocation->SetToolTip(_("The full executable path for the current speech engine."));
    itemBoxSizer13->Add(m_engineProgramLocation, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton15 = new wxButton( itemDialog1, ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetHelpText(_("Click to browse for the executable."));
    if (wxTTSCereVoicePropertiesDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Click to browse for the executable."));
    itemBoxSizer13->Add(itemButton15, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine16 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_innerSizer->Add(itemStaticLine16, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer17 = new wxStdDialogButtonSizer;

    m_innerSizer->Add(itemStdDialogButtonSizer17, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton18 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton18->SetDefault();
    itemStdDialogButtonSizer17->AddButton(itemButton18);

    wxButton* itemButton19 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer17->AddButton(itemButton19);

    itemStdDialogButtonSizer17->Realize();

////@end wxTTSCereVoicePropertiesDialog content construction

    if (!m_handler->HasCapability(wxTTS_CAP_PROGRAM_LOCATION))
        m_innerSizer->Show(m_programLocationSizer, false);
}

/*!
 * Should we show tooltips?
 */

bool wxTTSCereVoicePropertiesDialog::ShowToolTips()
{
    return true;
}

void wxTTSCereVoicePropertiesDialog::FillVoiceList()
{
    m_currentVoice = -1;
    m_listCtrl->Clear();
    wxTTSCereVoiceGlobalData* data = m_handler->GetGlobalData();
    size_t i;
    for (i = 0; i < data->GetVoices().GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* voiceData = data->GetVoices()[i];
        m_listCtrl->Append(voiceData->m_name);
    }

    if (m_listCtrl->GetCount() > 0)
    {
        m_listCtrl->SetSelection(0);
        m_currentVoice = 0;
        ShowVoice(0);
    }
}

void wxTTSCereVoicePropertiesDialog::SaveCurrentVoice()
{
}

void wxTTSCereVoicePropertiesDialog::ShowVoice(int idx)
{
#if 0
    wxTTSCereVoiceGlobalData* data = m_handler->GetGlobalData();
    if (idx == -1)
    {
        m_voiceFilenameCtrl->Clear();
        m_licenceCtrl->Clear();
    }
    else if (idx < (int) data->GetVoices().GetCount())
    {
        wxTTSCereVoiceVoiceData* voiceData = data->GetVoices()[idx];
        m_voiceFilenameCtrl->SetValue(voiceData->m_name);
        m_licenceCtrl->SetValue(voiceData->m_location);
    }
#endif
}

// Data transfer
bool wxTTSCereVoicePropertiesDialog::TransferDataToWindow()
{
    bool addedFromNative = false;

    wxASSERT(m_handler != NULL);

    m_engineProgramLocation->SetValue(m_info.m_speech->GetProgramLocation());

    if (m_handler->GetGlobalData()->GetVoices().GetCount() == 0)
    {
        m_handler->GetGlobalData()->PopulateFromNativeVoices(m_handler);
        if (m_handler->GetGlobalData()->GetVoices().GetCount() > 0)
        {
            addedFromNative = true;
            if (!m_handler->GetConfigFilename().IsEmpty())
            {
                m_handler->GetGlobalData()->SaveCereVoiceConfiguration(m_handler->GetConfigFilename());
            }
        }
    }

    FillVoiceList();

    wxScrollingDialog::TransferDataToWindow();

    if (addedFromNative)
        wxMessageBox(_("Found existing voice files."), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION);

    return true;
}

bool wxTTSCereVoicePropertiesDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();
    m_info.m_speech->SetProgramLocation(m_engineProgramLocation->GetValue());
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxTTSCereVoicePropertiesDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTTSCereVoicePropertiesDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTTSCereVoicePropertiesDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxTTSCereVoicePropertiesDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTTSCereVoicePropertiesDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTTSCereVoicePropertiesDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_BUTTON
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogAddClick( wxCommandEvent& event )
{
    wxTTSCereVoiceLicenceDialog dialog;
    dialog.SetHandler(m_handler);
    dialog.Create(this);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxTTSCereVoiceVoiceData* voiceData = new wxTTSCereVoiceVoiceData;

        voiceData->m_name = dialog.GetVoiceName();

        voiceData->m_name = dialog.GetVoiceName();
        voiceData->m_licence = dialog.GetVoiceLicence();
        voiceData->m_location = dialog.GetVoiceFilename();

        if (!m_handler->LoadDataTemporarily(voiceData))
        {
            wxMessageBox(wxString::Format(_("Sorry, unable to load voice file %s."), voiceData->m_location.c_str()),
                wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));

            delete voiceData;
        }
        else
        {
            wxTTSCereVoiceGlobalData* data = m_handler->GetGlobalData();
            data->GetVoices().Add(voiceData);

            FillVoiceList();

            if (!m_handler->GetConfigFilename().IsEmpty())
            {
                data->SaveCereVoiceConfiguration(m_handler->GetConfigFilename());
            }

            //wxMessageBox(voiceData->GetReadableProperties());
        }
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_BUTTON1
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogDeleteClick( wxCommandEvent& event )
{
    if (m_currentVoice != -1)
    {
        wxTTSCereVoiceGlobalData* data = m_handler->GetGlobalData();
        wxTTSCereVoiceVoiceData* voiceData = data->GetVoices()[m_currentVoice];
        
        if (wxNO == wxMessageBox(wxString::Format(_("Delete %s?"), voiceData->m_name.c_str()), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
            return;

        data->GetVoices().RemoveAt(m_currentVoice);
        delete voiceData;

        m_currentVoice = -1;

        FillVoiceList();

        if (!m_handler->GetConfigFilename().IsEmpty())
        {
            data->SaveCereVoiceConfiguration(m_handler->GetConfigFilename());
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_BUTTON1
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentVoice != -1);
}

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_LISTBOX
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogListboxSelected( wxCommandEvent& event )
{
    SaveCurrentVoice();
    m_currentVoice = event.GetSelection();
    if (m_currentVoice != -1)
    {
        ShowVoice(m_currentVoice);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogEditClick( wxCommandEvent& event )
{
    wxTTSCereVoiceGlobalData* data = m_handler->GetGlobalData();
    if (m_currentVoice == -1 || m_currentVoice >= (int) data->GetVoices().GetCount())
        return;

    wxTTSCereVoiceVoiceData* voiceData = data->GetVoices()[m_currentVoice];

    wxString oldName = voiceData->m_name;
    wxString oldLicence = voiceData->m_licence;
    wxString oldLocation = voiceData->m_location;

    wxTTSCereVoiceLicenceDialog dialog;
    dialog.SetVoiceName(voiceData->m_name);
    dialog.SetVoiceLicence(voiceData->m_licence);
    dialog.SetVoiceFilename(voiceData->m_location);
    dialog.SetInfo(voiceData->GetReadableProperties());
    dialog.SetHandler(m_handler);
    dialog.Create(this);
    if (dialog.ShowModal() == wxID_OK)
    {
        if (voiceData->m_gender.IsEmpty() || oldName != dialog.GetVoiceName() || oldLicence != dialog.GetVoiceLicence() || oldLocation != dialog.GetVoiceFilename())
        {
            voiceData->m_name = dialog.GetVoiceName();
            voiceData->m_licence = dialog.GetVoiceLicence();
            voiceData->m_location = dialog.GetVoiceFilename();

            if (!m_handler->LoadDataTemporarily(voiceData))
            {
                wxLogError(wxString::Format(_("Sorry, unable to load voice file %s."), voiceData->m_location.c_str()));
            }
            else
            {
                FillVoiceList();

                if (!m_handler->GetConfigFilename().IsEmpty())
                {
                    data->SaveCereVoiceConfiguration(m_handler->GetConfigFilename());
                }

                //wxMessageBox(voiceData->GetReadableProperties());
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentVoice != -1);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogBrowseClick( wxCommandEvent& event )
{
    if (!m_info.m_speech)
        return;

    wxTextCtrl* textCtrl = m_engineProgramLocation;
    
    wxString msg = _("Choose a command");
    wxWindow* parent = wxGetTopLevelParent(this);
    wxString filename(textCtrl->GetValue());

    wxString file(wxFileNameFromPath(filename));
    wxString path(wxPathOnly(filename));
#ifdef __WXMSW__
    wxString wildcard(wxT("*.*"));
#else
    wxString wildcard(wxT("*"));
#endif

    wxFileDialog fileDlg(parent, msg, path, file, wildcard);
    if (fileDlg.ShowModal() == wxID_OK)
    {
        path = fileDlg.GetPath();

        textCtrl->SetValue(path);

        wxString oldDataLocation = m_info.m_speech->GetDataLocation();

        m_info.m_speech->SetProgramLocation(path);
    }        
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE
 */

void wxTTSCereVoicePropertiesDialog::OnTtscerevoicepropertiesdialogBrowseUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE in wxTTSCereVoicePropertiesDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE in wxTTSCereVoicePropertiesDialog. 
}

