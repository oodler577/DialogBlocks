/////////////////////////////////////////////////////////////////////////////
// Name:        richtextssml.h
// Purpose:     SSML writer for wxRTC
// Author:      Julian Smart
// Modified by:
// Created:     2015-07-20
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTSSML_H_
#define _WX_RICHTEXTSSML_H_

/*!
 * Includes
 */

#include "richtextutils/richtexthtml_adv.h"

class wxRichTextHTMLElementTemplate;
class wxRichTextSpecialObject;
class wxTTSLexiconPtrArray;
class wxTextToSpeech;

#define wxRICHTEXT_TYPE_SSML 100

// Text enhancements for clarifying speech
#define wxSSML_ENH_UNORDERED_LIST_ITEM_PREFIX   wxT("Unordered list item prefix")
#define wxSSML_ENH_ORDERED_LIST_ITEM_PREFIX     wxT("Ordered list item prefix")
#define wxSSML_ENH_USE_IMAGE_ALT_TEXT           wxT("Use image alt text")
#define wxSSML_ENH_USE_TABLE_DESCRIPTION        wxT("Use table descriptions")
#define wxSSML_ENH_TABLE_ROW_PREFIX             wxT("Table row prefix")
#define wxSSML_ENH_TABLE_COLUMN_PREFIX          wxT("Table column prefix")
#define wxSSML_PARAGRAPH_PAUSE_DURATION         wxT("Paragraph pause duration")

// Determines what tags are emulated due to poor synthesizer support.
// Comma-separated.
// (none), (all), say-as, say-as.characters, say-as.date, ...
#define wxSSML_EMULATION_OPTIONS                wxT("Emulation options")

//#define wxSSML_ENH_EXTERNAL_LINK_PREFIX         wxT("External link prefix")
//#define wxSSML_ENH_INTERNAL_LINK_PREFIX         wxT("Internal link prefix")
//#define wxSSML_ENH_EMAIL_ADDRESS_PREFIX         wxT("Email address prefix")

/*!
 @class wxRichTextSpeechProperties

 A class that stores speech properties obtained from tags, attributes and properties,
 stored in a stack to implement SSML/SAPI tags.
 
 */

class wxRichTextSpeechProperties
{
public:

    enum { Voice = 0x0001, Rest = 0x0002, Cue = 0x0004, Pause = 0x0008, Speed = 0x0010, Volume = 0x0020,
           Pitch = 0x0040, Language = 0x0080, Emphasis = 0x0100, Emotion = 0x0200, Phonemes = 0x0400,
           Alphabet = 0x0800, SpeakAs = 0x1000, Variant = 0x2000, Gesture = 0x4000,
           SayAs = 0x8000, SayAsFormat = 0x10000, SayAsDetail = 0x20000, PitchContour = 0x40000,
           Alias = 0x80000, Sentence = 0x100000};

    wxRichTextSpeechProperties() { Init(); }
    wxRichTextSpeechProperties(const wxRichTextSpeechProperties& props) { Copy(props); }

    void Init() { m_flags = 0; m_sentence = false; }
    void Copy(const wxRichTextSpeechProperties& props);
    void operator=(const wxRichTextSpeechProperties& props) { Copy(props); }
    bool operator==(const wxRichTextSpeechProperties& props) const;
    void Merge(const wxRichTextSpeechProperties& props);
    bool IsEmpty() const;

    wxString m_voice;
    wxString m_rest, m_cue, m_pause;
    wxString m_speed, m_volume, m_pitch, m_pitchContour;
    wxString m_language;
    wxString m_emphasis;
    wxString m_emotion;
    wxString m_phonemes;
    wxString m_alphabet;
    wxString m_speakAs; // Epub 3
    wxString m_sayAs, m_sayAsFormat, m_sayAsDetail; // SSML
    wxString m_variant;
    wxString m_gesture;
    wxString m_alias;
    bool m_sentence;

    void SetFlags(int flags) { m_flags = flags; }
    int GetFlags() const { return m_flags; }

    bool Has(int i) const { return (m_flags & i) == i; }
    void SetFlag(int i) { m_flags = m_flags|i; }
    void RemoveFlag(int i) { m_flags = m_flags&~i; }

    int m_flags;
};

WX_DECLARE_OBJARRAY(wxRichTextSpeechProperties, wxRichTextSpeechPropertiesArray);

/*!
 @class wxRichTextSSMLHandler

 SSML (and SAPI) handler.
 
 */

class wxRichTextSSMLHandler: public wxRichTextHTMLAdvHandler
{
    DECLARE_DYNAMIC_CLASS(wxRichTextSSMLHandler)
public:

    enum { Format_Unknown = 0, Format_SSML = 1, Format_HTML = 2, Format_SAPI = 3, Format_Text = 4, Format_AppleSpeech = 5 };

    wxRichTextSSMLHandler(const wxString& name = wxT("SSML"), const wxString& ext = wxT("ssml"), int type = wxRICHTEXT_TYPE_SSML);
    ~wxRichTextSSMLHandler();

    void Init();

    void Reset();

    /// Can we save using this handler?
    virtual bool CanSave() const { return true; }

    /// Can we load using this handler?
    virtual bool CanLoad() const { return false; }

    /// Can we handle this filename (if using files)? By default, checks the extension.
    virtual bool CanHandle(const wxString& filename) const;

// Accessors and operations unique to this handler

    // Save to a text stream
    bool SaveTextStream(wxRichTextBuffer *buffer, wxTextOutputStream& str);

    /// Can we use named entities? Not in HTML5/XML... HTML5 does not include a DTD reference in the doctype statement.
    virtual bool CanUseNamedEntities() const;

public:

// Implementation

    virtual bool DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream);

    /// Generates an SSML/SAPI header
    wxString GenerateHeader() const;

    // Generates an SSML/SAPI footer
    wxString GenerateFooter() const;

    /// Output the buffer
    bool OutputBuffer(wxRichTextBuffer* buffer, /* wxOutputStream& stream, */ wxTextOutputStream& str);

    /// Output a single container
    bool OutputContainer(wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                                               /* wxOutputStream& stream, */ wxTextOutputStream& str,
                                               int& paragraphCount,
                                               int level);

    /// Write an object
    bool OutputObject(int phaseNo, wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                   wxTextOutputStream& str, int& paragraphCount, wxList& processedObject, wxRichTextHTMLContainerData& containerData,
                   int level);

#ifdef wxHAVE_RICHTEXT2
    /// Outputs a table
    bool OutputTable(wxRichTextBuffer* buffer, wxRichTextTable& table,
                                               wxTextOutputStream& str, int& paragraphCount, int level);

    /// Outputs a box
    bool OutputBox(wxRichTextBuffer* buffer, wxRichTextBox& box,
                                               wxTextOutputStream& str, int& paragraphCount, int level);
#endif

    /// Output and style a piece of text, to str
    void ProcessText(wxString& text, wxRichTextObject* obj, wxTextAttrEx& charStyle,
                     wxTextAttrEx& currentCharStyle, wxTextAttrEx& paraStyle, wxTextOutputStream& str);

    /// Convert to HTML-friendly format
    virtual void ProcessText(wxRichTextObject* obj, wxString& text);

    /// Do lexical substitutions, if any
    virtual void ProcessLexicalSubsitutions(wxRichTextObject* obj, wxString& text);

    /// Are we emitting XML?
    bool IsXML() const { return GetSpeechFormat() == Format_SAPI || GetSpeechFormat() == Format_SSML; }

    /// Output character formatting
    void BeginCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream, bool& inSpan);
    void EndCharacterFormatting(wxRichTextObject* obj, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, const wxTextAttrEx& charStyle, const wxTextAttrEx& paraStyle, wxTextOutputStream& stream, bool inSpan);

    /// Output start/end of URL and bookmark for an object
    void BeginURL(wxRichTextObject* obj, const wxString& url, wxTextOutputStream& str, bool removeTextDecoration = false);
    void EndURL(wxRichTextObject* obj, const wxString& url, wxTextOutputStream& str);

    /// Output paragraph formatting
    void BeginParagraphFormatting(wxRichTextObject* obj, wxString& divOrP,
        wxRichTextParagraph* para, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle,
        wxTextOutputStream& stream, wxAutomaticStylesHelper& helper, bool& endExtraDiv,
        wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData,
        wxRichTextSpeechProperties& speechProperties, int level);

    void EndParagraphFormatting(wxRichTextObject* obj, const wxString& divOrP, const wxTextAttrEx& currentStyle,
        const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
        wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData,
        wxRichTextSpeechProperties& speechProperties, int level);

    /// Retrieve relevant speech properties for this object
    bool GetSpeechProperties(wxRichTextObject* obj, wxRichTextSpeechProperties& properties, bool includingObjectProperties = true);

    /// Generate code for the given speech properties, for start and end parts.
    bool EmitSpeechProperties(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);
    bool EmitSpeechPropertiesSSML(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);
    bool EmitSpeechPropertiesSAPI(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);
    bool EmitSpeechPropertiesText(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);
    bool EmitSpeechPropertiesAppleSpeech(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);

    /// A helper function to get the SSML attributes for the Voice property.
    bool GetSSMLVoiceAttributes(const wxRichTextSpeechProperties& speechProperties, wxArrayString& voiceAttributeNames, wxArrayString& voiceAttributeValues);

    /// Emit bookmark
    bool EmitBookmark(const wxString& id, wxString& str, bool start);

    /// A handler called by richtexthtml_properties.cpp when processing tag such as span, div, etc.
    wxString GenerateSSMLTagStart(const wxRichTextHTMLElementTemplate* templ, wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, bool emitId = true);

    /// Speech format
    int GetSpeechFormat() const { return m_speechFormat; }
    void SetSpeechFormat(int format) { m_speechFormat = format; }

    /// Speech version
    int GetSpeechVersion() const { return m_speechVersion; }
    void SetSpeechVersion(int ver) { m_speechVersion = ver; }

    /// Optional text to speech object so we can query capabilities of the speech engine.
    wxTextToSpeech* GetTextToSpeech() const { return m_textToSpeech; }
    void SetTextToSpeech(wxTextToSpeech* tts) { m_textToSpeech = tts; }

    /// Lexicon files that should be written to the SSML file.
    const wxArrayString& GetLexiconFiles() const { return m_lexiconFiles; }
    void SetLexiconFiles(const wxArrayString& files) { m_lexiconFiles = files; }

    /// Set the lexicons to be used for inline word replacement.
    wxTTSLexiconPtrArray* GetLexicons() const { return m_lexicons; }
    void SetLexicons(wxTTSLexiconPtrArray* lexicons) { m_lexicons = lexicons; }

    /// Determine whether substitutions should be done inline.
    bool GetReplacePronuncicationsInline() const { return m_replacePronuncicationsInline; }
    void SetReplacePronuncicationsInline(bool b) { m_replacePronuncicationsInline = b; }

    void SetDestinationFolder(const wxString& folder) { m_destinationFolder = folder; }
    const wxString& GetDestinationFolder() const { return m_destinationFolder; }

    /// The voices that may need to be loaded to make this SSML file work.
    /// They will be added to list as the code is generated.
    const wxArrayString& GetRequiredVoices() const { return m_requiredVoices; }
    void SetRequiredVoices(const wxArrayString& voices) { m_requiredVoices = voices; }

    /// A stack of speech properties that we can query to see whether we would
    /// be nesting speech properties.
    wxRichTextSpeechPropertiesArray& GetSpeechPropertiesStack() { return m_speechPropertiesStack; }

    /// Is this speech property in the stack?
    bool IsPropertyActive(int speechProperty) const;

    /// If more than zero, suppress any text
    int GetIgnoreText() const { return m_ignoreText; }
    void BeginIgnoreText();
    void EndIgnoreText() { m_ignoreText --; }

    /// 'Ignored' text, that we can process in the end tag
    const wxString& GetSavedText() const { return m_savedText; }
    void SetSavedText(const wxString& text) { m_savedText = text; }

    /// Pause after paragraph in ms for SAPI, which doesn't have a paragraph tag.
    int GetPauseAfterParagraph() const;

#if wxHAVE_RICHTEXT2
    /// Various parameters controlling extra text or transformations for clarifying a spoken document.
    const wxRichTextProperties& GetTextEnhancementProperties() const { return m_textEnhancementProperties; }
    wxRichTextProperties& GetTextEnhancementProperties() { return m_textEnhancementProperties; }
    void SetTextEnhancementProperties(const wxRichTextProperties& properties) { m_textEnhancementProperties = properties; }
#endif

    /// Is this emulation supported? Pass e.g. say-as, say-as.characters
    bool ShouldEmulate(const wxString& keyword) const;

    /// Returns the valid phonemes and alphabets for the given attribute values and
    /// the currently valid alphabets set by the application.
    /// phonemeValue and alphabetValue may contain several comma-separated alternatives each.
    /// This overrides the HTML handler implementation, and adds a layer of processing
    /// that takes into account the selected speech engine.
    virtual bool GetValidPhonemes(const wxString& phonemeValue, const wxString& alphabetValue,
        wxArrayString& phones, wxArrayString& alphabets);

    /// Returns true if this alphabet matches one in the current speech engine.
    static bool MatchesSpeechEngineAlphabets(const wxString& alphabet, wxTextToSpeech* tts);

    /// Find matching actual voice, given specified voice.
    static wxString FindMatchingVoice(const wxString& voice, wxTextToSpeech* tts);

    /// Parse absolute  or relative value
    static bool ParseAbsoluteOrRelativeValue(const wxString& value, bool& isRelative, bool& isPositive, wxString& number, wxString& units);

    /// Split into separate characters
    static wxString SeparateCharacters(const wxString& str);

    /// Convert text as per appropriate say-as mode, and also convert to XML.
    static wxString TransformSayAs(const wxString& text1, const wxString& mode, bool xml = true);

// Data members

    int                     m_speechFormat;
    int                     m_speechVersion; // 10 for SSML 1.0, 11 for SSML 1.1
    int                     m_ignoreText; // If more than zero, suppress the text
    //int                     m_pauseAfterParagraph; // Pause after paragraph for SAPI

    wxString                m_destinationFolder;
    wxArrayString           m_lexiconFiles;
    wxTTSLexiconPtrArray*   m_lexicons;
    bool                    m_replacePronuncicationsInline;
    wxRichTextSpeechPropertiesArray m_speechPropertiesStack;
    wxTextToSpeech*         m_textToSpeech;
    wxArrayString           m_requiredVoices;
#if wxHAVE_RICHTEXT2
    wxRichTextProperties    m_textEnhancementProperties;
#endif
    wxString                m_savedText;
};

#endif
    // _WX_RICHTEXTSSML_H_
