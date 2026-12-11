/////////////////////////////////////////////////////////////////////////////
// Name:        tts_espeak.h
// Purpose:     A wxWidgets wrapper around eSpeak
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-10
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TTS_ESPEAK_H_
#define _WX_TTS_ESPEAK_H_

/*
 * Includes
 */

#include "tts/tts_process.h"

/*
 * Styles and types
 */

// eSpeak-specific properties

#define wxTTS_PROP_ESPEAK_8BIT_ENCODING         wxT("8 bit encoding")
#define wxTTS_PROP_ESPEAK_QUIET_OPERATION       wxT("Quiet operation")
#define wxTTS_PROP_ESPEAK_NO_FINAL_PAUSE        wxT("No final pause")

/**
    @class wxTTSEspeakHandler
    
    @category{tts}
 */

class wxTTSEspeakHandler: public wxTTSExternalCommandHandler
{    
    DECLARE_DYNAMIC_CLASS( wxTTSEspeakHandler )

public:
// Constructors

    wxTTSEspeakHandler();
    ~wxTTSEspeakHandler();

// Operations

    /// Member initialisation
    void Init();

    /// Initialize the engine. Can call multiple times.
    virtual bool Initialize() { return true; }

    /// Clean up the engine. Can call multiple times.
    virtual bool Uninitialize() { return true; }

    /// Speak the text
    virtual bool Speak(const wxString& text, int options = wxTTS_SPEAK_ASYNC);

    /// Speak the file
    virtual bool SpeakFile(const wxString& filename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString);

    /// Speak the text or file
    virtual bool DoSpeak(const wxString& textOrFilename, bool isFilename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString);

    /// Is it speaking?
    virtual bool IsSpeaking() const { return (GetProcess() != NULL); }

    /// Get a list of the available voices
    virtual wxArrayString GetAvailableVoices() const;

    /// Get a list of the available voice variants
    virtual wxArrayString GetAvailableVoiceVariants() const;

    /// Does this handler have the specified capability?
    virtual bool HasCapability(wxTTSCapability capability) const;

    /// Get the comma-separated supported phoneme alphabets
    virtual wxString GetSupportedAlphabets() const { return wxT("espeak"); }

    virtual int GetMinSpeed() const { return 80; }
    virtual int GetMaxSpeed() const { return 390; }
    virtual int GetMinVolume() const { return 0; }
    virtual int GetMaxVolume() const { return 200; }
    virtual int GetMinPitch() const { return 0; }
    virtual int GetMaxPitch() const { return 100; }

    /// Get the default voice
    virtual wxString GetDefaultVoice() const;

    /// Get the default voice variant
    virtual wxString GetDefaultVoiceVariant() const;

    /// Set the program location, and on Windows, deduce the data location.
    virtual void SetProgramLocation(const wxString& location);

    /// Edit properties, if indicated by the wxTTS_CAP_EDIT_PROPERTIES capability.
    /// The new properties are placed back in the info object or set in the speech engine.
    virtual bool EditProperties(wxWindow* parent, wxTTSSpeechSettingsInfo& info);

    /// Get a list of the available voices, given the voices directory
    static wxArrayString GetAvailableVoicesForDir(const wxString& voicesDir);

protected:
};

#endif
    // _WX_TTS_ESPEAK_H_
