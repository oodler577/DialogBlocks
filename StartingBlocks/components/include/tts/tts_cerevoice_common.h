/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice_common.h
// Purpose:     Common definitions for CereVoice.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-20
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TTS_CEREVOICE_COMMON_H_
#define _WX_TTS_CEREVOICE_COMMON_H_

/*
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/thread.h"
#include "tts/tts.h"
#include "tts/tts_process.h"

class wxTTSCereVoiceHandlerBase;

/**
    @class wxTTSCereVoiceVoiceData

    Data pertaining to a voice.
    
    @category{tts}
 */

class wxTTSCereVoiceVoiceData: public wxObject
{    
public:
// Constructors

    wxTTSCereVoiceVoiceData() { Init(); }
    ~wxTTSCereVoiceVoiceData() { }

    void Init();

    /// Read a licence file
    bool ReadLicence(const wxString& filename);

    /// Read a licence file
    static wxString DoReadLicence(const wxString& filename);

    wxString GetReadableProperties() const;

    wxString    m_name;
    wxString    m_gender;
    wxString    m_licence;
    wxString    m_location; // on disk
    wxString    m_languageISO;
    wxString    m_countryISO;
    wxString    m_country; // human readable
    wxString    m_region; // human readable
    int         m_sampleRate;
};

WX_DEFINE_ARRAY_PTR(wxTTSCereVoiceVoiceData*, wxTTSCereVoiceVoiceDataPtrArray);

/**
    @class wxTTSCereVoiceGlobalData

    Global data with engine pointer, voices, etc.
    
    @category{tts}
 */

class wxTTSCereVoiceGlobalData: public wxObject
{    
public:
// Constructors

    wxTTSCereVoiceGlobalData() { Init(); }
    ~wxTTSCereVoiceGlobalData() { ClearVoices(); }

    void Init()
    {
        m_isInitialised = false;
        m_usageCount = 0;
    }

    void IncUsageCount() { m_usageCount ++; }
    void DecUsageCount() { m_usageCount --; }
    int GetUsageCount() const { return m_usageCount; }

    const wxTTSCereVoiceVoiceDataPtrArray& GetVoices() const { return m_voices; }
    wxTTSCereVoiceVoiceDataPtrArray& GetVoices() { return m_voices; }

    void ClearVoices();

    wxTTSCereVoiceVoiceData* FindVoice(const wxString& voiceName) const;

    bool LoadCereVoiceConfiguration(const wxString& filename);
    bool SaveCereVoiceConfiguration(const wxString& filename);
    
    bool PopulateFromNativeVoices(wxTTSCereVoiceHandlerBase* handler);

public:
    bool            m_isInitialised;
    int             m_usageCount;

    wxTTSCereVoiceVoiceDataPtrArray m_voices;
};

/**
    @class wxTTSCereVoiceHandlerBase
    
    @category{tts}
 */

class wxTTSCereVoiceHandlerBase: public wxTTSExternalCommandHandler
{    
    DECLARE_CLASS( wxTTSCereVoiceHandlerBase )

public:
// Constructors

    wxTTSCereVoiceHandlerBase(const wxString& id, const wxString& displayName);
    ~wxTTSCereVoiceHandlerBase();

// Operations

    /// Member initialisation
    void Init();

    /// Get a list of the available voices
    virtual wxArrayString GetAvailableVoices() const;

    /// Get a list of the available voice variants
    virtual wxArrayString GetAvailableVoiceVariants() const;

    /// Get a list of the available vocal gestures, and their English descriptions.
    virtual wxArrayString GetAvailableVocalGestures(wxArrayString& descriptions) const;

    /// Get a list of the available emotions
    virtual wxArrayString GetAvailableEmotions() const;

    /// Get the comma-separated supported phoneme alphabets
    virtual wxString GetSupportedAlphabets() const { return wxT("cerevoice*"); }

    /// Find a voice name by other attributes
    virtual wxString FindVoice(const wxString& gender, const wxString& age, const wxString& language, const wxString& accent) const;

    virtual int GetMinSpeed() const { return 0; } // Should be 5, but want 50% to be default
    virtual int GetMaxSpeed() const { return 20; }
    virtual int GetDefaultSpeed() const { return 10; }
    virtual int GetMinVolume() const { return 0; }
    virtual int GetMaxVolume() const { return 20; } // Should be 500, but want 50% to be the default
    virtual int GetDefaultVolume() const { return 10; }
    virtual int GetMinPitch() const { return 0; }
    virtual int GetMaxPitch() const { return 20; } // Should be 100, but want 50% to be the default
    virtual int GetDefaultPitch() const { return 10; }

    // Convert 'native' (0-20) speed to "sig" tag speed (0.5 - 2.0)
    float ConvertNativeToSigSpeed(int nativeValue) const;

    // Convert 'native' (0-20) volume to "sig" tag volume (0 - 50)
    int ConvertNativeToSigVolume(int nativeValue) const;

    // Convert 'native' (0-20) pitch to "sig" tag pitch (multiplier)
    float ConvertNativeToSigPitch(int nativeValue) const;

    /// Get the default voice
    virtual wxString GetDefaultVoice() const;

    /// Get the default voice variant
    virtual wxString GetDefaultVoiceVariant() const;

    /// Emit any tags that are needed to implement global speed, volume, pitch etc.
    /// This can be used by code that writes SSML and other formats.
    virtual wxString EmitGlobalVoiceCharacteristicsTags(bool start) const;

    /// Load the engine and voice data if necessary
    void EnsureDataLoaded();

    static wxTTSCereVoiceGlobalData* GetGlobalData() { return sm_globalData; }
    static void SetGlobalData(wxTTSCereVoiceGlobalData* data) { sm_globalData = data; }

    /// The configuration file where voices to be loaded are recorded.
    static const wxString& GetConfigFilename() { return sm_configFilename; }
    static void SetConfigFilename(const wxString& filename) { sm_configFilename = filename; }

    /// Clear the voices listed as having been loaded
    virtual void ClearVoices();

    /// Is this voice loaded?
    virtual bool IsVoiceLoaded(const wxString& name) { return m_loadedVoices.Index(name) != wxNOT_FOUND; }

    // Record this voice as loaded
    virtual void AddVoiceLoaded(const wxString& name);

    /// Edit properties, if indicated by the wxTTS_CAP_EDIT_PROPERTIES capability.
    /// The new properties are placed back in the info object or set in the speech engine.
    virtual bool EditProperties(wxWindow* parent, wxTTSSpeechSettingsInfo& info);

    /// Load data into a new engine temporarily, to get the info.
    virtual bool LoadDataTemporarily(wxTTSCereVoiceVoiceData* voiceData, wxString* errMsg = NULL) { return true; }

protected:

    static wxTTSCereVoiceGlobalData*    sm_globalData;
    static wxString                     sm_configFilename;

    // Use the current voice to determine if we should switch to a different one.
    wxString                            m_currentVoice;
    wxArrayString                       m_loadedVoices;
};

#endif
    // _WX_TTS_CEREVOICE_COMMON_H_
