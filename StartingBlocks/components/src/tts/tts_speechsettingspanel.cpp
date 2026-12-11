/////////////////////////////////////////////////////////////////////////////
// Name:        tts_speechsettingspanel.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     19/02/2009 07:08:51
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

#include "wx/filename.h"

////@begin includes
////@end includes

#include "tts/tts_speechsettingspanel.h"
#include "tts/tts_custompronunciationdialog.h"

////@begin XPM images
////@end XPM images

/*
 * wxTTSSpeechSettingsPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxTTSSpeechSettingsPanel, wxPanel )


/*
 * wxTTSSpeechSettingsPanel event table definition
 */

BEGIN_EVENT_TABLE( wxTTSSpeechSettingsPanel, wxPanel )

////@begin wxTTSSpeechSettingsPanel event table entries
    EVT_CHOICE( ID_APPLICATION_PREFERENCES_ENGINE, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEngineSelected )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_ENGINE_PROPERTIES, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEnginePropertiesClick )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_ENGINE_PROPERTIES, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEnginePropertiesUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_ESPEAK_VOICE, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEspeakVoiceUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_ESPEAK_VOICE_VARIANT, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEspeakVoiceVariantUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_SPEECH_SPEED, wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechSpeedUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_SPEECH_VOLUME, wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechVolumeUpdate )
    EVT_UPDATE_UI( ID_APPLICATION_PREFERENCES_SPEECH_PITCH, wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechPitchUpdate )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_TEST_SPEECH, wxTTSSpeechSettingsPanel::OnApplicationPreferencesTestSpeechClick )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_EDIT_PRONUNCIATIONS, wxTTSSpeechSettingsPanel::OnApplicationPreferencesEditPronunciationsClick )
    EVT_BUTTON( ID_APPLICATION_PREFERENCES_RESET_SPEECH_SETTINGS, wxTTSSpeechSettingsPanel::OnApplicationPreferencesResetSpeechSettingsClick )
////@end wxTTSSpeechSettingsPanel event table entries

END_EVENT_TABLE()

bool wxTTSSpeechSettingsPanel::m_showToolTips = true;

/*
 * wxTTSSpeechSettingsPanel constructors
 */

wxTTSSpeechSettingsPanel::wxTTSSpeechSettingsPanel()
{
    Init();
}

wxTTSSpeechSettingsPanel::wxTTSSpeechSettingsPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxTTSSpeechSettingsPanel creator
 */

bool wxTTSSpeechSettingsPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxTTSSpeechSettingsPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxTTSSpeechSettingsPanel creation
    return true;
}


/*
 * wxTTSSpeechSettingsPanel destructor
 */

wxTTSSpeechSettingsPanel::~wxTTSSpeechSettingsPanel()
{
////@begin wxTTSSpeechSettingsPanel destruction
////@end wxTTSSpeechSettingsPanel destruction
}


/*
 * Member initialisation
 */

void wxTTSSpeechSettingsPanel::Init()
{
    m_ignoreEvents = false;

////@begin wxTTSSpeechSettingsPanel member initialisation
    m_innerSizer = NULL;
    m_speechEngineCtrl = NULL;
    m_urlCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_speechVoice = NULL;
    m_speechVoiceVariant = NULL;
    m_speechSpeed = NULL;
    m_speechVolume = NULL;
    m_speechPitch = NULL;
    m_speechTestText = NULL;
    m_buttonGroupSizer = NULL;
    m_testSpeechCtrl = NULL;
    m_editCustomPronunciationsCtrl = NULL;
    m_resetSpeechSettingsCtrl = NULL;
////@end wxTTSSpeechSettingsPanel member initialisation
}


/*
 * Control creation for wxTTSSpeechSettingsPanel
 */

void wxTTSSpeechSettingsPanel::CreateControls()
{    
////@begin wxTTSSpeechSettingsPanel content construction
    wxTTSSpeechSettingsPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer4, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer5, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel1, wxID_STATIC, _("Speech &engine:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer5->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer5->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_speechEngineCtrlStrings;
    m_speechEngineCtrl = new wxChoice( itemPanel1, ID_APPLICATION_PREFERENCES_ENGINE, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(120, -1)), m_speechEngineCtrlStrings, 0 );
    m_speechEngineCtrl->SetHelpText(_("The speech engine to use."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechEngineCtrl->SetToolTip(_("The speech engine to use."));
    itemBoxSizer7->Add(m_speechEngineCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemPanel1, ID_APPLICATION_PREFERENCES_ENGINE_PROPERTIES, _("&Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Shows the properties for this speech engine."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        itemButton9->SetToolTip(_("Shows the properties for this speech engine."));
    itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer4->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_urlCtrl = new wxHyperlinkCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_GET_ESPEAK, _("Speech engine web site"), wxEmptyString, wxDefaultPosition, wxDefaultSize, wxHL_DEFAULT_STYLE );
    itemBoxSizer4->Add(m_urlCtrl, 0, wxALIGN_BOTTOM|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(-1, 35)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    m_innerSizer->Add(m_descriptionCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 1)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer16 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer16, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer17 = new wxFlexGridSizer(2, 1, 0, 0);
    itemBoxSizer16->Add(itemFlexGridSizer17, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer17->Add(itemBoxSizer18, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText19 = new wxStaticText( itemPanel1, wxID_STATIC, _("Vo&ice:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText19, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_speechVoiceStrings;
    m_speechVoice = new wxComboBox( itemPanel1, ID_APPLICATION_PREFERENCES_ESPEAK_VOICE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_speechVoiceStrings, wxCB_DROPDOWN );
    m_speechVoice->SetHelpText(_("The voice to use."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechVoice->SetToolTip(_("The voice to use."));
    itemBoxSizer18->Add(m_speechVoice, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer17->Add(itemBoxSizer21, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText22 = new wxStaticText( itemPanel1, wxID_STATIC, _("V&oice variant:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText22, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxArrayString m_speechVoiceVariantStrings;
    m_speechVoiceVariant = new wxComboBox( itemPanel1, ID_APPLICATION_PREFERENCES_ESPEAK_VOICE_VARIANT, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_speechVoiceVariantStrings, wxCB_READONLY );
    m_speechVoiceVariant->SetHelpText(_("The voice variant."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechVoiceVariant->SetToolTip(_("The voice variant."));
    itemBoxSizer21->Add(m_speechVoiceVariant, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemFlexGridSizer17->AddGrowableCol(0);

    itemBoxSizer16->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer25 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer16->Add(itemFlexGridSizer25, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText26 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Speed:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText26, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer25->Add(itemBoxSizer27, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_speechSpeed = new wxSpinCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_SPEECH_SPEED, wxT("50"), wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 50 );
    m_speechSpeed->SetHelpText(_("The voice speed."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechSpeed->SetToolTip(_("The voice speed."));
    itemBoxSizer27->Add(m_speechSpeed, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( itemPanel1, wxID_STATIC, _("%"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer27->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(1, -1)).x);

    wxStaticText* itemStaticText30 = new wxStaticText( itemPanel1, wxID_STATIC, _("Vol&ume:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText30, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer25->Add(itemBoxSizer31, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_speechVolume = new wxSpinCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_SPEECH_VOLUME, wxT("50"), wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 50 );
    m_speechVolume->SetHelpText(_("The voice volume."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechVolume->SetToolTip(_("The voice volume."));
    itemBoxSizer31->Add(m_speechVolume, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText33 = new wxStaticText( itemPanel1, wxID_STATIC, _("%"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer31->Add(itemStaticText33, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(1, -1)).x);

    wxStaticText* itemStaticText34 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Pitch:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer25->Add(itemStaticText34, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer35 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer25->Add(itemBoxSizer35, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_speechPitch = new wxSpinCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_SPEECH_PITCH, wxT("50"), wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 50 );
    m_speechPitch->SetHelpText(_("The voice pitch."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechPitch->SetToolTip(_("The voice pitch."));
    itemBoxSizer35->Add(m_speechPitch, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText37 = new wxStaticText( itemPanel1, wxID_STATIC, _("%"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer35->Add(itemStaticText37, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(1, -1)).x);

    m_innerSizer->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText39 = new wxStaticText( itemPanel1, wxID_STATIC, _("Test &text:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_innerSizer->Add(itemStaticText39, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer40 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer40, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer41 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(itemBoxSizer41, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_speechTestText = new wxTextCtrl( itemPanel1, ID_APPLICATION_PREFERENCES_SPEECH_TEST_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(53, 31)), wxTE_MULTILINE );
    m_speechTestText->SetHelpText(_("Type test text here."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_speechTestText->SetToolTip(_("Type test text here."));
    itemBoxSizer41->Add(m_speechTestText, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_buttonGroupSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(m_buttonGroupSizer, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_testSpeechCtrl = new wxButton( itemPanel1, ID_APPLICATION_PREFERENCES_TEST_SPEECH, _("Test Te&xt to Speech"), wxDefaultPosition, wxDefaultSize, 0 );
    m_testSpeechCtrl->SetHelpText(_("Click to test speech settings."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_testSpeechCtrl->SetToolTip(_("Click to test speech settings."));
    m_buttonGroupSizer->Add(m_testSpeechCtrl, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_editCustomPronunciationsCtrl = new wxButton( itemPanel1, ID_APPLICATION_PREFERENCES_EDIT_PRONUNCIATIONS, _("Edit Custom &Pronunciations"), wxDefaultPosition, wxDefaultSize, 0 );
    m_editCustomPronunciationsCtrl->SetHelpText(_("Click to define replacements for difficult words."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_editCustomPronunciationsCtrl->SetToolTip(_("Click to define replacements for difficult words."));
    m_buttonGroupSizer->Add(m_editCustomPronunciationsCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_resetSpeechSettingsCtrl = new wxButton( itemPanel1, ID_APPLICATION_PREFERENCES_RESET_SPEECH_SETTINGS, _("&Reset Speech Settings"), wxDefaultPosition, wxDefaultSize, 0 );
    m_resetSpeechSettingsCtrl->SetHelpText(_("Click to reset speech settings to the defaults."));
    if (wxTTSSpeechSettingsPanel::ShowToolTips())
        m_resetSpeechSettingsCtrl->SetToolTip(_("Click to reset speech settings to the defaults."));
    m_buttonGroupSizer->Add(m_resetSpeechSettingsCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    // Set validators
    m_speechSpeed->SetValidator( wxGenericValidator(& m_info.m_speed) );
    m_speechVolume->SetValidator( wxGenericValidator(& m_info.m_volume) );
    m_speechPitch->SetValidator( wxGenericValidator(& m_info.m_pitch) );
    m_speechTestText->SetValidator( wxGenericValidator(& m_info.m_testText) );
////@end wxTTSSpeechSettingsPanel content construction
}

/// Apply information. This is called in CreateControls or by SetInfo;
/// SetInfo should be called before TransferDataToWindow takes place.
void wxTTSSpeechSettingsPanel::ApplyInfo(wxTTSSpeechSettingsInfo& info)
{
    wxArrayString engineIds;
    if (info.m_speech)
        engineIds = info.m_speech->GetEngineIds();

    m_ignoreEvents = true;

    m_speechEngineCtrl->Clear();
    m_speechEngineCtrl->Append(engineIds);

    if (engineIds.Index(info.m_engine) == wxNOT_FOUND && engineIds.GetCount() > 0)
        info.m_engine = engineIds[0];

    if (!info.m_engine.IsEmpty())
        m_speechEngineCtrl->SetStringSelection(info.m_engine);

    m_ignoreEvents = false;
}

/*
 * Should we show tooltips?
 */

bool wxTTSSpeechSettingsPanel::ShowToolTips()
{
    return GetShowToolTips();
}

/*
 * Get bitmap resources
 */

wxBitmap wxTTSSpeechSettingsPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxTTSSpeechSettingsPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxTTSSpeechSettingsPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxTTSSpeechSettingsPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxTTSSpeechSettingsPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxTTSSpeechSettingsPanel icon retrieval
}

/// Data transfer
bool wxTTSSpeechSettingsPanel::TransferDataToWindow()
{
    ApplyInfo(m_info);

    wxPanel::TransferDataToWindow();

    wxASSERT(m_info.m_speech != NULL);

    if (!m_info.m_speech)
        return false;

#ifdef __UNIX__
    if (m_info.m_speech->HasCapability(wxTTS_CAP_DATA_LOCATION))
    {
        wxString dataLocation = m_info.m_speech->GetDataLocation();
        if (dataLocation.IsEmpty())
        {
            if (!wxGetHomeDir().IsEmpty() && wxDirExists(wxGetHomeDir() + wxFILE_SEP_PATH + wxT("voice-data")))
                dataLocation = wxGetHomeDir() + wxFILE_SEP_PATH + wxT("voice-data");
            else if (wxDirExists(wxT("/usr/share/voice-data")))
                dataLocation = wxT("/usr/share/voice-data");

            if (!dataLocation.IsEmpty())
                m_info.m_speech->SetDataLocation(dataLocation);
        }
    }
#endif

    wxArrayString voices = m_info.m_speech->GetAvailableVoices();
    m_speechVoice->Clear();

    if (voices.GetCount() > 0)
        m_speechVoice->Append(voices);

    wxString v = m_info.m_speech->GetVoice();
    if (!v.IsEmpty())
    {
        if (m_speechVoice->FindString(v) != wxNOT_FOUND)
            m_speechVoice->SetStringSelection(v);
        else
        {
            wxString defaultVoice = m_info.m_speech->GetDefaultVoice();
            if (!defaultVoice.IsEmpty())
                v = defaultVoice;
            m_speechVoice->SetValue(v);
        }
    }

    wxArrayString variantChoices = m_info.m_speech->GetAvailableVoiceVariants();
    m_speechVoiceVariant->Clear();
    if (variantChoices.GetCount() > 0)
    {
        wxArrayString translatedVariants;
        size_t i;
        for (i = 0; i < variantChoices.GetCount(); i++)
        {
            translatedVariants.Add(wxGetTranslation(variantChoices[i]));
        }
        m_speechVoiceVariant->Append(translatedVariants);
        wxString voiceVariant = m_info.m_speech->GetVoiceVariant();
        int idx = variantChoices.Index(voiceVariant);
        if (idx != -1)
            m_speechVoiceVariant->SetSelection(idx);
    }

    //m_engineProgramLocation->SetValue(m_info.m_speech->GetProgramLocation());
    //m_engineDataFolder->SetValue(m_info.m_speech->GetDataLocation());

    wxString url(m_info.m_speech->GetPropertyString(wxTTS_PROP_ENGINE_WEBSITE));
    if (!url.IsEmpty())
    {
        m_urlCtrl->SetURL(url);
        m_urlCtrl->Show(true);
    }
    else
        m_urlCtrl->Show(false);

    m_descriptionCtrl->SetValue(m_info.m_speech->GetDescription());

    return true;
}

bool wxTTSSpeechSettingsPanel::TransferDataFromWindow()
{
    wxPanel::TransferDataFromWindow();

    wxASSERT(m_info.m_speech != NULL);

    if (!m_info.m_speech)
        return false;

    if (m_speechVoiceVariant->GetSelection() != -1)
    {
        wxArrayString variantChoices = m_info.m_speech->GetAvailableVoiceVariants();
        int idx = m_speechVoiceVariant->GetSelection();
        if (idx != -1 && ((size_t) idx < variantChoices.GetCount()))
        {
            wxString s = variantChoices[idx];
            m_info.m_speech->SetVoiceVariant(s);
            m_info.m_voiceVariant = s;
        }
    }
    else
    {
        m_info.m_speech->SetVoiceVariant(wxEmptyString);
        m_info.m_voiceVariant = wxEmptyString;
    }
    
    //m_info.m_speech->SetProgramLocation(m_engineProgramLocation->GetValue());
    //m_info.m_speech->SetDataLocation(m_engineDataFolder->GetValue());
    m_info.m_speech->SetVoice(m_speechVoice->GetValue());
    m_info.m_voice = m_speechVoice->GetValue();

    // Repeats what was done above, only without permitting translations, so omit
#if 0
    if (m_speechVoiceVariant->GetSelection() != wxNOT_FOUND)
        m_info.m_speech->SetVoiceVariant(m_speechVoiceVariant->GetValue());
    else
        m_info.m_speech->SetVoiceVariant(wxEmptyString);
#endif
    m_info.m_speech->SetSpeed(m_info.m_speed, wxTTS_PERCENT);
    m_info.m_speech->SetVolume(m_info.m_volume, wxTTS_PERCENT);
    m_info.m_speech->SetPitch(m_info.m_pitch, wxTTS_PERCENT);
    
    return true;
}

#if 0
/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_PROGRAM_LOCATION
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEngineProgramLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_PROGRAM_LOCATION));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_PROGRAM_LOCATION
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesBrowseEngineProgramLocationUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_PROGRAM_LOCATION));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_DATA_FOLDER
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEngineDataFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_DATA_LOCATION));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesBrowseEspeakDataFolderUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_DATA_LOCATION));
}
#endif

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_VOICE_VARIANT
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEspeakVoiceVariantUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_VOICE_VARIATIONS));
}

#if 0

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesBrowseEngineProgramLocationClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!m_info.m_speech)
        return;

    wxTextCtrl* textCtrl = m_engineProgramLocation;
    
    wxString msg = _("Choose a command");
    wxWindow* parent = wxGetTopLevelParent(this);
    wxString filename(textCtrl->GetValue());

    wxString file(wxFileNameFromPath(filename));
    wxString path(wxPathOnly(filename));
    wxString wildcard(wxT("*.*"));

    wxFileDialog fileDlg(parent, msg, path, file, wildcard);
    if (fileDlg.ShowModal() == wxID_OK)
    {
        path = fileDlg.GetPath();

        textCtrl->SetValue(path);

        wxString oldDataLocation = m_info.m_speech->GetDataLocation();

        m_info.m_speech->SetProgramLocation(path);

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
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesBrowseEspeakDataFolderClick( wxCommandEvent& WXUNUSED(event) )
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
            wxArrayString voices = m_info.m_speech->GetAvailableVoices();
            wxString sel(m_speechVoice->GetValue());

            m_speechVoice->Clear();
            m_speechVoice->Append(voices);

            m_speechVoice->SetValue(sel);
        }
    }
}
#endif

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_TEST_SPEECH
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesTestSpeechClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
   
    if (m_info.m_speech)
    {
        bool noSub = false;
        if (m_info.m_speech->HasProperty(wxTTS_PROP_NO_SUBSTITUTIONS))
            noSub = m_info.m_speech->GetPropertyBool(wxTTS_PROP_NO_SUBSTITUTIONS);

        m_info.m_speech->SetProperty(wxTTS_PROP_NO_SUBSTITUTIONS, false);

        if (!m_info.m_speech->Speak(m_speechTestText->GetValue()))
            m_info.m_speech->ShowError(this, _("Could not start speech synthesis."));

        m_info.m_speech->SetProperty(wxTTS_PROP_NO_SUBSTITUTIONS, noSub);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_EDIT_PRONUNCIATIONS
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEditPronunciationsClick( wxCommandEvent& WXUNUSED(event) )
{
    wxASSERT(m_info.m_speech->GetTransformer() != NULL);
    if (!m_info.m_speech->GetTransformer())
        return;
    TransferDataFromWindow();

    // TODO: how to pass HTML description
    wxTTSCustomPronunciationDialog dialog;
    dialog.SetSpeech(m_info.m_speech);
    dialog.Create(m_info.m_speech->GetTransformer(), wxGetTopLevelParent(this));
    dialog.ShowModal();

    // wxGetApp().SavePronunciationTable();
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_RESET_SPEECH_SETTINGS
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesResetSpeechSettingsClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    if (m_info.m_speech)
    {
        m_info.m_speech->SetVoice(m_info.m_speech->GetDefaultVoice());
        m_info.m_speech->SetVoiceVariant(m_info.m_speech->GetDefaultVoiceVariant());
        m_info.m_testText = wxT("Testing the text to speech settings.");
        m_info.m_speed = m_info.m_speech->GetDefaultSpeed(wxTTS_PERCENT);
        m_info.m_volume = m_info.m_speech->GetDefaultVolume(wxTTS_PERCENT);
        m_info.m_pitch = m_info.m_speech->GetDefaultPitch(wxTTS_PERCENT);
    }

    TransferDataToWindow();
}

/*
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_APPLICATION_PREFERENCES_ENGINE
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEngineSelected( wxCommandEvent& event )
{
    if (m_ignoreEvents)
        return;
        
    TransferDataFromWindow();

    m_ignoreEvents = true;
    
    if (m_info.m_speech)
    {
        wxString oldEngine = m_info.m_speech->GetEngine();

        if (m_info.m_speech->SetEngine(event.GetString()))
        {
            m_info.m_engine = event.GetString();
        }
        else
        {
            m_speechEngineCtrl->SetStringSelection(oldEngine);
        }
    }
    
    TransferDataToWindow();

    m_ignoreEvents = false;    
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_VOICE
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEspeakVoiceUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_VOICE));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_SPEED
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechSpeedUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_SPEED));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_VOLUME
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechVolumeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_VOLUME));
}

/*
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ESPEAK_PITCH
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesSpeechPitchUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_PITCH));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_ENGINE_PROPERTIES
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEnginePropertiesClick( wxCommandEvent& event )
{
    if (m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_EDIT_PROPERTIES))
    {
        TransferDataFromWindow();
        if (m_info.m_speech->EditProperties(wxGetTopLevelParent(this), m_info))
        {
            TransferDataToWindow();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ENGINE_PROPERTIES
 */

void wxTTSSpeechSettingsPanel::OnApplicationPreferencesEnginePropertiesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_info.m_speech && m_info.m_speech->HasCapability(wxTTS_CAP_EDIT_PROPERTIES) && !m_info.m_speech->IsSpeaking());
}

