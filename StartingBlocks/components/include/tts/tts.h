/////////////////////////////////////////////////////////////////////////////
// Name:        tts.h
// Purpose:     Text to speech classes for wxWidgets
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-10
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_TTS_
#define _WX_TTS_

/*
 * Includes
 */

#include "tts/tts_property.h"

/*
 * Styles and types
 */

// Input formats. "Native" means - don't convert the text, pass directly
// to the engine. For example, MS SAPI XML.
// Consider adding "Auto" value.
#define wxTTS_PROP_INPUT_FORMAT_TEXT            wxString(wxT("Text"))
#define wxTTS_PROP_INPUT_FORMAT_HTML            wxString(wxT("HTML"))
#define wxTTS_PROP_INPUT_FORMAT_SSML            wxString(wxT("SSML"))
#define wxTTS_PROP_INPUT_FORMAT_SAPI            wxString(wxT("SAPI"))
#define wxTTS_PROP_INPUT_FORMAT_APPLE           wxString(wxT("Apple"))
#define wxTTS_PROP_INPUT_FORMAT_NATIVE          wxString(wxT("Native"))

// Properties
#define wxTTS_PROP_SPEED                        wxT("Speed")
#define wxTTS_PROP_PITCH                        wxT("Pitch")
#define wxTTS_PROP_VOLUME                       wxT("Volume")
#define wxTTS_PROP_VOICE                        wxT("Voice")
#define wxTTS_PROP_VOICE_VARIANT                wxT("Voice variant")
#define wxTTS_PROP_PROGRAM_LOCATION             wxT("Program location")
#define wxTTS_PROP_DATA_LOCATION                wxT("Data location")
#define wxTTS_PROP_INPUT_FORMAT                 wxT("Input format")
#define wxTTS_PROP_PRIORITY                     wxT("Priority")
#define wxTTS_PROP_LEXICON                      wxT("Lexicon")
#define wxTTS_PROP_ABBREVIATIONS                wxT("Abbreviations")

// Pass text unchanged to engine, apart from word substitutions
#define wxTTS_PROP_NO_SUBSTITUTIONS             wxT("No pronunciation substitutions")
#define wxTTS_PROP_SIMPLIFY_PUNCTUATION         wxT("Simplify punctuation")
#define wxTTS_PROP_TEXT_ENCODING                wxT("Text encoding")
#define wxTTS_PROP_ENGINE_WEBSITE               wxT("Web site")

// Capabilities. Suffix tags or attributes within speech data with _TAG
// to distinguish them from overall capabilities that can be changed
// through properties.
typedef enum {
    wxTTS_CAP_PROGRAM_LOCATION = 1,
    wxTTS_CAP_DATA_LOCATION,
    wxTTS_CAP_WRITE_WAVE_FILE,
    wxTTS_CAP_WRITE_AIFF_FILE,
    wxTTS_CAP_SPEAK_HTML,
    wxTTS_CAP_VOICE,
    wxTTS_CAP_VOICE_VARIATIONS,
    wxTTS_CAP_PITCH,
    wxTTS_CAP_SPEED,
    wxTTS_CAP_VOLUME,
    wxTTS_CAP_SSML,
    wxTTS_CAP_SAPI,
    wxTTS_CAP_APPLE_SPEECH,
    wxTTS_CAP_TEXT,
    wxTTS_CAP_PAUSE,
    wxTTS_CAP_SKIP,
    wxTTS_CAP_EDIT_PROPERTIES,
    wxTTS_CAP_NOTIFICATION_EVENTS, // Stop, resume etc.
    wxTTS_CAP_TRANSCRIPTION_EVENTS,

    wxTTS_CAP_EMOTION_TAG,
    wxTTS_CAP_GESTURE_TAG,
    wxTTS_CAP_VARIANT_TAG,
    wxTTS_CAP_AUDIO_TAG,
    wxTTS_CAP_LEX_TAG,
    wxTTS_CAP_VOICE_GENDER

} wxTTSCapability;

// Error codes
enum
{
    wxTTS_ERROR_NONE,
    wxTTS_ERROR_UNKNOWN_VOICE,
    wxTTS_ERROR_VOICE_ERROR,
    wxTTS_ERROR_FILE_NOT_FOUND,
    wxTTS_ERROR_PROGRAM_LOCATION_NOT_FOUND,
    wxTTS_ERROR_ALREADY_SPEAKING,
    wxTTS_ERROR_COULD_NOT_START_SYNTHESIS,
    wxTTS_ERROR_UNSPECIFIED
};

typedef enum
{
    wxTTS_NATIVE,
    wxTTS_PERCENT
} wxTTSQuantityType;

// Skip types
typedef enum
{
    wxTTS_SkipSentence,
    wxTTS_SkipParagraph
} wxTTSSkipType;

// Priority types
enum
{
    wxTTS_Normal = 0,
    wxTTS_Alert = 1,
    wxTTS_Over = 2
};

// Speak options
#define wxTTS_SPEAK_ASYNC       0x01
#define wxTTS_SPEAK_SYNC        0x02
#define wxTTS_SPEAK_SYNC_YIELD  0x04

// Speech defaults
#define wxTTS_SPEED_DEFAULT_PERCENT  50
#define wxTTS_PITCH_DEFAULT_PERCENT  50
#define wxTTS_VOLUME_DEFAULT_PERCENT 50

/*
 * Forward declarations
 */

class wxTTSHandler;
class wxTTSSpeechSettingsInfo;

/**
    @class wxTextToSpeech
    
    A class for driving alternate speech engines.

    @category{tts}
 */

class wxTTSTransformer;

class wxTextToSpeech: public wxEvtHandler
{    
    DECLARE_DYNAMIC_CLASS( wxTextToSpeech )

public:
// Constructors

    wxTextToSpeech();
    ~wxTextToSpeech();

// Operations

    /// Member initialisation
    void Init();

    /// Speak the text
    virtual bool Speak(const wxString& text, int options = wxTTS_SPEAK_ASYNC);

    /// Speak the file
    virtual bool SpeakFile(const wxString& filename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString);

    /// Is it speaking (possibly paused)?
    virtual bool IsSpeaking() const;

    /// Is it playing (speaking and not paused)?
    virtual bool IsPlaying() const { return IsSpeaking() && !IsPaused(); }

    /// Stop speaking
    virtual bool Stop();

    /// Pause
    virtual bool Pause();

    /// Resume
    virtual bool Resume();

    /// Is it paused?
    virtual bool IsPaused() const;

    /// Can we pause right now?
    virtual bool CanPause() const;

    /// Skip forward or backward the given number of items. A positive value skips forward,
    /// and a negative value skips back. A value of zero skips to the start of the item.
    /// itemType may be ignored by some or all engines.
    virtual bool Skip(int toSkip, wxTTSSkipType itemType = wxTTS_SkipSentence);

    /// Can we skip right now?
    virtual bool CanSkip() const;

    /// Does this handler have the specified capability?
    virtual bool HasCapability(wxTTSCapability capability) const;

    /// Get the description for the current engine, if any
    virtual wxString GetDescription() const;

    /// Set a property
    void SetProperty(const wxTTSProperty& property);
    void SetProperty(const wxString& name, const wxString& value);
    void SetProperty(const wxString& name, const wxString& value, const wxArrayString& choices);
    void SetProperty(const wxString& name, long value);
    void SetProperty(const wxString& name, int value);
    void SetProperty(const wxString& name, bool value);
    void SetProperty(const wxVariant& value);

    /// Get a property
    wxTTSProperty GetProperty(const wxString& name) const;

    /// Get a property value variant
    wxVariant GetPropertyValue(const wxString& name) const;

    /// Get a string property value
    wxString GetPropertyString(const wxString& name) const;

    /// Get a long property value
    long GetPropertyLong(const wxString& name) const;

    /// Get a double property value
    double GetPropertyDouble(const wxString& name) const;

    /// Get a bool property value
    bool GetPropertyBool(const wxString& name) const;

    /// Does this property exist?
    bool HasProperty(const wxString& name) const;

    /// Get current properties - doesn't necessarily mean they're all supported
    wxArrayString EnumerateProperties() const;

    /// Get property count
    int GetPropertyCount() const;

    /// Get property
    wxTTSProperty GetProperty(size_t i) const;

    /// Set the pronunciation table
    wxTTSTransformer* GetTransformer() const { return m_transformer; }

    /// Get the pronunciation table
    void SetTransformer(wxTTSTransformer* transformer) { m_transformer = transformer; }

    /// Set the program location
    void SetProgramLocation(const wxString& location);

    /// Get the program location
    wxString GetProgramLocation() const;

    /// Set the program location
    void SetDataLocation(const wxString& location);

    /// Get the program location
    wxString GetDataLocation() const;

    /// Set the voice
    void SetVoice(const wxString& voice);

    /// Get the voice
    wxString GetVoice() const;

    /// Get the default voice
    wxString GetDefaultVoice() const;

    /// Set the voice variant
    void SetVoiceVariant(const wxString& variant);

    /// Get the voice variant
    wxString GetVoiceVariant() const;

    /// Get the default voice variant
    wxString GetDefaultVoiceVariant() const;

    /// Can these two voices be used together? Pass an empty string to the voice parameters
    /// to find out whether the engine in general supports simultaneous voices. Pass voice names
    /// to find out if these voices can be used simultaneously, when using the given engine.
    /// The voice names can be the same.
    /// The reason why we can't just ask whether one voice is compatible with itself, is that the
    /// same engine may provide several different voices, so we have to look for similarities in the voice names.
    bool VoicesAreCompatible(const wxString& engine, const wxString& voice1, const wxString& voice2) const;
    bool VoicesAreCompatible(const wxString& voice1, const wxString& voice2) const;

    /// Set the speed
    void SetSpeed(int speed, wxTTSQuantityType quantity = wxTTS_NATIVE);

    /// Get the speed
    int GetSpeed(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Get the default speed
    int GetDefaultSpeed(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Set the volume
    void SetVolume(int vol, wxTTSQuantityType quantity = wxTTS_NATIVE);

    /// Get the volume
    int GetVolume(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Get the default volume
    int GetDefaultVolume(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Set the pitch
    void SetPitch(int pitch, wxTTSQuantityType quantity = wxTTS_NATIVE);

    /// Get the pitch
    int GetPitch(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Get the default pitch
    int GetDefaultPitch(wxTTSQuantityType quantity = wxTTS_NATIVE) const;

    /// Get the comma-separated supported phoneme alphabets. They may be patterns with wildcards.
    wxString GetSupportedAlphabets() const;

    /// Find a voice name by other attributes
    wxString FindVoice(const wxString& gender, const wxString& age = wxEmptyString, const wxString& language = wxEmptyString, const wxString& accent = wxEmptyString) const;

    /// Emit any tags that are needed to implement global speed, volume, pitch etc.
    /// This can be used by code that writes SSML and other formats.
    wxString EmitGlobalVoiceCharacteristicsTags(bool start) const;

    /// Set the priority. 0 (wxTTS_Normal) is normal priority, 1 (wxTTS_Alert) is alert priority,
    /// and 2 (wxTTS_Over) is over priority, which mixes audio with other audio on the system.
    /// Using wxTTS_Over can cause crashes for engines that are not coded for re-entrancy.
    void SetPriority(int priority);

    /// Get the priority
    int GetPriority() const;

    /// Set the error code
    void SetErrorCode(int errorCode) { m_errorCode = errorCode; }

    /// Get the error code
    int GetErrorCode() const { return m_errorCode; }

    /// Clear the error data
    void ClearError();

    /// Get a string describing the error
    wxString GetErrorString() const;

    /// Set/get a custom error message for the last operation.
    const wxString& GetCustomErrorMessage() const { return m_customErrorMessage; }
    void SetCustomErrorMessage(const wxString& err) { m_customErrorMessage = err; }

    /// Show a dialog if there was an error
    virtual bool ShowError(wxWindow* parent, const wxString& extraMsg = wxEmptyString);

    /// Set/get the output from the command
    void SetOutput(const wxArrayString& output) { m_output = output; }
    const wxArrayString& GetOutput() const { return m_output; }

    /// Clear output
    void ClearOutput() { m_output.Clear(); }

    /// Add a line of output
    virtual void WriteOutput(const wxString& output) { m_output.Add(output); }

    /// Get a list of the available voices
    wxArrayString GetAvailableVoices() const;

    /// Get a list of the available voice variants
    wxArrayString GetAvailableVoiceVariants() const;

    /// Get a list of the available vocal gestures, and their English descriptions.
    wxArrayString GetAvailableVocalGestures(wxArrayString& descriptions) const;

    /// Get a list of the available emotions
    wxArrayString GetAvailableEmotions() const;

    /// Get a list of the available engine ids
    wxArrayString GetEngineIds() const;

    /// Get a list of the available engine display names
    wxArrayString GetEngineDisplayNames() const;

    /// Get a list of the available engine descriptions
    wxArrayString GetEngineDescriptions() const;

    /// Edit properties, if indicated by the wxTTS_CAP_EDIT_PROPERTIES capability.
    /// The new properties are placed back in the info object or set in the speech engine.
    bool EditProperties(wxWindow* parent, wxTTSSpeechSettingsInfo& info);

    /// Get current handler
    wxTTSHandler* GetCurrentHandler() const { return m_currentHandler; }
    
    /// Set current handler
    void SetCurrentHandler(wxTTSHandler* handler) { m_currentHandler = handler; }

    /// Add handler
    bool AddHandler(wxTTSHandler* handler);

    /// Find handler by id
    wxTTSHandler* FindHandler(const wxString& name) const;

    /// Get handler ccount
    int GetHandlerCount() const { return (int) m_handlers.GetCount(); }

    /// Get handler
    wxTTSHandler* GetHandler(size_t i) const;

    /// Remove all handlers, uninitializing each one
    void ClearHandlers();

    /// Set an event handler to receive transcription and other events.
    /// Only some engines will support this.
    virtual void SetEventHandler(wxEvtHandler* handler) { m_eventHandler = handler; }

    /// Returns the current event handler, if any.
    virtual wxEvtHandler* GetEventHandler() const { return m_eventHandler; }

    /// Set current engine by id
    bool SetEngine(const wxString& id);

    /// Get current engine by id
    wxString GetEngine() const;

    /// For when the handler is using an external command,
    /// deal with input from command
    bool ProcessInput();

    /// Get last command, if using external command
    wxString GetLastCommand() const;

    /// Append paths without duplicating separator
    static wxString AppendPaths(const wxString& p1, const wxString& p2, const wxString& sep = wxFILE_SEP_PATH);

    /// Intelligent strip extension: don't strip before a separator,
    /// and don't strip if the 'extension' is different from the passed extension
    /// that we expect - can be comma-separated list.
    static bool StripExtension(wxString& path, const wxString& validExtensions = wxEmptyString);

    /// Find the encoding of an HTML file
    static wxString FindHtmlEncoding(const wxString& filename);

    /// Find the encoding of an XML file
    static wxString FindXmlEncoding(const wxString& filename);

    /// Is this an XML string?
    static bool IsXmlString(const wxString& text);

    /// Is this an XML file?
    static bool IsXmlFile(const wxString& filename);

    // Make a string out of a list
    static wxString ArrayToString(const wxArrayString& arr, const wxString& sep);

protected:
    int                 m_errorCode;
    wxString            m_customErrorMessage;
    wxArrayString       m_output;
    wxList              m_handlers;
    wxTTSHandler*       m_currentHandler;
    wxEvtHandler*       m_eventHandler;
    wxTTSTransformer*   m_transformer;
};

WX_DECLARE_STRING_HASH_MAP(wxString*, wxTTSStringHashMap);

// Do word substitution
#define wxTTS_TRANSFORM_OPTIONS_WORD_SUBSTITUTION       0x0001

// Remove title element to stop duplication
#define wxTTS_TRANSFORM_OPTIONS_REMOVE_TITLE_ELEMENT    0x0002

// Replace Unicode punctuation with simpler punctuation
#define wxTTS_TRANSFORM_OPTIONS_SIMPLIFY_PUNCTUATION    0x0004

// Remove XML preamble (xml, doctype)
#define wxTTS_TRANSFORM_OPTIONS_REMOVE_XML_PREAMBLE     0x0008

// Pass to the engine unchanged, except for word substitutions
#define wxTTS_TRANSFORM_PASS_RAW_TEXT                   0x0010

// Convert HTML to text
#define wxTTS_TRANSFORM_HTML_TO_TEXT                    0x0020

// Convert HTML to SAPI XML
#define wxTTS_TRANSFORM_HTML_TO_SAPI_XML                0x0040

// Convert HTML to SSML
#define wxTTS_TRANSFORM_HTML_TO_SSML                    0x0080

// Convert text to SAPI XML
#define wxTTS_TRANSFORM_TEXT_TO_SAPI_XML                0x0100

// Convert text to SSML
#define wxTTS_TRANSFORM_TEXT_TO_SSML                    0x0200

// Speak HTML heading levels
#define wxTTS_TRANSFORM_SPEAK_HEADINGS                  0x0400

// Speak HTML list numbers
#define wxTTS_TRANSFORM_SPEAK_ORDERED_LIST              0x0800

// Replace start and end markers with code generated by EmitGlobalVoiceCharacteristicsTags
#define wxTTS_TRANSFORM_GLOBAL_CHARACTERISTICS_SUBST    0x1000

/**
    @class wxTTSTransformer
    
    A class for applying various transformations to text before it is sent to the
    speech engine.

    @category{tts}
 */

class wxTTSTransformer
{    
public:
    // Constructors

    wxTTSTransformer();
    virtual ~wxTTSTransformer();

    /// Add a string
    void AddString(const wxString& word, const wxString& replacement);

    /// Insert string before this one
    void InsertString(const wxString& word, const wxString& replacement, int pos);

    /// Remove a string
    void RemoveString(const wxString& word);
    void RemoveString(size_t i);

    /// Get a string
    wxString GetString(const wxString& word);

    /// Has string
    bool HasString(const wxString& word);

    /// Find a pattern that matches the word, and return
    /// the word and the replacement string
    bool FindMatchingPattern(const wxString& word, wxString& match, wxString& replacement);

    /// Clear
    virtual void Clear();

    /// Index the strings
    virtual void Index();

    /// Do transformations in a text string
    virtual bool TransformString(wxTextToSpeech* tts, const wxString& input, wxString& output, int options = wxTTS_TRANSFORM_OPTIONS_WORD_SUBSTITUTION);

    /// Do transformations in a text file
    virtual bool TransformFile(wxTextToSpeech* tts, const wxString& filename, const wxString& newFilename, int options = wxTTS_TRANSFORM_OPTIONS_WORD_SUBSTITUTION);

    /// Save the table to a file
    virtual bool SaveFile(const wxString& filename);

    /// Load the table from a file
    virtual bool LoadFile(const wxString& filename);

    /// Convert from one format to another, e.g. text to XML, or HTML to text
    virtual bool ConvertFormat(const wxString& filename, wxOutputStream& rawStream, wxTextOutputStream& stream, int options);

    /// Convert HTML to text, SAPI XML or SSML
    virtual bool ConvertHTMLToText(const wxString& filename, wxOutputStream& rawStream, wxTextOutputStream& stream, int options);

    /// Convert plain text to SAPI XML or SSML
    virtual bool ConvertTextToXML(const wxString& filename, wxOutputStream& rawStream, wxTextOutputStream& stream, int options);

    /// Get words
    wxArrayString& GetStrings() { return m_strings; }
    wxArrayString& GetReplacements() { return m_replacements; }

    /// Are there strings?
    bool HasStrings() const { return m_strings.GetCount() > 0; }

    /// Set dirty flag - if true, needs indexing
    void SetDirty(bool dirty) { m_dirty = dirty; }
    bool GetDirty() const { return m_dirty; }

    /// Set modified flag - if true, needs saving
    void SetModified(bool mod = true) { m_modified = mod; }
    bool GetModified() const { return m_modified; }

    /// Set a summary of how to use the table, preferably in simplified HTML.
    void SetUsageDescription(const wxString& descr) { m_usageDescription = descr; }

    /// Get a summary of how to use the table, preferably in simplified HTML.
    wxString GetUsageDescription() const { return m_usageDescription; }

    /// Replace character with another character
    static bool ReplaceChar(wxString& str, const wxChar& ch1, const wxChar& ch2);

protected:

    wxArrayString       m_strings;
    wxArrayString       m_replacements;
    wxTTSStringHashMap  m_hashMap;
    bool                m_dirty;
    bool                m_modified;
    wxString            m_usageDescription;
};

/*
 * Styles and types
 */

class wxTTSEvent;

/**
    @class wxTTSTranscriptionElement

    A class representing a set of words, phonemes, or markers that are being encountered.
    
    @category{tts}
 */

class wxTTSTranscriptionElement
{
public:
    enum wxTTSTranscriptionType
    {
        Type_None,
        Type_Phone,
        Type_Word,
        Type_Sentence,
        Type_Mark,
        Type_Error
    };

    wxTTSTranscriptionElement() { Init(); }
    wxTTSTranscriptionElement(const wxTTSTranscriptionElement& element) { Copy(element); }

    void Init()
    {
        m_startTime = 0.0; m_endTime = 0.0; m_type = Type_None; m_startPosition = 0; m_endPosition = 0;
        m_hasPosition = false; m_hasTime = false; m_timeSinceLastEvent = 0.0;
    }
    void Copy(const wxTTSTranscriptionElement& element)
    {
        m_startTime = element.m_startTime; m_endTime = element.m_endTime; m_type = element.m_type; m_name = element.m_name;
        m_startPosition = element.m_startPosition; m_endPosition = element.m_endPosition;
        m_hasTime = element.m_hasTime; m_hasPosition = element.m_hasPosition;
        m_timeSinceLastEvent = element.m_timeSinceLastEvent;
    }
    void operator=(const wxTTSTranscriptionElement& element) { Copy(element); }
    //bool operator==(const wxTTSTranscriptionElement& element) const;

    void SetStartTime(float t) { m_startTime = t; }
    float GetStartTime() const { return m_startTime; }

    void SetEndTime(float t) { m_endTime = t; }
    float GetEndTime() const { return m_endTime; }

    /// Duration since last event, for internal purposes
    float GetTimeSinceLastEvent() { return m_timeSinceLastEvent; }
    void SetTimeSinceLastEvent(float t) { m_timeSinceLastEvent = t; }

    void SetStartPosition(long p) { m_startPosition = p; }
    long GetStartPosition() const { return m_startPosition; }

    void SetEndPosition(long p) { m_endPosition = p; }
    float GetEndPosition() const { return m_endPosition; }

    void SetType(int t) { m_type = t; }
    int GetType() const { return m_type; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    bool HasPosition() const { return m_hasPosition; }
    void HasPosition(bool b) { m_hasPosition = b; }

    bool HasTime() const { return m_hasTime; }
    void HasTime(bool b) { m_hasTime = b; }

    // In seconds
    float       m_startTime, m_endTime;
    float       m_timeSinceLastEvent;
    long        m_startPosition, m_endPosition;
    bool        m_hasPosition, m_hasTime;
    int         m_type;
    wxString    m_name;
};

WX_DECLARE_OBJARRAY(wxTTSTranscriptionElement, wxTTSTranscriptionElements);

/**
    @class wxTTSEvent

    An event class for responding to transcription and other events from the TTS engine.
    
    @category{tts}
 */

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_STARTED, 6900)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_PAUSED, 6901)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_RESUMED, 6902)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_ABORTED, 6903)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_USER_ABORTED, 6904)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_COMPLETED, 6905)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_TTS_TRANSCRIPTION, 6906)
END_DECLARE_EVENT_TYPES()

class wxTTSEvent: public wxCommandEvent
{
public:
    wxTTSEvent() {}
    wxTTSEvent(const wxTTSEvent& event) { Copy(event); }
    wxTTSEvent(WXTYPE eventType, int id)
        : wxCommandEvent(eventType, id)
    {
    }

public:

    void Copy(const wxTTSEvent& event)
    {
        SetEventObject(event.GetEventObject());
        SetEventType(event.GetEventType());
        SetTimestamp(event.GetTimestamp());
        SetId(event.GetId());
        Skip(event.GetSkipped());
        m_propagationLevel = event.m_propagationLevel;
        m_callbackUserData = event.m_callbackUserData;
        m_isCommandEvent = event.m_isCommandEvent;
        m_cmdString = event.m_cmdString;
        m_commandInt = event.m_commandInt;
        m_extraLong = event.m_extraLong;
        m_clientData = event.m_clientData;
        m_clientObject = event.m_clientObject;

        m_transcriptionElements = event.m_transcriptionElements;
    }
    void operator=(const wxTTSEvent& event)
    {
        Copy(event);
    }

    virtual wxEvent *Clone() const { return new wxTTSEvent(*this); }

    wxTTSTranscriptionElements& GetTranscriptionElements() { return m_transcriptionElements; }
    const wxTTSTranscriptionElements& GetTranscriptionElements() const { return m_transcriptionElements; }
    void SetTranscriptionElements(const wxTTSTranscriptionElements& elements) { m_transcriptionElements = elements; }

protected:

    DECLARE_DYNAMIC_CLASS(wxTTSEvent)

    wxTTSTranscriptionElements m_transcriptionElements;
};

typedef void (wxEvtHandler::*wxTTSEventFunction)(wxTTSEvent&);

#define wxTTSEventHandler(func) \
    (wxObjectEventFunction)(wxEventFunction)wxStaticCastEvent(wxTTSEventFunction, &func)

#define EVT_TTS_STARTED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_STARTED, id, wxTTSEventHandler(fn))
#define EVT_TTS_PAUSED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_PAUSED, id, wxTTSEventHandler(fn))
#define EVT_TTS_RESUMED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_RESUMED, id, wxTTSEventHandler(fn))
#define EVT_TTS_ABORTED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_ABORTED, id, wxTTSEventHandler(fn))
#define EVT_TTS_USER_ABORTED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_USER_ABORTED, id, wxTTSEventHandler(fn))
#define EVT_TTS_COMPLETED(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_COMPLETED, id, wxTTSEventHandler(fn))
#define EVT_TTS_TRANSCRIPTION(id, fn) \
    wx__DECLARE_EVT1(wxEVT_COMMAND_TTS_TRANSCRIPTION, id, wxTTSEventHandler(fn))

/**
    @class wxTTSHandler
    
    A base class for implementing a driver for a particular speech engine.

    @category{tts}
 */

class wxTTSHandler: public wxEvtHandler
{    
    DECLARE_CLASS( wxTTSHandler )

public:
// Constructors

    wxTTSHandler(const wxString& id = wxEmptyString, const wxString& displayName = wxEmptyString);
    ~wxTTSHandler();

// Operations

    /// Initialize the engine. Can call multiple times.
    virtual bool Initialize() { return true; }

    /// Clean up the engine. Can call multiple times.
    virtual bool Uninitialize() { return true; }

    /// Speak the text
    virtual bool Speak(const wxString& text, int options = wxTTS_SPEAK_ASYNC) = 0;

    /// Speak the file
    virtual bool SpeakFile(const wxString& filename, int options = wxTTS_SPEAK_ASYNC, const wxString& waveFilename = wxEmptyString) = 0;

    /// Is it speaking?
    virtual bool IsSpeaking() const = 0;

    /// Is it speaking?
    virtual bool IsPaused() const { return false; }

    /// Stop speaking
    virtual bool Stop() = 0;

    /// Pause
    virtual bool Pause() { return false; }

    /// Pause
    virtual bool Resume() { return false; }

    /// Skip forward or backward the given number of items. A positive value skips forward,
    /// and a negative value skips back. A value of zero skips to the start of the item.
    /// itemType may be ignored by some or all engines.
    virtual bool Skip(int WXUNUSED(toSkip), wxTTSSkipType WXUNUSED(itemType) = wxTTS_SkipSentence) { return false; }

    /// Can we skip right now?
    virtual bool CanSkip() const { return false; }

    /// Does this handler have the specified capability?
    virtual bool HasCapability(wxTTSCapability capability) const = 0;

    /// Can these two voices be used together? Pass an empty string to the voice parameters
    /// to find out whether the engine in general supports simultaneous voices. Pass voice names
    /// to find out if these voices can be used simultaneously, when using the given engine.
    /// The voice names can be the same.
    virtual bool VoicesAreCompatible(const wxString& WXUNUSED(voice1), const wxString& WXUNUSED(voice2)) const { return true; }

    /// For when the handler is using an external command,
    /// deal with input from command
    virtual bool ProcessInput() { return true; }

    /// Get last command, if using external command
    virtual wxString GetLastCommand() const { return wxEmptyString; }

    /// Edit properties, if indicated by the wxTTS_CAP_EDIT_PROPERTIES capability.
    /// The new properties are placed back in the info object or set in the speech engine.
    virtual bool EditProperties(wxWindow* parent, wxTTSSpeechSettingsInfo& info) { return false; }

    /// Set a property
    virtual void SetProperty(const wxTTSProperty& property);
    virtual void SetProperty(const wxString& name, const wxString& value);
    virtual void SetProperty(const wxString& name, const wxString& value, const wxArrayString& choices);
    virtual void SetProperty(const wxString& name, long value);
    virtual void SetProperty(const wxString& name, int value);
    virtual void SetProperty(const wxString& name, bool value);
    virtual void SetProperty(const wxVariant& value);

    /// Get a property
    virtual wxTTSProperty GetProperty(const wxString& name) const;

    /// Get a property value variant
    virtual wxVariant GetPropertyValue(const wxString& name) const;

    /// Get a string property value
    virtual wxString GetPropertyString(const wxString& name) const;

    /// Get a long property value
    virtual long GetPropertyLong(const wxString& name) const;

    /// Get a double property value
    virtual double GetPropertyDouble(const wxString& name) const;

    /// Get a bool property value
    virtual bool GetPropertyBool(const wxString& name) const;

    /// Does this property exist?
    virtual bool HasProperty(const wxString& name) const;

    /// Get current properties - doesn't necessarily mean they're all supported
    virtual wxArrayString EnumerateProperties() const;

    /// Get property count
    virtual int GetPropertyCount() const { return (int) m_properties.GetCount(); }

    /// Get property
    virtual wxTTSProperty GetProperty(size_t i) const;

    /// Get properties
    virtual const wxTTSProperties& GetProperties() const { return m_properties; }
    virtual wxTTSProperties& GetProperties() { return m_properties; }

    /// Set/get the program location
    virtual void SetProgramLocation(const wxString& location) { SetProperty(wxTTS_PROP_PROGRAM_LOCATION, location); }
    virtual wxString GetProgramLocation() const { return GetPropertyString(wxTTS_PROP_PROGRAM_LOCATION); }

    /// Set/get the program location
    virtual void SetDataLocation(const wxString& location) { SetProperty(wxTTS_PROP_DATA_LOCATION, location); }
    virtual wxString GetDataLocation() const { return GetPropertyString(wxTTS_PROP_DATA_LOCATION); }

    /// Set/get the voice
    virtual void SetVoice(const wxString& voice) { SetProperty(wxTTS_PROP_VOICE, voice); }
    virtual wxString GetVoice() const { return GetPropertyString(wxTTS_PROP_VOICE); }

    /// Get the default voice
    virtual wxString GetDefaultVoice() const = 0;

    /// Get a list of the available voices
    virtual wxArrayString GetAvailableVoices() const = 0;

    /// Get a list of the available voice variants
    virtual wxArrayString GetAvailableVoiceVariants() const { return wxArrayString(); }

    /// Get a list of the available vocal gestures, and their English descriptions.
    virtual wxArrayString GetAvailableVocalGestures(wxArrayString& descriptions) const { return wxArrayString(); }

    /// Get a list of the available emotions
    virtual wxArrayString GetAvailableEmotions() const { return wxArrayString(); }

    /// Set/get the voice variant
    virtual void SetVoiceVariant(const wxString& variant) { SetProperty(wxTTS_PROP_VOICE_VARIANT, variant); }
    virtual wxString GetVoiceVariant() const { return GetPropertyString(wxTTS_PROP_VOICE_VARIANT); }

    /// Get the default voice variant
    virtual wxString GetDefaultVoiceVariant() const = 0;

    /// Get the comma-separated supported phoneme alphabets. They may be patterns with wildcards.
    virtual wxString GetSupportedAlphabets() const { return wxEmptyString; }

    /// Find a voice name by other attributes
    virtual wxString FindVoice(const wxString& gender, const wxString& age, const wxString& language, const wxString& accent) const { return wxEmptyString; }

    /// Set/get the speed
    virtual void SetSpeed(int speed, wxTTSQuantityType quantity = wxTTS_NATIVE);
    virtual int GetSpeed(wxTTSQuantityType quantity = wxTTS_NATIVE) const;
    virtual int GetMinSpeed() const = 0;
    virtual int GetMaxSpeed() const = 0;
    virtual int GetDefaultSpeed() const;

    /// Set/get the volume
    virtual void SetVolume(int vol, wxTTSQuantityType quantity = wxTTS_NATIVE);
    virtual int GetVolume(wxTTSQuantityType quantity = wxTTS_NATIVE) const;
    virtual int GetMinVolume() const = 0;
    virtual int GetMaxVolume() const = 0;
    virtual int GetDefaultVolume() const;

    /// Set/get the pitch
    virtual void SetPitch(int pitch, wxTTSQuantityType quantity = wxTTS_NATIVE);
    virtual int GetPitch(wxTTSQuantityType quantity = wxTTS_NATIVE) const;
    virtual int GetMinPitch() const = 0;
    virtual int GetMaxPitch() const = 0;
    virtual int GetDefaultPitch() const;

    /// Emit any tags that are needed to implement global speed, volume, pitch etc.
    /// This can be used by code that writes SSML and other formats.
    virtual wxString EmitGlobalVoiceCharacteristicsTags(bool WXUNUSED(start)) const { return wxEmptyString; }

    /// Set/get the error code
    void SetErrorCode(int errorCode) { m_errorCode = errorCode; }
    int GetErrorCode() const { return m_errorCode; }

    /// Set/get a pointer to the parent text to speech object
    void SetTextToSpeechObject(wxTextToSpeech* tts) { m_textToSpeech = tts; }
    wxTextToSpeech* GetTextToSpeechObject() const { return m_textToSpeech; }

    /// Set/get the handler id
    void SetId(const wxString& id) { m_id = id; }
    wxString GetId() const { return m_id; }

    /// Set/get the handler display name
    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    /// Set/get the handler description
    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    /// Member initialisation
    void Init();

    /// Set/get initialized status
    bool GetInitialized() const { return m_isInitialized; }
    void SetInitialized(bool init) { m_isInitialized = init; }

    /// Set/get speak options
    int GetOptions() const { return m_options; }
    void SetOptions(int options) { m_options = options; }

    /// Delete temporary file
    void DeleteTempFile();

    /// Helpers
    static int PercentToNativeValue(int value, int minValue, int maxValue);
    static int NativeValueToPercent(int value, int minValue, int maxValue);

    /// Create transformation options from handler's properties
    virtual int CreateTransformerOptions(int mandatoryOptions = 0) const;

    /// Do the transformation
    wxString DoTransformation(const wxString& originalFilename, int transformationFlags);

    /// Get pronunciation table
    wxTTSTransformer* GetTransformer() const;

    /// Describe important capabilities
    virtual void DescribeCapabilities(wxArrayString& names, wxArrayString& values);
    virtual wxString DescribeCapabilities();

protected:
    int                 m_errorCode;
    int                 m_options;
    wxString            m_tempFilename;     // Temp name when applying transformations
    wxString            m_id;               // The identifier for this handler
    wxString            m_displayName;      // Display name for this handler
    wxString            m_description;      // Description for this handler
    wxTextToSpeech*     m_textToSpeech;
    wxTTSProperties     m_properties;
    bool                m_isInitialized;
};

/**
    @class wxTTSSpeechSettingsInfo

    Stores global speech settings.
    
    @category{tts}
 */

class wxTTSSpeechSettingsInfo
{
public:
    wxTTSSpeechSettingsInfo() { Init(); }

    void Init();
    void Copy(const wxTTSSpeechSettingsInfo& info);
    void operator=(const wxTTSSpeechSettingsInfo& info) { Copy(info); }

    /// Apply the settings to the text to speech object
    bool ApplySettings();

    bool Apply(wxTextToSpeech& speech, wxString& err) const;

    /// Merge settings if available
    bool Merge(const wxTTSSpeechSettingsInfo& info);

    int                 m_speed, m_volume, m_pitch;
    wxString            m_engine, m_voice, m_voiceVariant, m_testText, m_inputFormat;
    wxTextToSpeech*     m_speech;
};

#endif
    // _WX_TTS_
