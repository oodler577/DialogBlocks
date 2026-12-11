/////////////////////////////////////////////////////////////////////////////
// Name:        richtextddb.h
// Purpose:     DTB writer for wxRTC
// Author:      Julian Smart
// Modified by:
// Created:     2015-09-12
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTDTB_H_
#define _WX_RICHTEXTDTB_H_

/*!
 * Includes
 */

#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextssml.h"

#include "epubutils/epub_utils.h"

class wxRichTextHTMLElementTemplate;
class wxRichTextSpecialObject;
class wxTTSLexiconPtrArray;
class wxTextToSpeech;

#define wxRICHTEXT_TYPE_DTB 101

/*!
 @class wxRichTextDTBHandler

 DTB handler.
 
 */

class wxRichTextDTBHandler: public wxRichTextHTMLAdvHandler
{
    DECLARE_DYNAMIC_CLASS(wxRichTextDTBHandler)
public:

    wxRichTextDTBHandler(const wxString& name = wxT("SSML"), const wxString& ext = wxT("ssml"), int type = wxRICHTEXT_TYPE_SSML);
    ~wxRichTextDTBHandler();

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
    virtual bool OutputBuffer(wxRichTextBuffer* buffer, /* wxOutputStream& stream, */ wxTextOutputStream& str);

    /// Write an object
    virtual bool OutputObject(int phaseNo, wxRichTextObject* obj, wxRichTextBuffer* buffer, wxRichTextParagraphLayoutBox& container,
                   wxTextOutputStream& str, int& paragraphCount, wxList& processedObject, wxRichTextHTMLContainerData& containerData,
                   int level);

    /// Begin paragraph formatting
    virtual void BeginParagraphFormatting(wxRichTextObject* obj, wxString& divOrP, const wxString& containerId, wxRichTextParagraph* para, const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& str,
        wxAutomaticStylesHelper& helper, bool& endExtraDiv, wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData);

    /// End paragraph formatting
    virtual void EndParagraphFormatting(wxRichTextObject* obj, const wxString& divOrP,
        const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
        wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData);

    /// Called before paragraph is emitted
    virtual void BeforeParagraph(wxRichTextObject* obj, const wxString& divOrP,
        const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
        wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData);
    
    /// Called after paragraph is emitted
    virtual void AfterParagraph(wxRichTextObject* obj, const wxString& divOrP,
        const wxTextAttrEx& currentStyle, const wxTextAttrEx& thisStyle, wxTextOutputStream& stream,
        wxRichTextHTMLParagraphOutputData& paraData, wxRichTextHTMLContainerData& containerData);


    /// Output and style a piece of text, to str
    void ProcessText(wxString& text, wxRichTextObject* obj, wxTextAttrEx& charStyle,
                     wxTextAttrEx& currentCharStyle, wxTextAttrEx& paraStyle, wxTextOutputStream& str);

    /// Convert to HTML-friendly format
    virtual void ProcessText(wxRichTextObject* obj, wxString& text);

    /// Do lexical substitutions, if any
    virtual void ProcessLexicalSubsitutions(wxRichTextObject* obj, wxString& text);

    /// Find section boundaries
    virtual void FindSectionBoundaries(wxRichTextBuffer* buffer);

    /// Are we emitting XML?
    bool IsXML() const { return true; }

    /// Retrieve relevant speech properties for this object
    bool GetSpeechProperties(wxRichTextObject* obj, wxRichTextSpeechProperties& properties);

    /// Generate code for the given speech properties, for start and end parts.
    bool EmitSpeechProperties(const wxRichTextSpeechProperties& speechProperties, bool start, wxString& str, wxRichTextObject* obj);
    /// Emit bookmark
    bool EmitBookmark(const wxString& id, wxString& str, bool start);

    /// A handler called by richtexthtml_properties.cpp when processing tag such as span, div, etc.
    // wxString GenerateSSMLTagStart(const wxRichTextHTMLElementTemplate* templ, wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer);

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

    /// Various parameters controlling extra text or transformations for clarifying a spoken document.
    const wxRichTextProperties& GetTextEnhancementProperties() const { return m_textEnhancementProperties; }
    wxRichTextProperties& GetTextEnhancementProperties() { return m_textEnhancementProperties; }
    void SetTextEnhancementProperties(const wxRichTextProperties& properties) { m_textEnhancementProperties = properties; }

    /// Is this emulation supported? Pass e.g. say-as, say-as.characters
    bool ShouldEmulate(const wxString& keyword) const;

    /// Overall book metadata
    ebBasicInfo& GetBookMetadata() { return m_bookMetadata; }
    const ebBasicInfo& GetBookMetadata() const { return m_bookMetadata; }
    void SetBookMetadata(const ebBasicInfo& metadata) { m_bookMetadata = metadata; }

// Data members

    int                     m_ignoreText; // If more than zero, suppress the text

    wxString                m_destinationFolder;
    wxArrayString           m_lexiconFiles;
    wxTTSLexiconPtrArray*   m_lexicons;
    bool                    m_replacePronuncicationsInline;
    wxRichTextSpeechPropertiesArray m_speechPropertiesStack;
    wxTextToSpeech*         m_textToSpeech;
    wxArrayString           m_requiredVoices;
    wxRichTextProperties    m_textEnhancementProperties;
    wxString                m_savedText;

    long                    m_frontMatterStartId;
    long                    m_frontMatterEndId;

    long                    m_rearMatterStartId;
    long                    m_rearMatterEndId;

    long                    m_bodyStartId;
    long                    m_bodyEndId;

    ebBasicInfo             m_bookMetadata;
};

#endif
    // _WX_RICHTEXTDTB_H_
