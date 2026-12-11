/////////////////////////////////////////////////////////////////////////////
// Name:        tts/tts_lexicon.h
// Purpose:     Classes for manipulating lexical information.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-02
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _TTS_LEXICON_H_
#define _TTS_LEXICON_H_

/*
 * Includes
 */

#include "wx/variant.h"
#include "wx/dynarray.h"
#include "wx/hashmap.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxDataStreamHelper;
class wxXmlNode;

WX_DECLARE_OBJARRAY(wxVariant, wxTTSVariantArray);

/*
 * Styles and types
 */


/**
    @class wxTTSLexiconEntryData
    
    A class representing a phoneme or grapheme in a lexical entry.

    @category{tts}
 */

class wxTTSLexiconEntryData: public wxObject
{    
public:
// Constructors

    wxTTSLexiconEntryData() { Init(); }
    wxTTSLexiconEntryData(const wxString& value) { Init(); m_value = value; }
    wxTTSLexiconEntryData(const wxTTSLexiconEntryData& data) { Copy(data); }

// Operations

    void operator=(const wxTTSLexiconEntryData& data) { Copy(data); }
    bool operator==(const wxTTSLexiconEntryData& data) const;

    void Init();
    void Copy(const wxTTSLexiconEntryData& data);
    
    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    wxTTSVariantArray& GetAttributes() { return m_attributes; }
    const wxTTSVariantArray& GetAttributes() const { return m_attributes; }

    const wxString& GetValue() const { return m_value; }
    void SetValue(const wxString& value) { m_value = value; }

    const wxString& GetComments() const { return m_comments; }
    void SetComments(const wxString& comments) { m_comments = comments; }

public:

    wxString            m_value;
    wxString            m_comments;
    wxTTSVariantArray   m_attributes;
};

WX_DECLARE_OBJARRAY(wxTTSLexiconEntryData, wxTTSLexiconEntryDataArray);

/**
    @class wxTTSLexiconEntryPhoneme
    
    A class representing a set of phoneme alternatives, in different alphabets.
    There may still be several wxTTSLexiconEntryPhoneme objects in an entry,
    representing different, distinct pronunciations as opposed to different
    ways of specifying a pronunciation.

    @category{tts}
 */

class wxTTSLexiconEntryPhoneme: public wxObject
{    
public:
// Constructors

    wxTTSLexiconEntryPhoneme() { Init(); }
    wxTTSLexiconEntryPhoneme(const wxTTSLexiconEntryPhoneme& data) { Copy(data); }

// Operations

    void operator=(const wxTTSLexiconEntryPhoneme& data) { Copy(data); }
    bool operator==(const wxTTSLexiconEntryPhoneme& data) const;

    void Init();
    void Copy(const wxTTSLexiconEntryPhoneme& data);
    
    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Different ways of specifying the same pronunciation, with different alphabets.
    /// The alphabet is specified in the datum's attributes, using "alphabet".
    wxTTSLexiconEntryDataArray& GetPhonemeAlternatives() { return m_phonemeAlternatives; }
    const wxTTSLexiconEntryDataArray& GetPhonemeAlternatives() const { return m_phonemeAlternatives; }

    /// These are attributes for this pronunciation, as opposed to ways of specifying them.
    wxTTSVariantArray& GetAttributes() { return m_attributes; }
    const wxTTSVariantArray& GetAttributes() const { return m_attributes; }

    /// Find an alternative for the specified alphabet, returning the index or -1.
    int FindAlternative(const wxString& alphabet) const;

    /// Find or create an alternative for the specified alphabet, returning the index.
    int FindOrCreateAlternative(const wxString& alphabet);

    /// Do any of these phoneme alternatives apply to the specified alphabet, which has optional wildcards?
    bool ApplicableToAlphabet(const wxString& alphabet) const;

    /// Does this phoneme alternative apply to the specified alphabet, which has optional wildcards?
    bool ApplicableToAlphabet(const wxString& alphabet, const wxTTSLexiconEntryData& data) const;

protected:

    wxTTSLexiconEntryDataArray  m_phonemeAlternatives;
    wxTTSVariantArray           m_attributes;
};

WX_DECLARE_OBJARRAY(wxTTSLexiconEntryPhoneme, wxTTSLexiconEntryPhonemeArray);

/**
    @class wxTTSLexiconEntry
    
    A class representing a lexicon entry.

    @category{tts}
 */

class wxTTSLexiconEntry: public wxObject
{    
public:
// Constructors

    wxTTSLexiconEntry() { Init(); }
    wxTTSLexiconEntry(const wxTTSLexiconEntry& entry) { Copy(entry); }

// Operations

    void operator=(const wxTTSLexiconEntry& entry) { Copy(entry); }
    bool operator==(const wxTTSLexiconEntry& entry) const;

    void Init();
    void Copy(const wxTTSLexiconEntry& entry);

    wxTTSLexiconEntryDataArray& GetGraphemes() { return m_graphemes; }
    const wxTTSLexiconEntryDataArray& GetGraphemes() const { return m_graphemes; }

    wxTTSLexiconEntryPhonemeArray& GetPhonemes() { return m_phonemes; }
    const wxTTSLexiconEntryPhonemeArray& GetPhonemes() const { return m_phonemes; }

    wxTTSLexiconEntryDataArray& GetAliases() { return m_aliases; }
    const wxTTSLexiconEntryDataArray& GetAliases() const { return m_aliases; }
    
    wxTTSVariantArray& GetAttributes() { return m_attributes; }
    const wxTTSVariantArray& GetAttributes() const { return m_attributes; }

    const wxString& GetExample() const { return m_example; }
    void SetExample(const wxString& example) { m_example = example; }

    int FindGrapheme(const wxString& grapheme) const;

    wxString GetKeyGrapheme() const;

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Do any of these phonemes apply to the specified alphabet, which has optional wildcards?
    bool PhonemesApplicableToAlphabet(const wxString& alphabet) const;

    /// Convert the first alias, if any, to be a sounds-like 'alphabet' entry
    bool ConvertAliasToSoundalike(wxTTSLexiconEntryPhoneme& phoneme);

    /// Convert a sounds-like 'alphabet' entry to the first (or specified) alias
    bool ConvertSoundalikeToAlias(wxTTSLexiconEntryPhoneme& phoneme, int aliasIdx = -1);

public:

    wxTTSLexiconEntryDataArray      m_graphemes; // The text
    wxTTSLexiconEntryPhonemeArray   m_phonemes; // The pronunciations. There may be several ways of saying the same grapheme.
    wxTTSLexiconEntryDataArray      m_aliases; // Grapheme aliases
    wxTTSVariantArray               m_attributes; // Any attributes such as role
    wxString                        m_example; // An example of usage
    wxString                        m_comments; // Comments for this phoneme
};

WX_DECLARE_OBJARRAY(wxTTSLexiconEntry, wxTTSLexiconEntryArray);

/**
    @class wxTTSLexiconProperties
    
    A class representing a lexicon's properties.

    @category{tts}
 */

class wxTTSLexiconProperties
{    
public:
// Constructors

    wxTTSLexiconProperties() { Init(); }
    wxTTSLexiconProperties(const wxTTSLexiconProperties& properties) { Copy(properties); }

// Operations

    void operator=(const wxTTSLexiconProperties& properties) { Copy(properties); }
    bool operator==(const wxTTSLexiconProperties& properties) const;

    void Init();
    void Copy(const wxTTSLexiconProperties& properties);

    wxTTSVariantArray& GetAttributes() { return m_attributes; }
    const wxTTSVariantArray& GetAttributes() const { return m_attributes; }
    
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// File as written to Epub
    const wxString& GetFilename() const { return m_filename; }
    void SetFilename(const wxString& filename) { m_filename = filename; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    const wxString& GetLanguage() const { return m_language; }
    void SetLanguage(const wxString& lang) { m_language = lang; }

    const wxString& GetAlphabet() const { return m_alphabet; }
    void SetAlphabet(const wxString& alphabet) { m_alphabet = alphabet; }

    const wxString& GetNamespaces() const { return m_namespaces; }
    void SetNamespaces(const wxString& namespaces) { m_namespaces = namespaces; }

    const wxString& GetMeta() const { return m_meta; }
    void SetMeta(const wxString& meta) { m_meta = meta; }

    const wxString& GetMetadata() const { return m_metaData; }
    void SetMetadata(const wxString& metaData) { m_metaData = metaData; }

public:
    
    wxTTSVariantArray       m_attributes;
    wxString                m_name;
    wxString                m_description;
    wxString                m_filename;
    wxString                m_language;
    wxString                m_alphabet;
    wxString                m_namespaces;
    wxString                m_meta;
    wxString                m_metaData;
};

/**
    @class wxTTSLexicon
    
    A class representing a lexicon.

    @category{tts}
 */

WX_DECLARE_STRING_HASH_MAP(int, wxTTSLexiconHashMap);

class wxTTSLexicon: public wxObject
{    
public:
// Constructors

    wxTTSLexicon() { Init(); }
    wxTTSLexicon(const wxTTSLexicon& lexicon) { Copy(lexicon); }

// Operations

    void operator=(const wxTTSLexicon& lexicon) { Copy(lexicon); }
    bool operator==(const wxTTSLexicon& lexicon) const;

    void Init();
    void Copy(const wxTTSLexicon& lexicon);

    wxTTSLexiconEntryArray& GetEntries() { return m_entries; }
    const wxTTSLexiconEntryArray& GetEntries() const { return m_entries; }

    int FindEntryByGrapheme(const wxString& grapheme) const;

    /// Compiles the hash map.
    bool CompileHashMap();

    /// Is there a valid hash map?
    bool IsHashMapOK() const;

    /// Get the entry index for a grapheme, or -1 if none.
    int GetHash(const wxString& grapheme) const;

    static int SortCmp(wxTTSLexiconEntry** item1, wxTTSLexiconEntry** item2);
    void Sort();
    
    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream, bool clearEntries = true);

    bool LoadFromPLS(const wxString& filename, bool clearEntries = true);
    bool LoadFromPLS(wxInputStream& stream, bool clearEntries = true);

    bool SaveToPLS(const wxString& filename, const wxString& alphabet = wxT("*"));
    bool SaveToPLS(wxOutputStream& stream, const wxString& alphabet = wxT("*"));

    bool LoadFromCereProcLexicon(const wxString& filename, const wxString& alphabet, const wxString& language, bool clearEntries = true);

    /// Pass wildcards or exact string for alphabet to extract relevant phonemes.
    bool SaveToCereProcLexicon(const wxString& filename, const wxString& alphabet = wxT("*cerevoice*"));
    bool SaveToCereProcLexicon(wxOutputStream& stream, const wxString& alphabet = wxT("*cerevoice*"));

    bool LoadFromCereProcAbbreviations(const wxString& filename, const wxString& alphabet, const wxString& language, bool clearEntries = true);

    /// Pass wildcards or exact string for alphabet to extract relevant phonemes.
    bool SaveToCereProcAbbreviations(const wxString& filename, const wxString& alphabet = wxT("*cerevoice*"));
    bool SaveToCereProcAbbreviations(wxOutputStream& stream, const wxString& alphabet = wxT("*cerevoice*"));

    /// Load from file using specified name
    bool LoadFile(const wxString& filename, const wxString& typeName, const wxString& alphabet, wxWindow* win, bool clearEntries = true);

    /// Save to file using specified name
    bool SaveFile(const wxString& filename, const wxString& typeName, const wxString& alphabet, wxWindow* win);

    /// Add lexicon name/filter to known lexicon types.
    static void AddLexiconType(const wxString& name, const wxString& filter) { sm_fileTypeNames.Add(name); sm_fileTypeFilters.Add(filter); }
    static int GetLexiconTypeCount() { return sm_fileTypeNames.GetCount(); }
    static wxString GetLexiconTypeName(size_t i) { return sm_fileTypeNames[i]; }
    static wxString GetLexiconTypeFilter(size_t i) { return sm_fileTypeFilters[i]; }
    static const wxArrayString& GetFileTypeNames() { return sm_fileTypeNames; }
    static const wxArrayString& GetFileTypeFilters() { return sm_fileTypeFilters; }
    static void InitLexiconTypes();

    // Attribute array manipulation

    static bool LoadAttributes(wxDataStreamHelper& helper, wxTTSVariantArray& attributes, int attrCount);
    static bool SaveAttributes(wxDataStreamHelper& helper, const wxTTSVariantArray& attributes);

    static int FindAttribute(const wxTTSVariantArray& attributes, const wxString& name);
    static void SetAttribute(wxTTSVariantArray& attributes, const wxString& name, const wxString& value);
    static wxString GetAttribute(const wxTTSVariantArray& attributes, const wxString& name);
    static bool HasAttribute(const wxTTSVariantArray& attributes, const wxString& name);
    static void RemoveAttribute(wxTTSVariantArray& attributes, const wxString& name);
    static bool AttributesEq(const wxTTSVariantArray& attr1, const wxTTSVariantArray& attr2);

    /// Convert to valid HTML/XML
    static void ConvertTextToHTML(wxString& text);

    /// Get the child text.
    static wxString GetChildText(wxXmlNode* node);

    /// Tokenize a string into arrays of words and whitespace/punctuation, so
    /// we can look at the words but also preserve whitespace/punctuation.
    /// Type members are 1 for word, 0 for punctuation/whitespace.
    static bool Tokenize(const wxString& text, wxArrayString& tokens, wxArrayInt& types);

    /// Helpers
    static bool IsWhitespace(const wxChar& ch);
    static bool IsDelimiter(const wxChar& ch);
    // Is this character within the word?
    static bool IsCharacterWithinWord(const wxString& ch, const wxString& text, int i);

    const wxTTSLexiconProperties& GetProperties() const { return m_properties; }
    wxTTSLexiconProperties& GetProperties() { return m_properties; }
    void SetProperties(const wxTTSLexiconProperties& properties) { m_properties = properties; }

    /// Returns the hash map.
    wxTTSLexiconHashMap& GetHashMap() { return m_hashMap; }

    /// Clears the lexicon
    void Clear() { m_entries.Clear(); m_hashMap.clear(); }

public:

    wxTTSLexiconProperties  m_properties;
    wxTTSLexiconEntryArray  m_entries;
    wxTTSLexiconHashMap     m_hashMap;

    static wxArrayString    sm_fileTypeNames;
    static wxArrayString    sm_fileTypeFilters;
};

WX_DECLARE_OBJARRAY(wxTTSLexicon, wxTTSLexiconArray);
WX_DEFINE_ARRAY_PTR(wxTTSLexicon*, wxTTSLexiconPtrArray);

/**
    @class wxTTSLexicons
    
    A class representing a set of lexicons.

    @category{tts}
 */

class wxTTSLexicons: public wxObject
{    
public:
// Constructors

    wxTTSLexicons() { Init(); }
    wxTTSLexicons(const wxTTSLexicons& lexicons) { Copy(lexicons); }

// Operations

    void operator=(const wxTTSLexicons& lexicons) { Copy(lexicons); }
    bool operator==(const wxTTSLexicons& lexicons) const;

    void Init();
    void Copy(const wxTTSLexicons& lexicons);

    const wxTTSLexiconArray& GetLexicons() const { return m_lexicons; }
    wxTTSLexiconArray& GetLexicons() { return m_lexicons; }

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

protected:
    
    wxTTSLexiconArray       m_lexicons;
};

/**
    @class wxTTSAlphabetPhone
    
    A class representing a phone in an alphabet, for use within a table
    allowing interactive selection of phones.

    @category{tts}
 */

class wxTTSAlphabetPhone: public wxObject
{    
public:
// Constructors

    wxTTSAlphabetPhone() { Init(); }
    wxTTSAlphabetPhone(const wxTTSAlphabetPhone& phone) { Copy(phone); }
    wxTTSAlphabetPhone(const wxString& phone, const wxString& descr)
    { m_phone = phone; m_description = descr; }

// Operations

    void operator=(const wxTTSAlphabetPhone& phone) { Copy(phone); }
    bool operator==(const wxTTSAlphabetPhone& phone) const;

    void Init() {}
    void Copy(const wxTTSAlphabetPhone& phone);
    
    //bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    //bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

public:

    wxString            m_phone;
    wxString            m_description;
    wxString            m_exampleWord;
    wxString            m_examplePronunciation;
    wxString            m_language; // language(s) for examples
    wxTTSVariantArray   m_attributes; // can store equivalents as name="alphabet", value="phone"
};

WX_DECLARE_OBJARRAY(wxTTSAlphabetPhone, wxTTSAlphabetPhoneArray);

/**
    @class wxTTSAlphabet
    
    A class representing an alphabet, allowing interactive selection of phones.

    @category{tts}
 */

class wxTTSAlphabet: public wxObject
{    
public:
// Constructors

    wxTTSAlphabet() { Init(); }
    wxTTSAlphabet(const wxTTSAlphabet& alphabet) { Copy(alphabet); }

// Operations

    void operator=(const wxTTSAlphabet& alphabet) { Copy(alphabet); }
    bool operator==(const wxTTSAlphabet& alphabet) const;

    void Init() {}
    void Copy(const wxTTSAlphabet& alphabet);

    void Add(const wxString& phone, const wxString& descr);

    /// Load from XML
    bool LoadXML(const wxString& filename);
    
    //bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    //bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    wxTTSAlphabetPhoneArray& GetPhones() { return m_phones; }
    const wxTTSAlphabetPhoneArray& GetPhones() const { return m_phones; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetAbbreviation() const { return m_abbreviation; }
    void SetAbbreviation(const wxString& abbrev) { m_abbreviation = abbrev; }

    const wxString& GetLanguage() const { return m_language; }
    void SetLanguage(const wxString& lang) { m_language = lang; }

    const wxString& GetVendor() const { return m_vendor; }
    void SetVendor(const wxString& vendor) { m_vendor = vendor; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    const wxString& GetPhoneSeparator() const { return m_phoneSeparator; }
    void SetPhoneSeparator(const wxString& phoneSep) { m_phoneSeparator = phoneSep; }

    const wxString& GetSyllableSeparator() const { return m_syllableSeparator; }
    void SetSyllableSeparator(const wxString& sep) { m_syllableSeparator = sep; }

    const wxString& GetWordSeparator() const { return m_wordSeparator; }
    void SetWordSeparator(const wxString& wordSep) { m_wordSeparator = wordSep; }

    const wxString& GetNoStress() const { return m_noStress; }
    void SetNoStress(const wxString& s) { m_noStress = s; }

    const wxString& GetPrimaryStress() const { return m_primaryStress; }
    void SetPrimaryStress(const wxString& s) { m_primaryStress = s; }

    const wxString& GetSecondaryStress() const { return m_secondaryStress; }
    void SetSecondaryStress(const wxString& s) { m_secondaryStress = s; }

    /// Comma-separated list of alphabets with equivalents supported by this alphabet,
    /// i.e. phones have equivalents attributes.
    const wxString& GetSupportsEquivalents() const { return m_supportsEquivalents; }
    void SetSupportsEquivalents(const wxString& s) { m_supportsEquivalents = s; }

public:

    wxString                m_name;
    wxString                m_abbreviation; // may be same as name if not vendor-specific
    wxString                m_vendor;
    wxString                m_description;
    wxString                m_language; // normalised e.g. fr_FR or fr
    wxString                m_supportsEquivalents;
    wxString                m_phoneSeparator;
    wxString                m_syllableSeparator;
    wxString                m_wordSeparator;
    wxString                m_noStress;
    wxString                m_primaryStress;
    wxString                m_secondaryStress;
    wxTTSAlphabetPhoneArray m_phones;
};

WX_DECLARE_OBJARRAY(wxTTSAlphabet, wxTTSAlphabetArray);

/**
    @class wxTTSAlphabets
    
    A class representing a collection of alphabets, allowing interactive selection of phones.

    @category{tts}
 */

class wxTTSAlphabets: public wxObject
{    
public:
// Constructors

    wxTTSAlphabets() { Init(); }
    wxTTSAlphabets(const wxTTSAlphabets& alphabets) { Copy(alphabets); }

// Operations

    void operator=(const wxTTSAlphabets& alphabets) { Copy(alphabets); }

    void Init() { m_isLoaded = false; }
    void Copy(const wxTTSAlphabets& alphabets);
    
    //bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    //bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    wxTTSAlphabetArray& GetAlphabets() { return m_alphabets; }
    const wxTTSAlphabetArray& GetAlphabets() const { return m_alphabets; }

    /// Find by name and language. If we can't find for a specify language,
    /// strip off specific language variant and try again. Then try "en", then
    /// use first.
    int Find(const wxString& name, const wxString& language) const;

    int DoFind(const wxString& name, const wxString& language) const;

    /// Load XML files from given folder
    bool LoadFromFolder(const wxString& folder);

    /// Load on demand
    bool EnsureLoaded();

    /// Convert a phoneme string from one alphabet to another.
    wxString ConvertPhonemes(const wxString& phonemes, const wxString& alphabetName1, const wxString& alphabetName2,
        const wxString& lang, wxArrayString& untranslated) const;

    /// Find the largest phoneme in the alphabet that matches against this string.
    /// Look in the m_phone field.
    int FindBiggestPhonemeMatchByPhone(const wxString& phonemes, const wxTTSAlphabet& alphabet,
        const wxString& destAlphabetName, wxString& phonemeFound, wxString& phonemeTranslation) const;

    /// Find the largest equivalent phoneme in the alphabet that matches against this string.
    /// Look in the equivalents (m_attributes field)
    int FindBiggestPhonemeMatchByEquivalent(const wxString& phonemes, const wxTTSAlphabet& alphabet, const wxString& equivAlphabet,
        wxString& phonemeFound, wxString& phonemeTranslation) const;

    bool IsLoaded() const { return m_isLoaded; }
    void SetLoaded(bool b) { m_isLoaded = b; }

    const wxString& GetFolder() const { return m_folder; }
    void SetFolder(const wxString& folder) { m_folder = folder; }

public:

    wxTTSAlphabetArray m_alphabets;

    bool                m_isLoaded;
    wxString            m_folder;
};

#endif
    // _TTS_LEXICON_H_

