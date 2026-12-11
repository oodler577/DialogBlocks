/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice.cpp
// Purpose:     A wrapper around the CereVoice SDK
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-20
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

#include "wx/arrimpl.cpp"
#include "wx/filename.h"
#include "wx/textfile.h"
#include "wx/txtstrm.h"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "wx/dir.h"
#include "wx/log.h"

#include "datautils/datautils.h"
#include "tts/tts_cerevoice.h"

#if wxUSE_CEREVOICE_SDK

#ifdef __WXMSW__
#include "wx/msw/registry.h"
#endif

#include "tts/tts_cerevoicepropertiesdialog.h"
#include "variantutils/variantutils.h"

extern "C" {
#include "cerevoice_eng.h"
#include "cerevoice_aud.h"
}

/* Callback function

   The callback function is fired for every phrase returned by the
   synthesiser.  This simple callback cues the audio buffer in the
   player object.

   To track the changes in status, we pass a pointer to a user data
   structure containing the audio player and the last audio buffer.
*/

extern "C" void wxCereVoiceCallback(CPRC_abuf * abuf, void * userdata) {
    /* Transcription buffer, holds information on phone timings, 
       markers etc.
     */
    const CPRC_abuf_trans * trans;
    CPRC_sc_audio * buf = NULL;
    const char * name;
    float start, end;
    wxTTSCereVoiceHandler* data = (wxTTSCereVoiceHandler *) userdata;
    int wav_mk;
    int wav_done;

    if (!data->GetThread())
        return;

#if wxTTS_USE_THREADED_CEREVOICE
    if (data->GetThread() && !data->GetThread()->m_started)
    {
        data->GetThread()->OnStarted();
        data->GetThread()->m_started = true;
    }
#endif

    /* Used for processing when a min/max phone range has been set */
    wav_mk = CPRC_abuf_wav_mk(abuf);
    wav_done = CPRC_abuf_wav_done(abuf);
    // printf("INFO: wav_mk %i, wav_done %i\n", wav_mk, wav_done);
    if (wav_mk < 0) wav_mk = 0;
    if (wav_done < 0) wav_done = 0;
    
    // Workaround from Chris Pidcock of CereProc, for speech engine bug
    // affecting audio files.
    // Also, the input has to be linear PCM wave files, match the sample rate of the voice, and be a single channel. 
    int wav_sz = CPRC_abuf_wav_sz(abuf);
    if (!wav_done && !wav_mk)
        wav_done = wav_sz;

#if wxTTS_USE_THREADED_CEREVOICE
    int i;
    wxTTSTranscriptionElements elements;
    float previousTime = 0.0;

    /* Process the transcription buffer items and print information. */
    for (i = 0; i < CPRC_abuf_trans_sz(abuf); i++)
    {
        trans = CPRC_abuf_get_trans(abuf, i);
        start = CPRC_abuf_trans_start(trans);
        end = CPRC_abuf_trans_end(trans);
        name = CPRC_abuf_trans_name(trans);

        wxTTSTranscriptionElement element;
        element.SetStartTime(start);
        element.SetEndTime(end);
        element.SetTimeSinceLastEvent(start - previousTime);
        element.HasTime(true);

        previousTime = start;

        if (name)
            element.m_name = wxString::FromAscii(name);

        if (CPRC_abuf_trans_type(trans) == CPRC_ABUF_TRANS_PHONE)
        {
            element.SetType(wxTTSTranscriptionElement::Type_Phone);
        } else if (CPRC_abuf_trans_type(trans) == CPRC_ABUF_TRANS_WORD)
        {
            element.SetType(wxTTSTranscriptionElement::Type_Word);
        } else if (CPRC_abuf_trans_type(trans) == CPRC_ABUF_TRANS_MARK)
        {
            element.SetType(wxTTSTranscriptionElement::Type_Mark);
        } else if (CPRC_abuf_trans_type(trans) == CPRC_ABUF_TRANS_ERROR)
        {
            element.SetType(wxTTSTranscriptionElement::Type_Error);            
        }

        if (element.GetType() != wxTTSTranscriptionElement::Type_None)
        {
            elements.Add(element);
        }
    }

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
    wxCereVoiceEvent cereVoiceEvent;
    cereVoiceEvent.SetElements(elements);
    cereVoiceEvent.SetBuf(CPRC_sc_audio_short(CPRC_abuf_wav_data(abuf)+wav_mk, wav_done - wav_mk));

    {
        wxMutexLocker locker(data->GetThread()->m_audioMutex);
        data->GetThread()->GetAudioQueue().Add(cereVoiceEvent);
    }
#else
    if (elements.GetCount() > 0 && data->GetThread())
    {
        data->GetThread()->OnTranscription(elements);
    }
#endif
    // wxTTS_USE_THREADED_CEREVOICE_SYNC

#endif

    // TODO: to implement synchronisation, instead of playing immediately,
    // we queue up the audio buffer and events, and have another thread
    // that goes through the queue, plays the buffer fragment, and sleeps
    // for the milliseconds between events before emitting the sync callback
    // for the event.
    // Then when event is empty, finish that thread.

#if 0
    // TESTING
    int samplesSent = 0;
    double duration = 0.0;
    if (data->GetPlayer())
    {
        samplesSent = CPRC_sc_player_samples_sent(data->GetPlayer());
        duration = CPRC_sc_player_stream_duration(data->GetPlayer());
    }
#endif

#if !wxTTS_USE_THREADED_CEREVOICE_SYNC
    if (data->GetPlayer())
    {
        /* Use the CereVoice Audio API to play the audio that has been
        returned, the audio is converted to a buffer and cued for
        playback.
        */
        buf = CPRC_sc_audio_short_disposable(CPRC_abuf_wav_data(abuf)+wav_mk, wav_done - wav_mk);
        CPRC_sc_audio_cue(data->GetPlayer(), buf);
    }

#if wxTTS_USE_THREADED_CEREVOICE
    // Wait for sound to catch up
    while (data->GetPlayer() && CPRC_sc_audio_busy(data->GetPlayer()) && data->GetThreadFlag() != wxTTS_PAUSE
           && data->GetThreadFlag() != wxTTS_ABORT)
    {
        //data->GetThread()->Sleep(50);
        CPRC_sc_sleep_msecs(50);
    }
    
    bool wasPaused = (data->GetThreadFlag() == wxTTS_PAUSE);
    if (wasPaused)
    {
        if (data->GetPlayer() && !CPRC_sc_audio_paused(data->GetPlayer()))
            CPRC_sc_audio_pauseon(data->GetPlayer());
        data->GetThread()->OnPaused();
    }

    while (data->GetThreadFlag() == wxTTS_PAUSE)
    {
        //data->GetThread()->Sleep(50);
        CPRC_sc_sleep_msecs(50);
    }

    if (wasPaused && data->GetThread())
        data->GetThread()->OnResumed();

    if (data->GetPlayer() && CPRC_sc_audio_paused(data->GetPlayer()))
        CPRC_sc_audio_pauseoff(data->GetPlayer());

    if (data->GetThreadFlag() == wxTTS_ABORT)
    {
        if (data->GetPlayer())
            CPRC_sc_audio_stop(data->GetPlayer());
        CPRCEN_engine_channel_reset(data->GetCereVoiceEngine(), data->GetChannel());
        if (data->GetThread())
            data->GetThread()->OnUserAborted();
    }
#endif
#endif
    // !wxTTS_USE_THREADED_CEREVOICE_SYNC
}

/*
 * wxTTSCereVoiceHandler implementation
 */

IMPLEMENT_CLASS(wxTTSCereVoiceHandler, wxTTSCereVoiceHandlerBase)

#if wxTTS_USE_THREADED_CEREVOICE
BEGIN_EVENT_TABLE(wxTTSCereVoiceHandler, wxTTSCereVoiceHandlerBase)
    // events from the process
    EVT_TTS_STARTED(wxID_ANY, wxTTSCereVoiceHandler::OnStarted)
    EVT_TTS_PAUSED(wxID_ANY, wxTTSCereVoiceHandler::OnPaused)
    EVT_TTS_RESUMED(wxID_ANY, wxTTSCereVoiceHandler::OnResumed)
    EVT_TTS_COMPLETED(wxID_ANY, wxTTSCereVoiceHandler::OnCompleted)
    EVT_TTS_ABORTED(wxID_ANY, wxTTSCereVoiceHandler::OnAborted)
    EVT_TTS_USER_ABORTED(wxID_ANY, wxTTSCereVoiceHandler::OnUserAborted)
    EVT_TTS_TRANSCRIPTION(wxID_ANY, wxTTSCereVoiceHandler::OnTranscription)
END_EVENT_TABLE()
#endif

wxTTSCereVoiceHandler::wxTTSCereVoiceHandler(): wxTTSCereVoiceHandlerBase(wxT("CereVoice"), wxT("CereVoice"))
{
    Init();
}

wxTTSCereVoiceHandler::~wxTTSCereVoiceHandler()
{
    ClearSSMLData();
}

// Member initialisation
void wxTTSCereVoiceHandler::Init()
{
    // Initialize generic properties
    m_channel = NULL;
    m_ssmlData = NULL;
    m_ssmlDataSize = 0;
    m_engine = NULL;
    m_player = NULL;
    m_pauseCount = 0;

#if wxTTS_USE_THREADED_CEREVOICE
    m_threadExists = false;
    m_threadFlag = wxTTS_NONE;
    m_thread = NULL;
#endif

    if (!sm_globalData)
    {
        sm_globalData = new wxTTSCereVoiceGlobalData;

        if (!GetConfigFilename().IsEmpty() && wxFileExists(GetConfigFilename()))
        {
            sm_globalData->LoadCereVoiceConfiguration(GetConfigFilename());
        }
    }
    
    sm_globalData->IncUsageCount();

    SetSpeed(GetDefaultSpeed());
    SetVolume(GetDefaultVolume());
    SetPitch(GetDefaultPitch());
    SetVoiceVariant(wxT("None"));

    SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);
    SetProperty(wxTTS_PROP_NO_SUBSTITUTIONS, false);
    SetProperty(wxTTS_PROP_SIMPLIFY_PUNCTUATION, false);
    SetProperty(wxTTS_PROP_TEXT_ENCODING, wxString(wxT("utf-8")));
    SetProperty(wxTTS_PROP_ENGINE_WEBSITE, wxString(wxT("http://www.cereproc.com")));
    SetProperty(wxTTS_PROP_PRIORITY, 0);

    wxString descr(_("CereVoice provides high-quality, natural speech. This engine uses the CereVoice SDK."));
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
bool wxTTSCereVoiceHandler::Initialize()
{
    // Only called on demand, when the engine is selected.
    return true;
}

// Clean up the engine. Can call multiple times.
bool wxTTSCereVoiceHandler::Uninitialize()
{
    // Always called before deleting the object.
    CloseChannel();
    ClearPlayer();
    ClearEngine();

    return true;
}

// Close the current channel
void wxTTSCereVoiceHandler::CloseChannel()
{
    if (sm_globalData && GetCereVoiceEngine() && m_channel)
        CPRCEN_engine_channel_close(GetCereVoiceEngine(), m_channel);
    m_channel = NULL;
}

// Clear the SSML data
void wxTTSCereVoiceHandler::ClearSSMLData()
{
    if (m_ssmlData)
    {
        delete[] m_ssmlData;
        m_ssmlData = NULL;
        m_ssmlDataSize = 0;
    }
}

/// Clear the player
void wxTTSCereVoiceHandler::ClearPlayer()
{
    if (m_player)
    {
        CPRC_sc_player_delete(m_player);
        m_player = NULL;
    }
}

/// Clear the engine
void wxTTSCereVoiceHandler::ClearEngine()
{
    if (m_engine)
    {
        CPRCEN_engine_delete(m_engine);
        m_engine = NULL;
    }
}

// Speak the text
bool wxTTSCereVoiceHandler::Speak(const wxString& text, int options)
{
    return DoSpeak(text, false, options);
}

// Speak the file
bool wxTTSCereVoiceHandler::SpeakFile(const wxString& filename, int options, const wxString& waveFilename)
{
    return DoSpeak(filename, true, options, waveFilename);
}

// Speak the text or file
bool wxTTSCereVoiceHandler::DoSpeak(const wxString& textOrFilename, bool isFilename, int options, const wxString& waveFilename)
{
    EnsureDataLoaded();

    if (IsSpeaking())
    {
        Stop();
    }

    if (IsSpeaking())
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_ALREADY_SPEAKING);
        return false;
    }

    m_pauseCount = 0;

    ClearSSMLData();
    ClearPlayer();

    // Substitute <!-- SPEECH START --> and <!-- SPEECH END -->
    // with global voice, pitch, rate settings so we can change them
    // even when using an existing SSML file. So far, this is the only
    // handler that needs this; others can set the voice etc. via parameters.
    int transformationFlags = wxTTS_TRANSFORM_GLOBAL_CHARACTERISTICS_SUBST;
    wxString inputFormat = GetPropertyString(wxTTS_PROP_INPUT_FORMAT);
    if (inputFormat == wxTTS_PROP_INPUT_FORMAT_HTML)
        transformationFlags |= wxTTS_TRANSFORM_HTML_TO_SSML;

    if (isFilename)
    {
        wxString filename = DoTransformation(textOrFilename, transformationFlags);

        if (!wxFileExists(filename))
        {
            GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_FILE_NOT_FOUND);
            return false;
        }

        wxFile file;
        if (!file.Open(filename))
        {
            GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_FILE_NOT_FOUND);
            return false;
        }

        m_ssmlDataSize = file.Length();
        m_ssmlData = new char[m_ssmlDataSize+1];
        file.Read(m_ssmlData, m_ssmlDataSize);
        m_ssmlData[m_ssmlDataSize] = 0;
    }
    else
    {
        wxString text(textOrFilename);
        if (GetTransformer())
            GetTransformer()->TransformString(GetTextToSpeechObject(), textOrFilename, text, transformationFlags);

        wxCharBuffer buf = text.mb_str(wxConvUTF8);
        m_ssmlDataSize = strlen(buf.data());
        m_ssmlData = new char[m_ssmlDataSize+1];
        memcpy(m_ssmlData, buf.data(), m_ssmlDataSize);
        m_ssmlData[m_ssmlDataSize] = 0;
    }

    SetOptions(options);

#if wxTTS_USE_THREADED_CEREVOICE
    m_threadFlag = wxTTS_CONTINUE;
#endif

    // TODO: transformation

    wxString voice = GetVoice();

    if (voice.IsEmpty())
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_UNKNOWN_VOICE);
        return false;
    }

    wxTTSCereVoiceVoiceData* voiceData = GetGlobalData()->FindVoice(voice);
    if (!voiceData)
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_UNKNOWN_VOICE);
        return false;
    }

    if (!m_engine)
        m_engine = CPRCEN_engine_new();

    // Use name in voice data in case we later choose to select the voice using
    // different criteria above, e.g. use en_GB or female.
    if (!IsVoiceLoaded(voiceData->m_name))
    {
        wxString err;
        if (!LoadData(voiceData, GetCereVoiceEngine(), & err))
        {
            GetTextToSpeechObject()->SetCustomErrorMessage(err);
            GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_VOICE_ERROR);
            return false;
        }

        AddVoiceLoaded(voiceData->m_name);
    }

    wxString lexiconFilename = GetPropertyString(wxTTS_PROP_LEXICON);
    wxString abbreviationsFilename = GetPropertyString(wxTTS_PROP_ABBREVIATIONS);

    // Load all voices for now, in case of need.
    size_t i;
    for (i = 0; i < GetGlobalData()->GetVoices().GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* data = GetGlobalData()->GetVoices()[i];
        if (!IsVoiceLoaded(data->m_name))
        {
            wxString err;
            if (!LoadData(data, GetCereVoiceEngine(), & err))
            {
                GetTextToSpeechObject()->SetCustomErrorMessage(err);
                GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_VOICE_ERROR);
                return false;
            }

            AddVoiceLoaded(data->m_name);
        }

        if (!lexiconFilename.IsEmpty())
        {
            bool lexiconSuccess = LoadLexicon(lexiconFilename, data);
            if (!lexiconSuccess)
            {
            }
        }

        if (!abbreviationsFilename.IsEmpty())
        {
            bool abbrevSuccess = LoadAbbreviations(abbreviationsFilename, data);
            if (!abbrevSuccess)
            {
            }
        }
    }

    m_channel = CPRCEN_engine_open_channel(GetCereVoiceEngine(),
						 "",
						 "",
						 voiceData->m_name.mb_str(), 
						 "");

    if (m_channel == 0)
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
        return false;
    }

    if (!waveFilename.IsEmpty())
    {
	    m_player = NULL;
        static char wavFilenameBuf[1024];
        strcpy(wavFilenameBuf, waveFilename.mb_str(wxConvUTF8));
        CPRCEN_engine_channel_to_file(GetCereVoiceEngine(), m_channel, wavFilenameBuf, CPRCEN_RIFF);
    }
    else
    {
        m_player = CPRC_sc_player_new(voiceData->m_sampleRate);
        if (!m_player)
        {
            GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
            return false;
        }
    }

#if 0
    int res = CPRCEN_engine_set_callback(GetCereVoiceEngine(), m_channel, (void*) this, wxCereVoiceCallback);
    if (res == 0)
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_UNSPECIFIED);
        return false;
    }
#endif

#if wxTTS_USE_THREADED_CEREVOICE
    m_threadExists = true;
    m_thread = new wxTTSCereVoiceThread(this, wxID_ANY, & m_threadFlag);

    wxThreadError ret = m_thread->Create(wxCEREVOICE_THREAD_STACK_SIZE);
    
    if (ret != wxTHREAD_NO_ERROR)
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
        return false;
    }

    if ((ret = m_thread->Run()) != wxTHREAD_NO_ERROR)
    {
        GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
        return false;
    }
#else
    // Non-multithreaded
    CPRCEN_engine_channel_speak(GetCereVoiceEngine(), m_channel, m_ssmlData, m_ssmlDataSize, 0);

    // Flush
    CPRCEN_engine_channel_speak(GetCereVoiceEngine(), m_channel, "", 0, 1);
#endif

    return true;
}

// Is it speaking?
bool wxTTSCereVoiceHandler::IsSpeaking() const
{
#if wxTTS_USE_THREADED_CEREVOICE
    return m_threadExists;
#else
    // TODO: what if it's creating speech output but not yet playing?
    // TODO: doesn't cater for when outputting to a file.
    // Probably need to use threads for that; this function can't be called
    // in non-threaded mode because the program will have stalled.
    if (m_player && CPRC_sc_audio_busy(m_player))
        return true;
    return false;
#endif
}

// Stop speaking
bool wxTTSCereVoiceHandler::Stop()
{
#if wxTTS_USE_THREADED_CEREVOICE
    if (IsPaused())
        Resume();

    m_pauseCount = 0;

    if (!m_threadExists)
        return false;

    m_threadFlag = wxTTS_ABORT;
    while (m_threadExists)
    {
        wxSafeYield();
    }
    return true;
#else
    if (m_channel > 0 && GetCereVoiceEngine())
    {
        if (m_player)
            CPRC_sc_audio_stop(m_player);
        CPRCEN_engine_channel_reset(GetCereVoiceEngine(),
				    m_channel);
        m_channel = 0;
        m_pauseCount = 0;
    }
#endif

    return true;
}

// Is it paused?
bool wxTTSCereVoiceHandler::IsPaused() const
{
    return m_pauseCount > 0;
}

// Pause
bool wxTTSCereVoiceHandler::Pause()
{
#if wxTTS_USE_THREADED_CEREVOICE
    // TODO: set a flag and wait a short time, return false if still
    // not paused.
    if (!m_threadExists || m_pauseCount > 0)
        return false;

    m_pauseCount ++;
    m_threadFlag = wxTTS_PAUSE;
    //wxYield();

    return true;
#else
    if (IsSpeaking())
    {
        if (m_player)
        {
            m_pauseCount ++;

            if (m_pauseCount == 1)
            {
                CPRC_sc_audio_pauseon(m_player);
            }
        
            return true;
        }
        else
            return false;
    }
    else
        return false;
#endif
}

// Resume
bool wxTTSCereVoiceHandler::Resume()
{
#if wxTTS_USE_THREADED_CEREVOICE
    // TODO: set a flag and wait a short time, return false if still
    // not resumed.
    if (!m_threadExists || m_pauseCount == 0)
        return false;

    m_pauseCount = 0;
    m_threadFlag = wxTTS_CONTINUE;
    //wxYield();

    return true;
#else
    if (IsPaused())
    {
        if (m_player && m_pauseCount > 0)
        {
            m_pauseCount = 0;
            CPRC_sc_audio_pauseoff(m_player);
        }
        return true;
    }
    else
        return false;
#endif
}

// Does this handler have the specified capability?
bool wxTTSCereVoiceHandler::HasCapability(wxTTSCapability capability) const
{
    if (capability == wxTTS_CAP_WRITE_WAVE_FILE)
        return true;
    if (capability == wxTTS_CAP_VOICE)
        return true;

    if (capability == wxTTS_CAP_PITCH)
        return true;
    if (capability == wxTTS_CAP_SPEED)
        return true;
    if (capability == wxTTS_CAP_VOLUME)
        return true;

    if (capability == wxTTS_CAP_SPEAK_HTML)
        return true;
    if (capability == wxTTS_CAP_TEXT)
        return true;
    if (capability == wxTTS_CAP_VOICE_VARIATIONS)
        return true;
    if (capability == wxTTS_CAP_PAUSE)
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

#if wxTTS_USE_THREADED_CEREVOICE
    if (capability == wxTTS_CAP_NOTIFICATION_EVENTS)
        return true;
    if (capability == wxTTS_CAP_TRANSCRIPTION_EVENTS)
        return true;
#endif

    return false;
}

// Clear the voices listed as having been loaded
void wxTTSCereVoiceHandler::ClearVoices()
{
    if (!m_engine)
        return;

    size_t i;
    for (i = 0; i < m_loadedVoices.GetCount(); i++)
    {
        int cereVoiceIdx = wxTTSCereVoiceHandler::FindVoice(m_engine, m_loadedVoices[i]);

        if (cereVoiceIdx != -1)
            CPRCEN_engine_unload_voice(m_engine, cereVoiceIdx);
    }
    m_loadedVoices.Clear();
}

#if wxTTS_USE_THREADED_CEREVOICE
void wxTTSCereVoiceHandler::OnStarted(wxTTSEvent& event)
{
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnCompleted(wxTTSEvent& event)
{
    m_threadExists = false;
    m_thread = NULL;
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnPaused(wxTTSEvent& event)
{
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnResumed(wxTTSEvent& event)
{
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnAborted(wxTTSEvent& event)
{
    m_threadExists = false;
    m_thread = NULL;
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnUserAborted(wxTTSEvent& event)
{
    m_threadExists = false;
    m_thread = NULL;
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

void wxTTSCereVoiceHandler::OnTranscription(wxTTSEvent& event)
{
    if (GetTextToSpeechObject()->GetEventHandler())
        GetTextToSpeechObject()->GetEventHandler()->ProcessEvent(event);
}

#endif

wxString wxTTSCereVoiceHandler::GetVoiceInfo(CPRCEN_engine* engine, int idx, const char* field)
{
    const char* value = CPRCEN_engine_get_voice_info(engine, idx, field);
    if (value)
    {
        wxString str = wxString::FromUTF8(value);
        return str;
    }
    return wxEmptyString;
}

// Find voice, returning the CereVoice voice index.
int wxTTSCereVoiceHandler::FindVoice(CPRCEN_engine* engine, const wxString& name)
{
    int voiceCount = CPRCEN_engine_get_voice_count(engine);
    int i;
    for (i = 0; i < voiceCount; i++)
    {
        if (GetVoiceInfo(engine, i, "VOICE_NAME") == name)
            return i;
    }
    return -1;
}

int wxTTSCereVoiceHandler::FindVoice(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine)
{
    return FindVoice(engine, voiceData->m_name);
}

// Load data into a new engine temporarily, to get the info.
bool wxTTSCereVoiceHandler::LoadDataTemporarily(wxTTSCereVoiceVoiceData* voiceData, wxString* errMsg)
{
    CPRCEN_engine* engine = CPRCEN_engine_new();
    if (!engine)
        return false;

    bool success = LoadData(voiceData, engine, errMsg);
    CPRCEN_engine_delete(engine);
    return success;
}

bool wxTTSCereVoiceHandler::LoadData(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine, wxString* errMsg)
{
    wxCharBuffer locationBuf(voiceData->m_location.mb_str(wxConvUTF8));

    wxString licenceFile(wxFileName::GetTempDir() + wxFILE_SEP_PATH + wxT("cerevoice-licence.txt"));
    wxCharBuffer licenceFileBuf(licenceFile.mb_str(wxConvUTF8));

    {
        wxFileOutputStream stream(licenceFile);
        wxTextOutputStream textStream(stream);
        textStream << voiceData->m_licence;
    }

    int ret = CPRCEN_engine_load_voice(engine, licenceFileBuf, NULL, locationBuf, CPRC_VOICE_LOAD_EMB_AUDIO);

#ifndef __WXDEBUG__
    if (wxFileExists(licenceFile))
        wxRemoveFile(licenceFile);
#endif

    if (ret == 0)
    {
        if (errMsg)
            (*errMsg) = wxString::Format(_("Failed to load voice '%s'. Please check the licence."), voiceData->m_name.c_str());
        return false;
    }
    else
    {
        int voiceCount = CPRCEN_engine_get_voice_count(engine);
        if (voiceCount > 0)
        {
            // A guess
            int thisVoice = voiceCount-1;
            // Update the voice name to the correct one, assuming that it is the last voice.
            wxString voiceName = GetVoiceInfo(engine, thisVoice, "VOICE_NAME");
            if (!voiceName.IsEmpty())
            {
                voiceData->m_name = voiceName;
            }
            voiceData->m_gender = GetVoiceInfo(engine, thisVoice, "SEX");
            voiceData->m_languageISO = GetVoiceInfo(engine, thisVoice, "LANGUAGE_CODE_ISO");
            voiceData->m_countryISO = GetVoiceInfo(engine, thisVoice, "COUNTRY_CODE_ISO");
            voiceData->m_country = GetVoiceInfo(engine, thisVoice, "COUNTRY");
            voiceData->m_region = GetVoiceInfo(engine, thisVoice, "REGION");
            voiceData->m_sampleRate = wxAtoi(GetVoiceInfo(engine, thisVoice, "SAMPLE_RATE"));
        }
    }

    return true;
}

bool wxTTSCereVoiceHandler::UnloadData(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine)
{
    int idx = FindVoice(voiceData, engine);
    if (idx != -1)
    {
        if (CPRCEN_engine_unload_voice(engine, idx) != -1)
        {
            return true;
        }
        else
            return false;
    }

    return false;
}

bool wxTTSCereVoiceHandler::LoadLexicon(const wxString& lexiconFilename, wxTTSCereVoiceVoiceData* voiceData)
{
    // Also check that we don't do inline replacements (except for aliases) if we
    // are using lexicons and abbreviations. In fact if using abbreviations, don't
    // replace aliases either.
    int voiceIdx = FindVoice(GetCereVoiceEngine(), voiceData->m_name);
    if (!lexiconFilename.IsEmpty() && voiceIdx != -1)
    {
        char filenameBuf[1024];
        strcpy(filenameBuf, lexiconFilename.mb_str(wxConvUTF8));
        int lexiconSuccess = CPRCEN_engine_load_user_lexicon(GetCereVoiceEngine(),
            voiceIdx,
            filenameBuf);
        return lexiconSuccess != -1;
    }
    
    return false;
}

bool wxTTSCereVoiceHandler::LoadAbbreviations(const wxString& abbreviationsFilename, wxTTSCereVoiceVoiceData* voiceData)
{
    // Also check that we don't do inline replacements (except for aliases) if we
    // are using lexicons and abbreviations. In fact if using abbreviations, don't
    // replace aliases either.
    int voiceIdx = FindVoice(GetCereVoiceEngine(), voiceData->m_name);

    if (!abbreviationsFilename.IsEmpty() && voiceIdx != -1)
    {
        char filenameBuf[1024];
        strcpy(filenameBuf, abbreviationsFilename.mb_str(wxConvUTF8));
        int abbrevSuccess = CPRCEN_engine_load_user_abbreviations(GetCereVoiceEngine(),
            voiceIdx,
            filenameBuf);
        return abbrevSuccess != -1;
    }

    return false;
}

wxTTSCereVoiceThread::wxTTSCereVoiceThread(wxTTSCereVoiceHandler* handler, int id, wxTTSThreadFlag *flag):
    wxThread(wxTHREAD_DETACHED)
{
    m_handler = handler;
    m_ttsFlag = flag;
    m_id = id;
    m_started = false;
}

wxThread::ExitCode wxTTSCereVoiceThread::Entry()
{
    int res = CPRCEN_engine_set_callback(m_handler->GetCereVoiceEngine(), m_handler->GetChannel(), (void*) m_handler, wxCereVoiceCallback);

    //CPRCEN_channel_set_phone_min_max(m_handler->GetCereVoiceEngine(), m_handler->GetChannel(), 0, 20);

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
    if (m_handler->GetPlayer())
    {
        wxTTSCereVoiceAudioThread* audioThread = new wxTTSCereVoiceAudioThread(this);

        wxThreadError ret = audioThread->Create(wxCEREVOICE_THREAD_STACK_SIZE);

        if (ret != wxTHREAD_NO_ERROR)
        {
            m_handler->GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
            OnCompleted();
            return NULL;
        }

        if ((ret = audioThread->Run()) != wxTHREAD_NO_ERROR)
        {
            m_handler->GetTextToSpeechObject()->SetErrorCode(wxTTS_ERROR_COULD_NOT_START_SYNTHESIS);
            OnCompleted();
            return NULL;
        }
    }
#endif

    // The callback will be called multiple times while this is being processed. All pause/abort handling
    // is processed in the callback.
    CPRC_abuf *buf = CPRCEN_engine_channel_speak(m_handler->GetCereVoiceEngine(), m_handler->GetChannel(), m_handler->GetSSMLData(), m_handler->GetSSMLDataSize(), 0);
    if (!buf)
    {
        // TODO: communicate error somehow
        OnCompleted();
        return NULL;
    }

    // Flush
    CPRCEN_engine_channel_speak(m_handler->GetCereVoiceEngine(), m_handler->GetChannel(), "", 0, 1);

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
    if (m_handler->GetPlayer())
    {
        {
            // Add an event to indicate end of processing
            wxMutexLocker locker(m_audioMutex);

            wxCereVoiceEvent nullEvent;
            GetAudioQueue().Add(nullEvent);
        }

        // Now wait for the audio thread to close after processing the above event,
        // so we don't access the audio player below at the same time as the audio thread.
        while (true)
        {
            {
                wxMutexLocker locker(m_audioMutex);

                // If the queue is empty, we processed it in the audio thread, which means
                // it must have ended.
                if (GetAudioQueue().GetCount() == 0)
                    break;
            }

            //Sleep(10);
            CPRC_sc_sleep_msecs(10);
        }
    }
#endif

    bool callbackCleared = false;

    // Wait for playing to stop, handling pause and abort
    while (m_handler->GetPlayer() && CPRC_sc_audio_busy(m_handler->GetPlayer()))
    {
        bool wasPaused = (m_handler->GetThreadFlag() == wxTTS_PAUSE);
        if (wasPaused)
        {
            if (!CPRC_sc_audio_paused(m_handler->GetPlayer()))
                CPRC_sc_audio_pauseon(m_handler->GetPlayer());
            OnPaused();
        }

        while (m_handler->GetThreadFlag() == wxTTS_PAUSE)
        {
            //Sleep(50);
            CPRC_sc_sleep_msecs(50);
        }

        if (wasPaused)
            OnResumed();

        if (CPRC_sc_audio_paused(m_handler->GetPlayer()))
            CPRC_sc_audio_pauseoff(m_handler->GetPlayer());

        if (m_handler->GetThreadFlag() == wxTTS_ABORT)
        {
            CPRC_sc_audio_stop(m_handler->GetPlayer());
            CPRCEN_engine_clear_callback(m_handler->GetCereVoiceEngine(), m_handler->GetChannel());
            callbackCleared = true;
            CPRCEN_engine_channel_reset(m_handler->GetCereVoiceEngine(), m_handler->GetChannel());
            OnUserAborted();
            break;
        }
        else
            //Sleep(50);
            CPRC_sc_sleep_msecs(50);
    }

    if (!callbackCleared)
        CPRCEN_engine_clear_callback(m_handler->GetCereVoiceEngine(), m_handler->GetChannel());

    OnCompleted();

    return NULL;
}

void wxTTSCereVoiceThread::OnExit()
{
}

wxTTSThreadFlag wxTTSCereVoiceThread::GetFlag() const
{
    if (m_ttsFlag)
        return *m_ttsFlag;
    return wxTTS_CONTINUE;
}

void wxTTSCereVoiceThread::PostEvent(WXTYPE eventType)
{
    if (!m_handler)
        return;

    wxTTSEvent event(eventType, m_id);
    wxPostEvent(m_handler, event);
}

void wxTTSCereVoiceThread::OnTranscription(const wxTTSTranscriptionElements& transcriptionElements)
{
    wxTTSEvent event(wxEVT_COMMAND_TTS_TRANSCRIPTION, m_id);
    event.SetTranscriptionElements(transcriptionElements);
    wxPostEvent(m_handler, event);
}

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
WX_DEFINE_OBJARRAY(wxCereVoiceEvents);

wxTTSCereVoiceAudioThread::wxTTSCereVoiceAudioThread(wxTTSCereVoiceThread* cereVoiceThread)
{
    m_cereVoiceThread = cereVoiceThread;
}

wxThread::ExitCode wxTTSCereVoiceAudioThread::Entry()
{
    while (true)
    {
        int count;
        {
            wxMutexLocker locker(m_cereVoiceThread->m_audioMutex);
            count = m_cereVoiceThread->GetAudioQueue().GetCount();
        }

        if (count > 0)
        {
            // Extract events from the queue.
            wxCereVoiceEvent audioEvent;

            {
                wxMutexLocker locker(m_cereVoiceThread->m_audioMutex);
                audioEvent = m_cereVoiceThread->GetAudioQueue()[0];
                m_cereVoiceThread->GetAudioQueue().RemoveAt(0);
            }

            if (audioEvent.GetBuf() == NULL)
                return NULL;

            // Wait until we're no longer playing
            while (m_cereVoiceThread->m_handler->GetPlayer() && CPRC_sc_audio_busy(m_cereVoiceThread->m_handler->GetPlayer()))
            {
                //Sleep(10);
                CPRC_sc_sleep_msecs(10);
            }

            CPRC_sc_audio_play(m_cereVoiceThread->m_handler->GetPlayer(), audioEvent.GetBuf());

            // Now we're going to emit events timed according to their relative position in the
            // buffer. We use lots of sleep calls in order to keep checking for pause or abort.
            // If pausing, we use the remaining time available for sleeping after we resume.
            size_t i;
            for (i = 0; i < audioEvent.GetElements().GetCount(); i++)
            {
                if (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_ABORT)
                    break;
                else
                {
                    long ms = long(audioEvent.GetElements()[i].GetTimeSinceLastEvent() * 1000);
                    int inc = 10;
                    while (ms > 0)
                    {
                        if (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_ABORT)
                            break;
                        else
                        {
                            //Sleep(ms);
                            CPRC_sc_sleep_msecs(inc);
                            ms -= inc;

                            // Check for pausing

                            bool wasPaused = (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_PAUSE);
                            if (wasPaused)
                            {
                                if (m_cereVoiceThread->m_handler->GetPlayer() && !CPRC_sc_audio_paused(m_cereVoiceThread->m_handler->GetPlayer()))
                                    CPRC_sc_audio_pauseon(m_cereVoiceThread->m_handler->GetPlayer());
                                m_cereVoiceThread->OnPaused();

                                while (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_PAUSE)
                                {
                                    //Sleep(50);
                                    CPRC_sc_sleep_msecs(50);
                                }

                                if (m_cereVoiceThread->m_handler->GetThread())
                                    m_cereVoiceThread->OnResumed();

                                if (m_cereVoiceThread->m_handler->GetPlayer() && CPRC_sc_audio_paused(m_cereVoiceThread->m_handler->GetPlayer()))
                                    CPRC_sc_audio_pauseoff(m_cereVoiceThread->m_handler->GetPlayer());
                            }
                        }
                    }

                    // Fire event
                    wxTTSTranscriptionElements elements;
                    elements.Add(audioEvent.GetElements()[i]);
                    m_cereVoiceThread->OnTranscription(elements);
                }
            }

            while (CPRC_sc_audio_busy(m_cereVoiceThread->m_handler->GetPlayer()))
            {
                CPRC_sc_sleep_msecs(10);

                bool wasPaused = (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_PAUSE);
                if (wasPaused)
                {
                    if (m_cereVoiceThread->m_handler->GetPlayer() && !CPRC_sc_audio_paused(m_cereVoiceThread->m_handler->GetPlayer()))
                        CPRC_sc_audio_pauseon(m_cereVoiceThread->m_handler->GetPlayer());
                    m_cereVoiceThread->OnPaused();
                }

                while (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_PAUSE)
                {
                    //Sleep(50);
                    CPRC_sc_sleep_msecs(50);
                }

                if (wasPaused && m_cereVoiceThread->m_handler->GetThread())
                    m_cereVoiceThread->OnResumed();

                if (m_cereVoiceThread->m_handler->GetPlayer() && CPRC_sc_audio_paused(m_cereVoiceThread->m_handler->GetPlayer()))
                    CPRC_sc_audio_pauseoff(m_cereVoiceThread->m_handler->GetPlayer());

                if (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_ABORT)
                {
                    if (CPRC_sc_audio_busy(m_cereVoiceThread->m_handler->GetPlayer()))
                        CPRC_sc_audio_stop(m_cereVoiceThread->m_handler->GetPlayer());
                }
            }

            CPRC_sc_audio_delete(audioEvent.GetBuf());

            if (m_cereVoiceThread->m_handler->GetThreadFlag() == wxTTS_ABORT)
            {
                CPRCEN_engine_channel_reset(m_cereVoiceThread->m_handler->GetCereVoiceEngine(), m_cereVoiceThread->m_handler->GetChannel());
                if (m_cereVoiceThread->m_handler->GetThread())
                    m_cereVoiceThread->OnUserAborted();
                return NULL;
            }
        }
        else
            //Sleep(10);
            CPRC_sc_sleep_msecs(10);
    }

    return NULL;
}

void wxTTSCereVoiceAudioThread::OnExit()
{
}

#endif
    // wxTTS_USE_THREADED_CEREVOICE_SYNC


#endif
    // wxUSE_CEREVOICE
