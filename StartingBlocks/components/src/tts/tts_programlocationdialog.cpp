/////////////////////////////////////////////////////////////////////////////
// Name:        tts_programlocationdialog.cpp
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 08:57:35
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

////@begin includes
////@end includes

#include "tts/tts_programlocationdialog.h"
#include "uiutils/buttonsizer_replace.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wxTTSProgramLocationDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTTSProgramLocationDialog, wxScrollingDialog )


/*!
 * wxTTSProgramLocationDialog event table definition
 */

BEGIN_EVENT_TABLE( wxTTSProgramLocationDialog, wxScrollingDialog )

////@begin wxTTSProgramLocationDialog event table entries
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_ENGINE_PROGRAM_LOCATION, wxTTSProgramLocationDialog::OnApplicationPreferencesEngineProgramLocationUpdate )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION, wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEngineProgramLocationClick )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION, wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEngineProgramLocationUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_ENGINE_DATA_FOLDER, wxTTSProgramLocationDialog::OnApplicationPreferencesEngineDataFolderUpdate )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER, wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEspeakDataFolderClick )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER, wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEspeakDataFolderUpdate )
////@end wxTTSProgramLocationDialog event table entries

END_EVENT_TABLE()


/*!
 * wxTTSProgramLocationDialog constructors
 */

wxTTSProgramLocationDialog::wxTTSProgramLocationDialog()
{
    Init();
}

wxTTSProgramLocationDialog::wxTTSProgramLocationDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wxTTSProgramLocationDialog creator
 */

bool wxTTSProgramLocationDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxTTSProgramLocationDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxScrollingDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTTSProgramLocationDialog creation
    return true;
}


/*!
 * wxTTSProgramLocationDialog destructor
 */

wxTTSProgramLocationDialog::~wxTTSProgramLocationDialog()
{
////@begin wxTTSProgramLocationDialog destruction
////@end wxTTSProgramLocationDialog destruction
}


/*!
 * Member initialisation
 */

void wxTTSProgramLocationDialog::Init()
{
////@begin wxTTSProgramLocationDialog member initialisation
    m_engineProgramLocation = NULL;
    m_engineDataFolder = NULL;
////@end wxTTSProgramLocationDialog member initialisation
}

/*!
 * Control creation for wxTTSProgramLocationDialog
 */

void wxTTSProgramLocationDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxTTSProgramLocationDialog content construction
    wxTTSProgramLocationDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Program location:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_engineProgramLocation = new wxTextCtrl( itemDialog1, ID_APPLICATION_PREFERENCES_ENGINE_PROGRAM_LOCATION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(213, -1)), 0 );
    m_engineProgramLocation->SetHelpText(_("The full executable path for the current speech engine."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        m_engineProgramLocation->SetToolTip(_("The full executable path for the current speech engine."));
    itemBoxSizer5->Add(m_engineProgramLocation, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton7 = new wxButton( itemDialog1, ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetHelpText(_("Click to browse for the executable."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        itemButton7->SetToolTip(_("Click to browse for the executable."));
    itemBoxSizer5->Add(itemButton7, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Voices &folder:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_engineDataFolder = new wxTextCtrl( itemDialog1, ID_APPLICATION_PREFERENCES_ENGINE_DATA_FOLDER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemDialog1, wxSize(133, -1)), 0 );
    m_engineDataFolder->SetHelpText(_("The speech engine voices folder (if applicable)."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        m_engineDataFolder->SetToolTip(_("The speech engine voices folder (if applicable)."));
    itemBoxSizer9->Add(m_engineDataFolder, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxButton* itemButton11 = new wxButton( itemDialog1, ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER, _("Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Click to browse for the voices folder."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Click to browse for the voices folder."));
    itemBoxSizer9->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x, wxDLG_UNIT(itemDialog1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_HORIZONTAL, 0);

    wxStaticLine* itemStaticLine13 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine13, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer14 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer14, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemButton15->SetHelpText(_("Confirms your changes."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        itemButton15->SetToolTip(_("Confirms your changes."));
    itemStdDialogButtonSizer14->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton16->SetHelpText(_("Cancels this operation."));
    if (wxTTSProgramLocationDialog::ShowToolTips())
        itemButton16->SetToolTip(_("Cancels this operation."));
    itemStdDialogButtonSizer14->AddButton(itemButton16);

    itemStdDialogButtonSizer14->Realize();

////@end wxTTSProgramLocationDialog content construction
}

/*!
 * Should we show tooltips?
 */

bool wxTTSProgramLocationDialog::ShowToolTips()
{
    return true;
}

/// Data transfer
bool wxTTSProgramLocationDialog::TransferDataToWindow()
{
    wxScrollingDialog::TransferDataToWindow();

    wxASSERT(m_info.m_speech != NULL);

    if (!m_info.m_speech)
        return false;

    m_engineProgramLocation->SetValue(m_info.m_speech->GetProgramLocation());
    m_engineDataFolder->SetValue(m_info.m_speech->GetDataLocation());

    return true;
}

bool wxTTSProgramLocationDialog::TransferDataFromWindow()
{
    wxScrollingDialog::TransferDataFromWindow();

    wxASSERT(m_info.m_speech != NULL);

    if (!m_info.m_speech)
        return false;

    m_info.m_speech->SetProgramLocation(m_engineProgramLocation->GetValue());
    m_info.m_speech->SetDataLocation(m_engineDataFolder->GetValue());

    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wxTTSProgramLocationDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTTSProgramLocationDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTTSProgramLocationDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wxTTSProgramLocationDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTTSProgramLocationDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTTSProgramLocationDialog icon retrieval
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ENGINE_PROGRAM_LOCATION
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesEngineProgramLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_PROGRAM_LOCATION));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEngineProgramLocationClick( wxCommandEvent& event )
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
        
        // TODO: refresh this after editing
#if 0
        wxString newDataLocation = m_info.m_speech->GetDataLocation();

        // Setting the program location may have caused the data location
        // to be guessed, and therefore the voices list to become available.
        // If so, set the new data location value and update the available voices. 

        if (oldDataLocation != newDataLocation && wxDirExists(newDataLocation))
        {
            wxArrayString voices = m_info.m_speech->GetAvailableVoices();
            
            wxString sel(m_speechVoice->GetValue());
            
            m_speechVoice->Clear();
            m_speechVoice->Append(voices);
            
            m_speechVoice->SetValue(sel);
        }
#endif
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEngineProgramLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_PROGRAM_LOCATION));
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ENGINE_DATA_FOLDER
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesEngineDataFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_DATA_LOCATION));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEspeakDataFolderClick( wxCommandEvent& event )
{
    if (!m_info.m_speech)
        return;

    wxTextCtrl* textCtrl = m_engineDataFolder;
    wxString msg = _("Select the voice data folder");
    wxWindow* parent = wxGetTopLevelParent(this);

    wxDirDialog dirDlg(wxGetTopLevelParent(parent), msg, textCtrl->GetValue(), wxDD_DEFAULT_STYLE);
    if (dirDlg.ShowModal() == wxID_OK)
    {
        textCtrl->SetValue(dirDlg.GetPath());

        {
            m_info.m_speech->SetProperty(wxTTS_PROP_DATA_LOCATION, dirDlg.GetPath());
#if 0
            wxArrayString voices = m_info.m_speech->GetAvailableVoices();
            wxString sel(m_speechVoice->GetValue());

            m_speechVoice->Clear();
            m_speechVoice->Append(voices);

            m_speechVoice->SetValue(sel);
#endif
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
 */

void wxTTSProgramLocationDialog::OnApplicationPreferencesBrowseEspeakDataFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_DATA_LOCATION));
}

