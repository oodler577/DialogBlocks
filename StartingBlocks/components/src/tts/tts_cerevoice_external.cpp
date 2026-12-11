/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice_external.cpp
// Purpose:     A wxWidgets wrapper around CereVoice using the external
//              command.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-09-22
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

#include "wx/filename.h"
#include "wx/txtstrm.h"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "wx/dir.h"
#include "wx/log.h"

#include "tts/tts_cerevoice_external.h"
#include "tts/tts_programlocationdialog.h"

/*
 * wxTTSCereVoiceExternalHandler implementation
 */

IMPLEMENT_DYNAMIC_CLASS( wxTTSCereVoiceExternalHandler, wxTTSCereVoiceHandlerBase )

wxTTSCereVoiceExternalHandler::wxTTSCereVoiceExternalHandler(const wxString& id, const wxString& displayName):
    wxTTSCereVoiceHandlerBase(id, displayName)
{
    Init();
}

wxTTSCereVoiceExternalHandler::~wxTTSCereVoiceExternalHandler()
{
}

// Member initialisation
void wxTTSCereVoiceExternalHandler::Init()
{
    // Initialize generic properties

    SetProgramLocation(wxT("cerevoice"));
    SetVoice(wxT("")); // ?? No concept of default voice since can install any voice
    SetSpeed(GetDefaultSpeed());
    SetVolume(GetDefaultVolume());
    SetPitch(GetDefaultPitch());
    SetVoiceVariant(wxT("None"));

    SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);
    SetProperty(wxTTS_PROP_NO_SUBSTITUTIONS, true);
    SetProperty(wxTTS_PROP_SIMPLIFY_PUNCTUATION, false);
    SetProperty(wxTTS_PROP_TEXT_ENCODING, wxString(wxT("utf-8")));
    SetProperty(wxTTS_PROP_ENGINE_WEBSITE, wxString(wxT("http://www.cereproc.com")));
    SetProperty(wxTTS_PROP_PRIORITY, 0);

    if (!sm_globalData)
    {
        sm_globalData = new wxTTSCereVoiceGlobalData;

        if (!GetConfigFilename().IsEmpty() && wxFileExists(GetConfigFilename()))
        {
            sm_globalData->LoadCereVoiceConfiguration(GetConfigFilename());
        }
    }
    
    sm_globalData->IncUsageCount();

    wxString descr(_("CereVoice provides high-quality, natural speech. This engine uses an external program provided in the SDK."));
    descr << wxT(" ");
    descr << _("Click Properties to manage voices and licences; if you have SAPI or Apple Speech Manager voices installed, these will be used. On Linux, you can use voices copied from another platform.");
    wxString capabilities(DescribeCapabilities());
    if (!capabilities.IsEmpty())
    {
        descr << wxT("\n\n");
        descr << _("Capabilities") << wxT(": ") << capabilities;
    }
    SetDescription(descr);
}

// Initialize the engine. Can call multiple times.
bool wxTTSCereVoiceExternalHandler::Initialize()
{
    return true;
}

// Clean up the engine. Can call multiple times.
bool wxTTSCereVoiceExternalHandler::Uninitialize()
{
    return true;
}

// Speak the text
bool wxTTSCereVoiceExternalHandler::Speak(const wxString& text, int options)
{
    return DoSpeak(text, false, options);
}

// Speak the file
bool wxTTSCereVoiceExternalHandler::SpeakFile(const wxString& filename, int options, const wxString& waveFilename)
{
    return DoSpeak(filename, true, options, waveFilename);
}

// Speak the text or file
bool wxTTSCereVoiceExternalHandler::DoSpeak(const wxString& textOrFilename, bool isFilename, int options, const wxString& waveFilename)
{
    // Avoid dangerous reentrancy
    if (IsStopping())
        return false;

    if (IsSpeaking())
    {
        Stop();
    }

    DeleteTempFile();

    SetOptions(options);

    if (HasCapability(wxTTS_CAP_PROGRAM_LOCATION) && GetProgramLocation().IsEmpty())
    {
        SetErrorCode(wxTTS_ERROR_PROGRAM_LOCATION_NOT_FOUND);
        return false;
    }

    if (!m_tempLicenceFile.IsEmpty() && wxFileExists(m_tempLicenceFile))
    {
        wxRemoveFile(m_tempLicenceFile);
        m_tempLicenceFile = wxEmptyString;
    }

    wxString voice = GetVoice();
    wxString voiceFile;
    wxTTSCereVoiceVoiceData* voiceData = GetGlobalData()->FindVoice(voice);
    if (!voiceData)
    {
        SetErrorCode(wxTTS_ERROR_UNKNOWN_VOICE);
        return false;
    }
    else
    {
        m_tempLicenceFile = wxFileName::GetTempDir() + wxFILE_SEP_PATH + wxT("cerevoicelicence.txt");

        wxFileOutputStream stream(m_tempLicenceFile);
        wxTextOutputStream textStream(stream);
        textStream << voiceData->m_licence;

        voiceFile = voiceData->m_location;
    }

    if (voiceFile.IsEmpty() || !wxFileExists(voiceFile))
    {
        SetErrorCode(wxTTS_ERROR_VOICE_ERROR);
        return false;
    }

    m_errorCode = 0;
    m_pid = 0;

    // Get the flags - and always simplify punctuation
    int mandatoryOptions = 0;

    int transformationFlags = CreateTransformerOptions(mandatoryOptions);
    
    wxString cmd = wxT("\"") + GetProgramLocation() + wxT("\"");

    wxString inputFormat = GetPropertyString(wxTTS_PROP_INPUT_FORMAT);
    if (inputFormat == wxTTS_PROP_INPUT_FORMAT_HTML)
    {
        transformationFlags |= (wxTTS_TRANSFORM_HTML_TO_SSML|wxTTS_TRANSFORM_SPEAK_ORDERED_LIST);
    }
    else if (inputFormat == wxTTS_PROP_INPUT_FORMAT_SSML || inputFormat == wxTTS_PROP_INPUT_FORMAT_NATIVE)
    {
        transformationFlags |= wxTTS_TRANSFORM_PASS_RAW_TEXT;
    }
    else
    {
        transformationFlags |= wxTTS_TRANSFORM_TEXT_TO_SSML;
    }

    if (!m_tempInputFile.IsEmpty() && wxFileExists(m_tempInputFile))
    {
        wxRemoveFile(m_tempInputFile);
        m_tempInputFile = wxEmptyString;
    }

    wxString inputFilename;
    if (isFilename)
    {
        // First do some substitutions, if we have a transformer.
        inputFilename = DoTransformation(textOrFilename, transformationFlags);
    }
    else
    {
        wxString text(textOrFilename);
        if (GetTransformer())
            GetTransformer()->TransformString(GetTextToSpeechObject(), textOrFilename, text, transformationFlags);

        m_tempInputFile = wxFileName::GetTempDir() + wxFILE_SEP_PATH + wxT("cerevoiceinput.xml");

        inputFilename = m_tempInputFile;
        wxFileOutputStream stream(m_tempInputFile);
        wxTextOutputStream textStream(stream);
        textStream << text;
    }

    if (!wxFileExists(inputFilename))
    {
        SetErrorCode(wxTTS_ERROR_FILE_NOT_FOUND);
        return false;
    }

    if (!waveFilename.IsEmpty())
        cmd << wxT(" -o \"") << waveFilename << wxT("\"");

    cmd << wxT(" \"") << voiceFile << wxT("\"");
    cmd << wxT(" \"") << m_tempLicenceFile << wxT("\"");
    cmd << wxT(" \"") << inputFilename << wxT("\"");

    return Launch(cmd, options);
}

// Does this handler have the specified capability?
bool wxTTSCereVoiceExternalHandler::HasCapability(wxTTSCapability capability) const
{
    if (capability == wxTTS_CAP_PROGRAM_LOCATION)
        return true;
    if (capability == wxTTS_CAP_DATA_LOCATION)
        return false;
    if (capability == wxTTS_CAP_WRITE_WAVE_FILE)
        return true;
    if (capability == wxTTS_CAP_SPEAK_HTML)
        return true;
    if (capability == wxTTS_CAP_TEXT)
        return true;
    if (capability == wxTTS_CAP_VOICE_VARIATIONS)
        return false;
    if (capability == wxTTS_CAP_VOICE)
        return true;
    if (capability == wxTTS_CAP_PITCH)
        return true;
    if (capability == wxTTS_CAP_SPEED)
        return true;
    if (capability == wxTTS_CAP_VOLUME)
        return true;
    if (capability == wxTTS_CAP_SSML)
        return true;
    if (capability == wxTTS_CAP_EDIT_PROPERTIES)
        return true;

    // Tags and attributes
    if (capability == wxTTS_CAP_EMOTION_TAG)
        return true;
    if (capability == wxTTS_CAP_GESTURE_TAG)
        return true;
    if (capability == wxTTS_CAP_AUDIO_TAG)
        return true;
    if (capability == wxTTS_CAP_VARIANT_TAG)
        return true;
    if (capability == wxTTS_CAP_LEX_TAG)
        return true;

    return false;
}
