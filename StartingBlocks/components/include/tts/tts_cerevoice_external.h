/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice_external.h
// Purpose:     A wxWidgets wrapper around CereVoice using the external
//              command.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-09-22
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
////////////////////////////////////////////////////8/////////////////////////

#ifndef _WX_TTS_CEREVOICE_EXTERNAL_
#define _WX_TTS_CEREVOICE_EXTERNAL_

/*
 * Includes
 */

#include "tts/tts_cerevoice_common.h"

/*
 * Styles and types
 */

/**
    @class wxTTSCereVoiceExternalHandler
    
    @category{tts}
 */

class wxTTSCereVoiceExternalHandler: public wxTTSCereVoiceHandlerBase
{    
    DECLARE_DYNAMIC_CLASS( wxTTSCereVoiceExternalHandler )

public:
// Constructors

    wxTTSCereVoiceExternalHandler(const wxString& id = wxT("CereVoice"), const wxString& displayName = wxT("CereVoice (external"));
    ~wxTTSCereVoiceExternalHandler();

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
    virtual bool IsSpeaking() const { return (GetProcess() != NULL); }

    /// Does this handler have the specified capability?
    virtual bool HasCapability(wxTTSCapability capability) const;

    const wxString& GetTempInputFile() const { return m_tempInputFile; }
    void SetTempInputFile(const wxString& filename) { m_tempInputFile = filename; }

protected:
    
    wxString m_tempInputFile;
    wxString m_tempLicenceFile;
};

#endif
    // _WX_TTS_CEREVOICE_EXTERNAL_
