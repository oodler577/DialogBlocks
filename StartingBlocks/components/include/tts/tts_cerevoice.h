/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice.h
// Purpose:     A wrapper around the CereVoice SDK
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-20
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TTS_CEREVOICE_H_
#define _WX_TTS_CEREVOICE_H_

/*
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/thread.h"
#include "tts/tts.h"

#ifndef wxUSE_CEREVOICE_SDK

#ifdef __WXMSW__
#define wxUSE_CEREVOICE_SDK 0
#else
#define wxUSE_CEREVOICE_SDK 0
#endif
#endif

#if wxUSE_CEREVOICE_SDK

#include "tts/tts_cerevoice_common.h"

struct CPRCEN_engine;
struct CPRC_sc_player;
struct CPRC_sc_audio;
class wxTTSCereVoiceHandler;

// Use threaded CereVoice implementation
#define wxTTS_USE_THREADED_CEREVOICE 1

// Use an additional thread for synchronising events with playback
#define wxTTS_USE_THREADED_CEREVOICE_SYNC 1

enum wxTTSThreadFlag
{
    wxTTS_NONE,
    wxTTS_CONTINUE,
    wxTTS_PAUSE,
    wxTTS_ABORT
};

#define wxCEREVOICE_THREAD_STACK_SIZE 10000

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
/**
    @class wxCereVoiceEvent

    A class representing a buffer and event details to be processed
    by the audio thread.
    
 */

class wxCereVoiceEvent
{
public:
    wxCereVoiceEvent() { Init(); }
    wxCereVoiceEvent(const wxCereVoiceEvent& event) { Copy(event); }

    void Init()
    {
        //m_timeSinceLastEvent = 0;
        m_buf = NULL;
    }
    void Copy(const wxCereVoiceEvent& event)
    {
        //m_timeSinceLastEvent = event.m_timeSinceLastEvent;
        m_elements = event.m_elements;
        m_buf = event.m_buf;
    }
    void operator=(const wxCereVoiceEvent& event) { Copy(event); }

    /// Duration since last event in ms, for internal purposes
    //long GetTimeSinceLastEvent() { return m_timeSinceLastEvent; }
    //void SetTimeSinceLastEvent(long t) { m_timeSinceLastEvent = t; }

    void SetElements(const wxTTSTranscriptionElements& elements) { m_elements = elements; }
    const wxTTSTranscriptionElements& GetElements() const { return m_elements; }
    wxTTSTranscriptionElements& GetElements() { return m_elements; }

    void SetBuf(CPRC_sc_audio* buf) { m_buf = buf; }
    CPRC_sc_audio* GetBuf() const { return m_buf; }

    wxTTSTranscriptionElements   m_elements;    
    CPRC_sc_audio*              m_buf;
};

WX_DECLARE_OBJARRAY(wxCereVoiceEvent, wxCereVoiceEvents);
#endif
    // wxTTS_USE_THREADED_CEREVOICE_SYNC

/**
    @class wxTTSCereVoiceThread

    A thread handling CereVoice speaking.
    
    @category{tts}
 */

class wxTTSCereVoiceThread: public wxThread
{
public:
    wxTTSCereVoiceThread(wxTTSCereVoiceHandler* handler, int id = wxID_ANY, wxTTSThreadFlag *flag = NULL);
    
    virtual ExitCode Entry();
    virtual void OnExit();

    virtual void OnStarted()
        { PostEvent(wxEVT_COMMAND_TTS_STARTED); }
    virtual void OnPaused()
        { PostEvent(wxEVT_COMMAND_TTS_PAUSED); }
    virtual void OnResumed()
        { PostEvent(wxEVT_COMMAND_TTS_RESUMED); }
    virtual void OnAborted()
        { PostEvent(wxEVT_COMMAND_TTS_ABORTED); }
    virtual void OnUserAborted()
        { PostEvent(wxEVT_COMMAND_TTS_USER_ABORTED); }
    virtual void OnCompleted()
        { PostEvent(wxEVT_COMMAND_TTS_COMPLETED); }
    virtual void OnTranscription(const wxTTSTranscriptionElements& transcriptionElements);

    wxTTSThreadFlag GetFlag() const;
    void PostEvent(WXTYPE eventType);

    wxCereVoiceEvents& GetAudioQueue() { return m_audioQueue; }

    wxTTSCereVoiceHandler*  m_handler;
    // The ID of our events
    int                     m_id;
    bool                    m_started;
    wxTTSThreadFlag*        m_ttsFlag; // The main thread communicates to the thread via this flag.

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
    wxCereVoiceEvents       m_audioQueue;
    wxMutex                 m_audioMutex;
#endif
};

#if wxTTS_USE_THREADED_CEREVOICE_SYNC
/**
    @class wxTTSCereVoiceAudioThread

    A thread handling CereVoice audio, pulling buffers and events off the queue
    and playing them.
    
    @category{tts}
 */

class wxTTSCereVoiceAudioThread: public wxThread
{
public:
    wxTTSCereVoiceAudioThread(wxTTSCereVoiceThread* cereVoiceThread);
    
    virtual ExitCode Entry();
    virtual void OnExit();

    wxTTSCereVoiceThread*  m_cereVoiceThread;
};
#endif
    // wxTTS_USE_THREADED_CEREVOICE_SYNC

/**
    @class wxTTSCereVoiceHandler
    
    @category{tts}
 */

class wxTTSCereVoiceHandler: public wxTTSCereVoiceHandlerBase
{    
    DECLARE_CLASS( wxTTSCereVoiceHandler )
    DECLARE_EVENT_TABLE()

public:
// Constructors

    wxTTSCereVoiceHandler();
    ~wxTTSCereVoiceHandler();

// Operations

    /// Member initialisation
    void Init();

    /// Initialize the engine. Can call multiple times.
    virtual bool Initialize();

    /// Clean up the engine. Can call multiple times.
    virtual bool Uninitialize();

    /// Speak the text
    virtual bool Speak(const wxString& text, int options = wxTTS_SPEAK_ASYNC);

    /// Speak the file
    virtual bool SpeakFile(const wxString& filename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString);

    /// Speak the text or file
    virtual bool DoSpeak(const wxString& textOrFilename, bool isFilename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString);

    /// Is it speaking?
    virtual bool IsSpeaking() const;

    /// Stop speaking
    virtual bool Stop();

    /// Is it paused?
    virtual bool IsPaused() const;

    /// Pause
    virtual bool Pause();

    /// Resume
    virtual bool Resume();

    /// Does this handler have the specified capability?
    virtual bool HasCapability(wxTTSCapability capability) const;

    /// Get the current channel
    int GetChannel() const { return m_channel; }

    /// Close the current channel
    void CloseChannel();

    /// Clear the SSML data
    void ClearSSMLData();

    /// Clear the player
    void ClearPlayer();

    /// Clear the engine
    void ClearEngine();

    static wxTTSCereVoiceGlobalData* GetGlobalData() { return sm_globalData; }
    static void SetGlobalData(wxTTSCereVoiceGlobalData* data) { sm_globalData = data; }

    /// The configuration file where voices to be loaded are recorded.
    static const wxString& GetConfigFilename() { return sm_configFilename; }
    static void SetConfigFilename(const wxString& filename) { sm_configFilename = filename; }

    /// Get the engine
    CPRCEN_engine* GetCereVoiceEngine() const { return m_engine; }
    void SetCereVoiceEngine(CPRCEN_engine* engine) { m_engine = engine; }

    /// Get the player
    CPRC_sc_player* GetPlayer() const { return m_player; }
    void SetPlayer(CPRC_sc_player* player) { m_player = player; }

    char* GetSSMLData() const { return m_ssmlData; }
    int GetSSMLDataSize() const { return m_ssmlDataSize; }

    /// Clear the voices listed as having been loaded
    void ClearVoices();

#if wxTTS_USE_THREADED_CEREVOICE
    void OnStarted(wxTTSEvent& event);
    void OnTranscription(wxTTSEvent& event);
    void OnPaused(wxTTSEvent& event);
    void OnResumed(wxTTSEvent& event);
    void OnCompleted(wxTTSEvent& event);
    void OnAborted(wxTTSEvent& event);
    void OnUserAborted(wxTTSEvent& event);
    wxTTSThreadFlag GetThreadFlag() const { return m_threadFlag; }

    /// Only to be accessed within the thread, in particular by the callback.
    wxTTSCereVoiceThread* GetThread() const { return m_thread; }
    void SetThread(wxTTSCereVoiceThread* thread) { m_thread = thread; }
#endif

    /// Load data into the given engine.
    virtual bool LoadData(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine, wxString* errMsg = NULL);

    /// Load data into a new engine temporarily, to get the info.
    virtual bool LoadDataTemporarily(wxTTSCereVoiceVoiceData* voiceData, wxString* errMsg = NULL);

    /// Unload this data.
    virtual bool UnloadData(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine);

    /// Load CereVoice lexicon
    virtual bool LoadLexicon(const wxString& lexiconFilename, wxTTSCereVoiceVoiceData* voiceData);

    /// LOad CereVoice abbreviations
    virtual bool LoadAbbreviations(const wxString& abbreviationsFilename, wxTTSCereVoiceVoiceData* voiceData);

    /// Find voice, returning the CereVoice voice index.
    virtual int FindVoice(CPRCEN_engine* engine, const wxString& name);
    virtual int FindVoice(wxTTSCereVoiceVoiceData* voiceData, CPRCEN_engine* engine);
    
    /// Get voice info
    virtual wxString GetVoiceInfo(CPRCEN_engine* engine, int idx, const char* field);

protected:

    int                                 m_channel;
    char*                               m_ssmlData;
    int                                 m_ssmlDataSize;
    CPRCEN_engine*                      m_engine;
    CPRC_sc_player*                     m_player;

    int                                 m_pauseCount;

#if wxTTS_USE_THREADED_CEREVOICE
    bool                                m_threadExists;
    wxTTSThreadFlag                     m_threadFlag;
    // Only to be accessed within the thread
    wxTTSCereVoiceThread*               m_thread;
#endif

};

#endif
    // wxUSE_CEREVOICE_SDK

#endif
    // _WX_TTS_CEREVOICE_H_
