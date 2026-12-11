/////////////////////////////////////////////////////////////////////////////
// Name:        tts/tts_lexicon.cpp
// Purpose:     Classes for manipulating lexical information.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-02
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

#include "wx/filename.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "wx/arrimpl.cpp"
#include "wx/xml/xml.h"

#include "variantutils/variantutils.h"
#include "tts/tts_lexicon.h"
#include "datautils/datautils.h"

WX_DEFINE_OBJARRAY(wxTTSVariantArray);
WX_DEFINE_OBJARRAY(wxTTSLexiconEntryDataArray);
WX_DEFINE_OBJARRAY(wxTTSLexiconEntryPhonemeArray);
WX_DEFINE_OBJARRAY(wxTTSLexiconEntryArray);
WX_DEFINE_OBJARRAY(wxTTSLexiconArray);
WX_DEFINE_OBJARRAY(wxTTSAlphabetPhoneArray);
WX_DEFINE_OBJARRAY(wxTTSAlphabetArray);

#if wxCHECK_VERSION(2,9,0)
#define wxXmlProperty wxXmlAttribute
#endif

bool wxTTSLexiconEntryData::operator==(const wxTTSLexiconEntryData& data) const
{
    if (m_value != data.m_value)
        return false;
    if (m_comments != data.m_comments)
        return false;
    return wxTTSLexicon::AttributesEq(m_attributes, data.m_attributes);
}

void wxTTSLexiconEntryData::Init()
{
}

void wxTTSLexiconEntryData::Copy(const wxTTSLexiconEntryData& data)
{
    m_value = data.m_value;
    m_comments = data.m_comments;
    m_attributes = data.m_attributes;
}

bool wxTTSLexiconEntryData::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(m_value, wxT("value"));
    if (!m_comments.IsEmpty())
        helper.Write(m_comments, wxT("comments"));
    helper.Write((int) m_attributes.GetCount(), wxT("attribute-count"));
    helper.WriteEnd();

    wxTTSLexicon::SaveAttributes(helper, m_attributes);

    return true;
}

bool wxTTSLexiconEntryData::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    int attributeCount = 0;
    wxVariant var;
    wxDataStreamHelper helper(stream, dataStream);
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("value"))
            m_value = var.GetString();
        else if (var.GetName() == wxT("comments"))
            m_comments = var.GetString();
        else if (var.GetName() == wxT("attribute-count"))
            attributeCount = var.GetInteger();
        var.MakeNull();
    }

    wxTTSLexicon::LoadAttributes(helper, m_attributes, attributeCount);
    
    return true;
}

// Phoneme

bool wxTTSLexiconEntryPhoneme::operator==(const wxTTSLexiconEntryPhoneme& data) const
{
    if (!wxTTSLexicon::AttributesEq(m_attributes, data.m_attributes))
        return false;
    if (m_phonemeAlternatives.GetCount() != data.m_phonemeAlternatives.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_phonemeAlternatives.GetCount(); i++)
    {
        if (!(m_phonemeAlternatives[i] == data.m_phonemeAlternatives[i]))
            return false;
    }

    return true;
}

void wxTTSLexiconEntryPhoneme::Init()
{
}

void wxTTSLexiconEntryPhoneme::Copy(const wxTTSLexiconEntryPhoneme& data)
{
    m_phonemeAlternatives = data.m_phonemeAlternatives;
    m_attributes = data.m_attributes;
}

bool wxTTSLexiconEntryPhoneme::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_phonemeAlternatives.GetCount(), wxT("data-count"));
    helper.Write((int) m_attributes.GetCount(), wxT("attribute-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_phonemeAlternatives.GetCount(); i++)
    {
        m_phonemeAlternatives[i].Save(stream, dataStream);
    }

    wxTTSLexicon::SaveAttributes(helper, m_attributes);

    return true;
}

bool wxTTSLexiconEntryPhoneme::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    int attributeCount = 0, dataCount = 0;
    wxVariant var;
    wxDataStreamHelper helper(stream, dataStream);
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("attribute-count"))
            attributeCount = var.GetInteger();
        else if (var.GetName() == wxT("data-count"))
            dataCount = var.GetInteger();
        var.MakeNull();
    }

    m_phonemeAlternatives.Clear();
    int i;
    for (i = 0; i < dataCount; i++)
    {
        wxTTSLexiconEntryData data;
        data.Load(stream, dataStream);
        m_phonemeAlternatives.Add(data);
    }

    wxTTSLexicon::LoadAttributes(helper, m_attributes, attributeCount);
    
    return true;
}

// Find an alternative for the specified alphabet, returning the index or -1.
int wxTTSLexiconEntryPhoneme::FindAlternative(const wxString& alphabet) const
{
    size_t i;
    for (i = 0; i < m_phonemeAlternatives.GetCount(); i++)
    {
        const wxTTSLexiconEntryData& data = GetPhonemeAlternatives()[i];
        wxString alphabetValue = wxTTSLexicon::GetAttribute(data.GetAttributes(), wxT("alphabet"));
        if (alphabetValue == alphabet)
        {
            return (int) i;
        }
    }
    return wxNOT_FOUND;
}

// Find or create an alternative for the specified alphabet, returning the index.
int wxTTSLexiconEntryPhoneme::FindOrCreateAlternative(const wxString& alphabet)
{
    size_t i;
    for (i = 0; i < m_phonemeAlternatives.GetCount(); i++)
    {
        const wxTTSLexiconEntryData& data = GetPhonemeAlternatives()[i];
        wxString alphabetValue = wxTTSLexicon::GetAttribute(data.GetAttributes(), wxT("alphabet"));
        if (alphabetValue == alphabet)
        {
            return (int) i;
        }
    }
    wxTTSLexiconEntryData data;
    wxTTSLexicon::SetAttribute(data.GetAttributes(), wxT("alphabet"), alphabet);
    m_phonemeAlternatives.Add(data);
    return (m_phonemeAlternatives.GetCount()-1);
}

// Does this phoneme alternative apply to the specified alphabet, which has optional wildcards?
bool wxTTSLexiconEntryPhoneme::ApplicableToAlphabet(const wxString& alphabet, const wxTTSLexiconEntryData& data) const
{
    wxString alphabetValue = wxTTSLexicon::GetAttribute(data.GetAttributes(), wxT("alphabet"));
    if (alphabet == alphabetValue)
        return true;

    wxStringMatch match(alphabet, wxT(","), true /* ignore spaces */);
    return match.Matches(alphabetValue);
}

// Do any of these phonemes apply to the specified alphabet, which has optional wildcards?
bool wxTTSLexiconEntryPhoneme::ApplicableToAlphabet(const wxString& alphabet) const
{
    size_t i;
    for (i = 0; i < m_phonemeAlternatives.GetCount(); i++)
    {
        const wxTTSLexiconEntryData& data = GetPhonemeAlternatives()[i];
        if (ApplicableToAlphabet(alphabet, data))
            return true;
    }
    return false;
}

bool wxTTSLexiconEntry::operator==(const wxTTSLexiconEntry& entry) const
{
    if (m_example != entry.m_example)
        return false;

    if (m_comments != entry.m_comments)
        return false;

    if (m_graphemes.GetCount() != entry.m_graphemes.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_graphemes.GetCount(); i++)
    {
        if (!(m_graphemes[i] == entry.m_graphemes[i]))
            return false;
    }

    if (m_phonemes.GetCount() != entry.m_phonemes.GetCount())
        return false;
    for (i = 0; i < m_phonemes.GetCount(); i++)
    {
        if (!(m_phonemes[i] == entry.m_phonemes[i]))
            return false;
    }

    if (m_aliases.GetCount() != entry.m_aliases.GetCount())
        return false;
    for (i = 0; i < m_aliases.GetCount(); i++)
    {
        if (!(m_aliases[i] == entry.m_aliases[i]))
            return false;
    }

    return wxTTSLexicon::AttributesEq(m_attributes, entry.m_attributes);
}

void wxTTSLexiconEntry::Init()
{
}

void wxTTSLexiconEntry::Copy(const wxTTSLexiconEntry& entry)
{
    m_graphemes = entry.m_graphemes;
    m_phonemes = entry.m_phonemes;
    m_aliases = entry.m_aliases;
    m_attributes = entry.m_attributes;
    m_example = entry.m_example;
    m_comments = entry.m_comments;
}

bool wxTTSLexiconEntry::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_graphemes.GetCount(), wxT("grapheme-count"));
    helper.Write((int) m_phonemes.GetCount(), wxT("phoneme-count"));
    helper.Write((int) m_aliases.GetCount(), wxT("alias-count"));
    helper.Write((int) m_attributes.GetCount(), wxT("attribute-count"));
    if (!m_example.IsEmpty())
        helper.Write(m_example, wxT("example"));
    if (!m_comments.IsEmpty())
        helper.Write(m_comments, wxT("comments"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_graphemes.GetCount(); i++)
        m_graphemes[i].Save(stream, dataStream);
    for (i = 0; i < m_phonemes.GetCount(); i++)
        m_phonemes[i].Save(stream, dataStream);
    for (i = 0; i < m_aliases.GetCount(); i++)
        m_aliases[i].Save(stream, dataStream);

    wxTTSLexicon::SaveAttributes(helper, m_attributes);

    return true;
}

bool wxTTSLexiconEntry::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    int attributeCount = 0, graphemeCount = 0, phonemeCount = 0, aliasCount = 0;
    wxVariant var;
    wxDataStreamHelper helper(stream, dataStream);
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("grapheme-count"))
            graphemeCount = var.GetInteger();
        else if (var.GetName() == wxT("phoneme-count"))
            phonemeCount = var.GetInteger();
        else if (var.GetName() == wxT("alias-count"))
            aliasCount = var.GetInteger();
        else if (var.GetName() == wxT("attribute-count"))
            attributeCount = var.GetInteger();
        else if (var.GetName() == wxT("example"))
            m_example = var.GetString();
        else if (var.GetName() == wxT("comments"))
            m_comments = var.GetString();
        var.MakeNull();
    }

    m_graphemes.Clear();
    int i;
    for (i = 0; i < graphemeCount; i++)
    {
        wxTTSLexiconEntryData data;
        data.Load(stream, dataStream);
        m_graphemes.Add(data);
    }

    m_phonemes.Clear();
    for (i = 0; i < phonemeCount; i++)
    {
        wxTTSLexiconEntryPhoneme data;
        data.Load(stream, dataStream);
        m_phonemes.Add(data);
    }

    m_aliases.Clear();
    for (i = 0; i < aliasCount; i++)
    {
        wxTTSLexiconEntryData data;
        data.Load(stream, dataStream);
        m_aliases.Add(data);
    }

    wxTTSLexicon::LoadAttributes(helper, m_attributes, attributeCount);
    
    return true;
}

// Convert the first alias, if any, to be a sounds-like 'alphabet' entry
bool wxTTSLexiconEntry::ConvertAliasToSoundalike(wxTTSLexiconEntryPhoneme& phoneme)
{
    if (m_aliases.GetCount() > 0)
    {
        wxString alias = m_aliases[0].GetValue();
        if (!alias.IsEmpty())
        {
            int idx = phoneme.FindOrCreateAlternative(wxT("sounds-like"));
            phoneme.GetPhonemeAlternatives()[idx].SetValue(alias);
            return true;
        }
    }
    return false;
}

// Convert a sounds-like 'alphabet' entry to the first alias
bool wxTTSLexiconEntry::ConvertSoundalikeToAlias(wxTTSLexiconEntryPhoneme& phoneme, int aliasIdx)
{
    int idx = phoneme.FindOrCreateAlternative(wxT("sounds-like"));
    if (idx != wxNOT_FOUND)
    {
        const wxTTSLexiconEntryData& data = phoneme.GetPhonemeAlternatives()[idx];
        if (data.GetValue().IsEmpty())
        {
            if (aliasIdx != -1)
                m_aliases.RemoveAt(aliasIdx);
            else if (m_aliases.GetCount() > 0)
                m_aliases.RemoveAt(0);
            phoneme.GetPhonemeAlternatives().RemoveAt(idx);
            return true;
        }
        else if (!data.GetValue().IsEmpty())
        {
            if (m_aliases.GetCount() > 0)
            {
                if (aliasIdx != -1)
                    m_aliases[aliasIdx].SetValue(data.GetValue());
                else
                    m_aliases[0].SetValue(data.GetValue());
                phoneme.GetPhonemeAlternatives().RemoveAt(idx);
                return true;
            }
            else
            {
                wxTTSLexiconEntryData aliasData;
                aliasData.SetValue(data.GetValue());
                m_aliases.Add(aliasData);
                phoneme.GetPhonemeAlternatives().RemoveAt(idx);
                return true;
            }
        }
    }
    return false;
}

// Do any of these phonemes apply to the specified alphabet, which has optional wildcards?
bool wxTTSLexiconEntry::PhonemesApplicableToAlphabet(const wxString& alphabet) const
{
    size_t i;
    for (i = 0; i < m_phonemes.GetCount(); i++)
    {
        if (m_phonemes[i].ApplicableToAlphabet(alphabet))
            return true;
    }
    return false;
}

int wxTTSLexiconEntry::FindGrapheme(const wxString& grapheme) const
{
    size_t i;
    for (i = 0; i < GetGraphemes().GetCount(); i++)
    {
        const wxTTSLexiconEntryData& data = GetGraphemes()[i];
        if (data.GetValue().Lower() == grapheme.Lower())
            return (int) i;
    }
    return -1;
}

wxString wxTTSLexiconEntry::GetKeyGrapheme() const
{
    if (GetGraphemes().GetCount() > 0)
        return GetGraphemes()[0].GetValue();
    else
        return wxEmptyString;
}

bool wxTTSLexiconProperties::operator==(const wxTTSLexiconProperties& properties) const
{
    if (!wxTTSLexicon::AttributesEq(m_attributes, properties.m_attributes))
        return false;

    if (!(m_name == properties.m_name &&
          m_description == properties.m_description &&
          m_filename == properties.m_filename &&
          m_language == properties.m_language &&
          m_namespaces == properties.m_namespaces &&
          m_meta == properties.m_meta &&
          m_metaData == properties.m_metaData &&
          m_alphabet == properties.m_alphabet))
          return false;

    return true;
}

void wxTTSLexiconProperties::Init()
{
}

void wxTTSLexiconProperties::Copy(const wxTTSLexiconProperties& properties)
{
    m_attributes = properties.m_attributes;
    m_name = properties.m_name;
    m_description = properties.m_description;
    m_filename = properties.m_filename;
    m_language = properties.m_language;
    m_alphabet = properties.m_alphabet;
    m_namespaces = properties.m_namespaces;
    m_meta = properties.m_meta;
    m_metaData = properties.m_metaData;
}

wxArrayString wxTTSLexicon::sm_fileTypeNames;
wxArrayString wxTTSLexicon::sm_fileTypeFilters;

bool wxTTSLexicon::operator==(const wxTTSLexicon& lexicon) const
{
    if (!(m_properties == lexicon.m_properties))
        return false;

    if (m_entries.GetCount() != lexicon.m_entries.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        if (!(m_entries[i] == lexicon.m_entries[i]))
            return false;
    }

    return true;
}

void wxTTSLexicon::Init()
{
}

void wxTTSLexicon::InitLexiconTypes()
{
    if (GetLexiconTypeCount() > 0)
        return;

    AddLexiconType(wxTRANSLATE("PLS Lexicon"), wxT("PLS Lexicon (*.pls)|*.pls"));
    AddLexiconType(wxTRANSLATE("CereVoice Lexicon"), wxT("CereVoice Lexicon (*.lex)|*.lex"));
    AddLexiconType(wxTRANSLATE("CereVoice Abbreviations"), wxT("CereVoice Abbreviations (*.txt)|*.txt"));
}

void wxTTSLexicon::Copy(const wxTTSLexicon& lexicon)
{
    m_entries = lexicon.m_entries;
    m_properties = lexicon.m_properties;
}

bool wxTTSLexicon::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(GetProperties().GetName(), wxT("name"));
    helper.Write(GetProperties().GetDescription(), wxT("description"));
    helper.Write(GetProperties().GetFilename(), wxT("filename"));
    helper.Write(GetProperties().GetAlphabet(), wxT("alphabet"));
    helper.Write(GetProperties().GetLanguage(), wxT("language"));
    helper.Write(GetProperties().GetNamespaces(), wxT("namespaces"));
    helper.Write((int) m_entries.GetCount(), wxT("entry-count"));
    helper.Write((int) GetProperties().GetAttributes().GetCount(), wxT("attribute-count"));
    helper.WriteEnd();

    wxTTSLexicon::SaveAttributes(helper, GetProperties().GetAttributes());

    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
        m_entries[i].Save(stream, dataStream);

    return true;
}

bool wxTTSLexicon::Load(wxInputStream& stream, wxDataInputStream& dataStream, bool clearEntries)
{
    int attributeCount = 0, entryCount = 0;
    wxVariant var;
    wxDataStreamHelper helper(stream, dataStream);
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("entry-count"))
            entryCount = var.GetInteger();
        else if (var.GetName() == wxT("attribute-count"))
            attributeCount = var.GetInteger();
        else if (var.GetName() == wxT("name"))
            m_properties.SetName(var.GetString());
        else if (var.GetName() == wxT("description"))
            m_properties.SetDescription(var.GetString());
        else if (var.GetName() == wxT("filename"))
            m_properties.SetFilename(var.GetString());
        else if (var.GetName() == wxT("language"))
            m_properties.SetLanguage(var.GetString());
        else if (var.GetName() == wxT("alphabet"))
            m_properties.SetAlphabet(var.GetString());
        else if (var.GetName() == wxT("namespaces"))
            m_properties.SetNamespaces(var.GetString());
        var.MakeNull();
    }

    wxTTSLexicon::LoadAttributes(helper, GetProperties().GetAttributes(), attributeCount);
    
    if (clearEntries)
        m_entries.Clear();

    int i;
    for (i = 0; i < entryCount; i++)
    {
        wxTTSLexiconEntry entry;
        entry.Load(stream, dataStream);
        m_entries.Add(entry);
    }

    return true;
}

bool wxTTSLexicon::LoadAttributes(wxDataStreamHelper& helper, wxTTSVariantArray& attributes, int attrCount)
{
    attributes.Clear();
    wxVariant var;

    int i;
    for (i = 0; i < attrCount; i++)
    {
        helper.Read(var);
        attributes.Add(var);
        var.MakeNull();
    }
    return true;
}

bool wxTTSLexicon::SaveAttributes(wxDataStreamHelper& helper, const wxTTSVariantArray& attributes)
{
    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
    {
        helper.Write(attributes[i]);
    }
    return true;
}

void wxTTSLexicon::SetAttribute(wxTTSVariantArray& attributes, const wxString& name, const wxString& value)
{
    int idx = FindAttribute(attributes, name);
    if (idx == wxNOT_FOUND)
        attributes.Add(wxVariant(value, name));
    else
        attributes[idx] = value;
}

int wxTTSLexicon::FindAttribute(const wxTTSVariantArray& attributes, const wxString& name)
{
    size_t i;
    for (i = 0; i < attributes.GetCount(); i++)
        if (attributes[i].GetName() == name)
            return (int) i;

    return -1;
}

wxString wxTTSLexicon::GetAttribute(const wxTTSVariantArray& attributes, const wxString& name)
{
    int idx = FindAttribute(attributes, name);
    if (idx != wxNOT_FOUND)
        return attributes[idx].MakeString();
    else
        return wxEmptyString;
}

bool wxTTSLexicon::HasAttribute(const wxTTSVariantArray& attributes, const wxString& name)
{
   return FindAttribute(attributes, name) != wxNOT_FOUND;
}

void wxTTSLexicon::RemoveAttribute(wxTTSVariantArray& attributes, const wxString& name)
{
    int idx = FindAttribute(attributes, name);
    if (idx != wxNOT_FOUND)
        attributes.RemoveAt(idx);
}

bool wxTTSLexicon::AttributesEq(const wxTTSVariantArray& attr1, const wxTTSVariantArray& attr2)
{
    if (attr1.GetCount() != attr2.GetCount())
        return false;
    size_t i;
    for (i = 0; i < attr1.GetCount(); i++)
        if (!(attr1[i] == attr2[i]))
            return false;
    return true;
}

// Convert to valid HTML/XML
void wxTTSLexicon::ConvertTextToHTML(wxString& text)
{
    text.Replace(wxT("&"), wxT("&amp;"));
    text.Replace(wxT("<"), wxT("&lt;"));
    text.Replace(wxT(">"), wxT("&gt;"));
}

// Compiles the hash map.
bool wxTTSLexicon::CompileHashMap()
{
    m_hashMap.clear();
    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        const wxTTSLexiconEntry& entry = m_entries[i];
        size_t j;
        for (j = 0; j < entry.GetGraphemes().GetCount(); j++)
        {
            m_hashMap[entry.GetGraphemes()[j].GetValue().Lower()] = (int) i;
        }
    }

    return true;
}

// Is there a valid hash map?
bool wxTTSLexicon::IsHashMapOK() const
{
    return !m_hashMap.empty();
}

// Get the entry index for a grapheme, or -1 if none.
int wxTTSLexicon::GetHash(const wxString& grapheme) const
{
    wxTTSLexiconHashMap::const_iterator it = m_hashMap.find(grapheme);
    if (it != m_hashMap.end())
    {
        int idx = it->second;
        return idx;
    }
    return -1;
}

bool wxTTSLexicon::IsWhitespace(const wxChar& ch)
{
    return (ch == wxT(' ') || ch == wxT('\n') || ch == wxT('\r') || ch == wxT('\t'));
}

bool wxTTSLexicon::IsDelimiter(const wxChar& ch)
{
    return (IsWhitespace(ch) ||
           !wxIsalnum(ch) // Is this Unicode-friendly?
           );
}

// Is this character within the word?
bool wxTTSLexicon::IsCharacterWithinWord(const wxString& ch, const wxString& text, int i)
{
    int len = text.Length();
    return (text[i] == ch && (i > 0 && i < (len-1)) && !IsDelimiter(text[i-1]) && !IsDelimiter(text[i+1]));
}

// Tokenize a string into arrays of words and whitespace/punctuation, so
// we can look at the words but also preserve whitespace/punctuation.
// Type members are 1 for word, 0 for punctuation/whitespace.
bool wxTTSLexicon::Tokenize(const wxString& text, wxArrayString& tokens, wxArrayInt& types)
{
    int i = 0;
    int len = text.Length();
    wxString currentWord;
    while (i < len)
    {
        while (i < len && IsDelimiter(text[i]))
        {
            currentWord += text[i];
            i ++;
        }

        if (!currentWord.IsEmpty())
        {
            tokens.Add(currentWord);
            types.Add(0);
            currentWord.clear();
        }

        if (i < len)
        {
            wxString word;
            while (i < len && (IsCharacterWithinWord(wxT('-'), text, i) ||
                               IsCharacterWithinWord(wxT('.'), text, i) ||
                               !IsDelimiter(text[i])))
            {
                word += text[i];
                i ++;
            }

            if (!word.IsEmpty())
            {
                tokens.Add(word);
                types.Add(1);
            }
        }
    }

    return true;
}

bool wxTTSLexicon::LoadFromPLS(const wxString& filename, bool clearEntries)
{
    wxFileInputStream stream(filename);
    if (stream.IsOk())
        return LoadFromPLS(stream, clearEntries);
    return false;
}

bool wxTTSLexicon::LoadFromPLS(wxInputStream& stream, bool clearEntries)
{
    wxXmlDocument doc;
    if (doc.Load(stream) && doc.GetRoot())
    {
        if (clearEntries)
            m_entries.Clear();
        m_properties.m_namespaces = wxEmptyString;
        m_properties.m_meta = wxEmptyString;
        m_properties.m_metaData = wxEmptyString;
#if wxCHECK_VERSION(2,9,0)
        wxXmlProperty* prop = doc.GetRoot()->GetAttributes();
#else
        wxXmlProperty* prop = doc.GetRoot()->GetProperties();
#endif
        while (prop)
        {
            if (prop->GetName() == wxT("version"))
            {
            }
            else if (prop->GetName() == wxT("alphabet"))
                m_properties.m_alphabet = prop->GetValue();
            else if (prop->GetName() == wxT("xml:lang"))
                m_properties.m_language = prop->GetValue();
            else
            {
                if (!m_properties.m_namespaces.IsEmpty())
                    m_properties.m_namespaces << wxT(" ");
                m_properties.m_namespaces << prop->GetName() << wxT("=\"") << prop->GetValue() << wxT("\"");
            }

            prop = prop->GetNext();
        }

        wxXmlNode* node = doc.GetRoot()->GetChildren();
        while (node)
        {
            if (node->GetName() == wxT("meta"))
            {
#if wxCHECK_VERSION(2,9,0)
                wxXmlProperty* prop = node->GetAttributes();
#else
                wxXmlProperty* prop = node->GetProperties();
#endif
                while (prop)
                {
                    if (!m_properties.m_meta.IsEmpty())
                        m_properties.m_meta << wxT(" ");
                    m_properties.m_meta << prop->GetName() << wxT("=\"") << prop->GetValue() << wxT("\"");

                    prop = prop->GetNext();
                }
            }
            else if (node->GetName() == wxT("metadata"))
            {
                // TODO
            }
            else if (node->GetName() == wxT("lexeme"))
            {
                wxTTSLexiconEntry entry;
                wxString role = node->GetAttribute(wxT("role"), wxEmptyString);
                if (!role.IsEmpty())
                    wxTTSLexicon::SetAttribute(entry.GetAttributes(), wxT("role"), role);

                wxString id = node->GetAttribute(wxT("xml:id"), wxEmptyString);
                if (!id.IsEmpty())
                    wxTTSLexicon::SetAttribute(entry.GetAttributes(), wxT("id"), role);

                wxXmlNode* lexemeNode = node->GetChildren();
                while (lexemeNode)
                {
                    if (lexemeNode->GetName() == wxT("grapheme"))
                    {
                        wxTTSLexiconEntryData data;
                        wxString content = GetChildText(lexemeNode);
                        data.SetValue(content);

                        // Try to find any comments
                        wxXmlNode* commentNode = lexemeNode->GetChildren();
                        while (commentNode)
                        {
                            if (commentNode->GetType() == wxXML_COMMENT_NODE)
                            {
                                if (!data.m_comments.IsEmpty())
                                    data.m_comments << wxT(" ");
                                data.m_comments = GetChildText(commentNode);
                            }
                            commentNode = commentNode->GetNext();
                        }
                        entry.GetGraphemes().Add(data);
                    }
                    else if (lexemeNode->GetName() == wxT("phoneme"))
                    {
                        // Assume there are no alphabet alternatives within a single phoneme definition,
                        // since there's no way of representing this in PLS.
                        wxTTSLexiconEntryPhoneme phoneme;
                        wxTTSLexiconEntryData data;
                        wxString prefer = lexemeNode->GetAttribute(wxT("prefer"), wxEmptyString);
                        wxString alphabet = lexemeNode->GetAttribute(wxT("alphabet"), wxEmptyString);
                        if (alphabet.IsEmpty())
                            alphabet = m_properties.m_alphabet;
                        if (alphabet.IsEmpty())
                            alphabet = wxT("unknown");
                        
                        data.SetValue(GetChildText(lexemeNode));
                        wxTTSLexicon::SetAttribute(data.GetAttributes(), wxT("alphabet"), alphabet);

                        if (!prefer.IsEmpty())
                            wxTTSLexicon::SetAttribute(phoneme.GetAttributes(), wxT("prefer"), wxT("true"));

                        // Try to find any comments
                        wxXmlNode* commentNode = lexemeNode->GetChildren();
                        while (commentNode)
                        {
                            if (commentNode->GetType() == wxXML_COMMENT_NODE)
                            {
                                if (!data.m_comments.IsEmpty())
                                    data.m_comments << wxT(" ");
                                data.m_comments = GetChildText(commentNode);
                            }
                            commentNode = commentNode->GetNext();
                        }

                        phoneme.GetPhonemeAlternatives().Add(data);
                        entry.GetPhonemes().Add(phoneme);
                    }
                    else if (lexemeNode->GetName() == wxT("alias"))
                    {
                        wxTTSLexiconEntryData data;
                        wxString content = GetChildText(lexemeNode);
                        data.SetValue(content);

                        // Try to find any comments
                        wxXmlNode* commentNode = lexemeNode->GetChildren();
                        while (commentNode)
                        {
                            if (commentNode->GetType() == wxXML_COMMENT_NODE)
                            {
                                if (!data.m_comments.IsEmpty())
                                    data.m_comments << wxT(" ");
                                data.m_comments = GetChildText(commentNode);
                            }
                            commentNode = commentNode->GetNext();
                        }

                        entry.GetAliases().Add(data);
                    }
                    else if (lexemeNode->GetName() == wxT("example"))
                    {
                        wxString content = GetChildText(lexemeNode);
                        if (!entry.m_example.IsEmpty())
                            entry.m_example << wxT(" ");
                        entry.m_example << content;
                    }
                    else if (lexemeNode->GetType() == wxXML_COMMENT_NODE)
                    {
                        wxString content = GetChildText(lexemeNode);
                        if (!entry.m_comments.IsEmpty())
                            entry.m_comments << wxT(" ");
                        entry.m_comments << content;
                    }
                    lexemeNode = lexemeNode->GetNext();
                }
                m_entries.Add(entry);
            }
            node = node->GetNext();
        }

        return true;
    }
    return false;
}

wxString wxTTSLexicon::GetChildText(wxXmlNode* node)
{
    wxString value;
    if (node)
    {
        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            if (child->GetType() == wxXML_TEXT_NODE)
                value += child->GetContent();
            child = child->GetNext();
        }
    }
    value.Trim(true); value.Trim(false);
    return value;
}

bool wxTTSLexicon::SaveToPLS(const wxString& filename, const wxString& alphabet)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return SaveToPLS(stream, alphabet);
    return false;
}

bool wxTTSLexicon::SaveToPLS(wxOutputStream& stream, const wxString& alphabet)
{
    wxTextOutputStream textStream(stream);
    textStream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    textStream << wxT("<lexicon version=\"1.0\"");
    if (m_properties.m_namespaces.IsEmpty())
        textStream << wxT(" xmlns=\"http://www.w3.org/2005/01/pronunciation-lexicon\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xsi:schemaLocation=\"http://www.w3.org/2005/01/pronunciation-lexicon http://www.w3.org/TR/2007/CR-pronunciation-lexicon-20071212/pls.xsd\"");
    else
        textStream << wxT(" ") << m_properties.m_namespaces;

    wxString alphabetToUse = m_properties.m_alphabet;
    if (!alphabet.IsEmpty() && alphabet.Find(wxT('*')) == wxNOT_FOUND && alphabet.Find(wxT('?')) && alphabet.Find(wxT(',')) == wxNOT_FOUND)
        alphabetToUse = alphabet;

    if (!alphabetToUse.IsEmpty())
        textStream << wxT(" alphabet=\"") << alphabetToUse << wxT("\"");
    if (!m_properties.m_language.IsEmpty())
        textStream << wxT(" xml:lang=\"") << m_properties.m_language << wxT("\"");
    textStream << wxT(">\n");
    if (!m_properties.m_meta.IsEmpty())
        textStream << m_properties.m_meta << wxT("\n");
    if (!m_properties.m_metaData.IsEmpty())
        textStream << m_properties.m_metaData << wxT("\n");

    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        const wxTTSLexiconEntry& entry = m_entries[i];

        // Only output a lexeme if there are aliases or at least one phoneme alternative that matches
        // our specified alphabet.
        if (entry.GetAliases().GetCount() > 0 || entry.PhonemesApplicableToAlphabet(alphabet))
        {
            textStream << wxT("  <lexeme");

            wxString role = wxTTSLexicon::GetAttribute(entry.GetAttributes(), wxT("role"));
            wxString id = wxTTSLexicon::GetAttribute(entry.GetAttributes(), wxT("xml:id"));

            if (!role.IsEmpty())
                textStream << wxT(" role=\"") << role << wxT("\"");
            if (!id.IsEmpty())
                textStream << wxT(" xml:id=\"") << id << wxT("\"");
            textStream << wxT(">\n");

            size_t j;
            for (j = 0; j < entry.GetGraphemes().GetCount(); j++)
            {
                wxString text = entry.GetGraphemes()[j].GetValue();
                ConvertTextToHTML(text);
                textStream << wxT("    <grapheme>") << text << wxT("</grapheme>\n");
            }

            for (j = 0; j < entry.GetPhonemes().GetCount(); j++)
            {
                const wxTTSLexiconEntryPhoneme& phoneme = entry.GetPhonemes()[j];

                size_t p;
                for (p = 0; p < phoneme.GetPhonemeAlternatives().GetCount(); p++)
                {
                    const wxTTSLexiconEntryData& alternative = phoneme.GetPhonemeAlternatives()[j];
                    wxString thisAlphabet = wxTTSLexicon::GetAttribute(alternative.GetAttributes(), wxT("alphabet"));

                    if (phoneme.ApplicableToAlphabet(alphabet, alternative))
                    {
                        wxString text = alternative.GetValue();
                        ConvertTextToHTML(text);

                        textStream << wxT("    <phoneme");

                        // Only need to write the alphabet if it's different from the main one.
                        if (!thisAlphabet.IsEmpty() && thisAlphabet != alphabetToUse)
                            textStream << wxT(" alphabet=\"") << alphabet << wxT("\"");
                        bool prefer = (wxTTSLexicon::GetAttribute(phoneme.GetAttributes(), wxT("prefer")) == wxT("true"));
                        if (prefer)
                            textStream << wxT(" prefer=\"true\"");

                        textStream << wxT(">") << text << wxT("</phoneme>\n");
                    }
                }
            }

            for (j = 0; j < entry.GetAliases().GetCount(); j++)
            {
                // TODO: 'prefer' attribute, which we don't have an editor for currently.
                // Could perhaps use first in list.
                wxString text = entry.GetAliases()[j].GetValue();
                ConvertTextToHTML(text);
                textStream << wxT("    <alias>") << text << wxT("</alias>\n");
            }

            if (!entry.m_comments.IsEmpty())
            {
                wxString text = entry.m_comments;
                ConvertTextToHTML(text);
                textStream << wxT("    <!-- ") << text << wxT(" -->\n");
            }

            if (!entry.m_example.IsEmpty())
            {
                wxString text = entry.m_example;
                ConvertTextToHTML(text);
                textStream << wxT("    <example>") << text << wxT("</example>\n");
            }

            textStream << wxT("  </lexeme>\n");
        }
    }

    textStream << wxT("</lexicon>\n");

    return true;
}

bool wxTTSLexicon::LoadFromCereProcLexicon(const wxString& filename, const wxString& alphabet, const wxString& language, bool clearEntries)
{
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        if (clearEntries)
            m_entries.Clear();

        // NB no language, alphabet name in file. Assume English, cereproc-rp.
        m_properties.m_language = language;
        m_properties.m_alphabet = alphabet;

        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            wxArrayString fields = DataUtilities::StringToArray(textFile.GetLine(i), wxT(" "));
            if (fields.GetCount() > 1)
            {
                wxTTSLexiconEntry entry;
                wxTTSLexiconEntryPhoneme phoneme;
                wxTTSLexiconEntryData pData, gData;

                wxTTSLexicon::SetAttribute(pData.GetAttributes(), wxT("alphabet"), alphabet);
                pData.SetValue(fields[0]);
                phoneme.GetPhonemeAlternatives().Add(pData);

                gData.SetValue(fields[1]);
                entry.GetGraphemes().Add(gData);
                entry.GetPhonemes().Add(phoneme);

                m_entries.Add(entry);
            }
        }
        return true;
    }
    return false;
}

bool wxTTSLexicon::SaveToCereProcLexicon(const wxString& filename, const wxString& alphabet)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return SaveToCereProcLexicon(stream, alphabet);
    return false;
}

bool wxTTSLexicon::SaveToCereProcLexicon(wxOutputStream& stream, const wxString& alphabet)
{
    wxTextOutputStream textStream(stream);
    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        const wxTTSLexiconEntry& entry(m_entries[i]);
        size_t j;
        for (j = 0; j < entry.GetPhonemes().GetCount(); j++)
        {
            const wxTTSLexiconEntryPhoneme& phoneme(entry.GetPhonemes()[j]);
            size_t k;
            for (k = 0; k < phoneme.GetPhonemeAlternatives().GetCount(); k++)
            {
                const wxTTSLexiconEntryData& data(phoneme.GetPhonemeAlternatives()[k]);
                wxString alpha = wxTTSLexicon::GetAttribute(data.GetAttributes(), wxT("alphabet"));

                if ((alpha == alphabet) || (alphabet.Find(wxT('*')) != wxNOT_FOUND && alpha.Matches(alphabet)))
                {
                    if (entry.GetGraphemes().GetCount() > 0)
                    {
                        wxString grapheme = entry.GetGraphemes()[0].GetValue();
                        if (grapheme.Find(wxT(' ')) == wxNOT_FOUND)
                            textStream << grapheme.Lower() << wxT(" ") << data.GetValue() << wxT("\n");
                    }
                }
            }
        }
    }

    return true;
}

bool wxTTSLexicon::LoadFromCereProcAbbreviations(const wxString& filename, const wxString& alphabet, const wxString& language, bool clearEntries)
{
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        if (clearEntries)
            m_entries.Clear();

        // NB no language, alphabet name in file. Assume English, cereproc-rp.
        m_properties.m_language = language;
        m_properties.m_alphabet = alphabet;

        wxChar sep = wxT(' ');

        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            wxString text = textFile.GetLine(i);
            wxString abbrev = text.BeforeFirst(sep);

            text = text.AfterFirst(sep);
            text.Trim(false);

            wxString breakStr = text.BeforeFirst(sep);
            text = text.AfterFirst(sep);
            text.Trim(false);

            if (!abbrev.IsEmpty() && !breakStr.IsEmpty() && !text.IsEmpty())
            {
                wxTTSLexiconEntry entry;
                wxTTSLexiconEntryData aData, gData;

                gData.SetValue(abbrev);
                entry.GetGraphemes().Add(gData);
                
                aData.SetValue(text);
                entry.GetAliases().Add(aData);

                m_entries.Add(entry);
            }
        }
        return true;
    }
    return false;
}

/// Pass wildcards or exact string for alphabet to extract relevant phonemes.
bool wxTTSLexicon::SaveToCereProcAbbreviations(const wxString& filename, const wxString& alphabet)
{
    wxFileOutputStream stream(filename);
    if (stream.IsOk())
        return SaveToCereProcAbbreviations(stream, alphabet);
    return false;
}

bool wxTTSLexicon::SaveToCereProcAbbreviations(wxOutputStream& stream, const wxString& alphabet)
{
    wxTextOutputStream textStream(stream);
    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        const wxTTSLexiconEntry& entry(m_entries[i]);

        size_t i;
        for (i = 0; i < entry.GetGraphemes().GetCount(); i++)
        {
            wxString text = entry.GetGraphemes()[i].GetValue();
            size_t j;
            for (j = 0; j < entry.GetAliases().GetCount(); j++)
            {
                wxString alias = entry.GetAliases()[j].GetValue();
                textStream << text.Lower() << wxT(" 0 ") << alias << wxT("\n");
            }
        }
    }
    return true;
}

// Load from file using specified name
bool wxTTSLexicon::LoadFile(const wxString& filename, const wxString& typeName, const wxString& alphabet, wxWindow* win, bool clearEntries)
{
    if (typeName == wxT("CereVoice Lexicon"))
    {
        wxString lang = wxT("en");
        return LoadFromCereProcLexicon(filename, alphabet, lang, clearEntries);
    }
    else if (typeName == wxT("CereVoice Abbreviations"))
    {
        wxString lang = wxT("en");
        return LoadFromCereProcAbbreviations(filename, alphabet, lang, clearEntries);
    }
    else if (typeName == wxT("PLS Lexicon"))
    {
        return LoadFromPLS(filename, clearEntries);
    }
    else
        return false;
}

// Save to file using specified name
bool wxTTSLexicon::SaveFile(const wxString& filename, const wxString& typeName, const wxString& alphabet, wxWindow* win)
{
    if (typeName == wxT("CereVoice Lexicon"))
    {
        return SaveToCereProcLexicon(filename, alphabet);
    }
    else if (typeName == wxT("CereVoice Abbreviations"))
    {
        return SaveToCereProcAbbreviations(filename, alphabet);
    }
    else if (typeName == wxT("PLS Lexicon"))
    {
        return SaveToPLS(filename, alphabet);
    }
    else
        return false;
}

int wxTTSLexicon::FindEntryByGrapheme(const wxString& grapheme) const
{
    size_t i;
    for (i = 0; i < m_entries.GetCount(); i++)
    {
        const wxTTSLexiconEntry& entry(m_entries[i]);
        int idx = entry.FindGrapheme(grapheme);
        if (idx != -1)
            return i;
    }
    return -1;
}

int wxTTSLexicon::SortCmp(wxTTSLexiconEntry** item1, wxTTSLexiconEntry** item2)
{
    return (*item1)->GetKeyGrapheme().CmpNoCase((*item2)->GetKeyGrapheme());
}

void wxTTSLexicon::Sort()
{
    m_entries.Sort(SortCmp);
}

bool wxTTSLexicons::operator==(const wxTTSLexicons& lexicons) const
{
    if (m_lexicons.GetCount() != lexicons.m_lexicons.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_lexicons.GetCount(); i++)
    {
        if (!(m_lexicons[i] == lexicons.m_lexicons[i]))
            return false;
    }
    return true;
}

void wxTTSLexicons::Init()
{
}

void wxTTSLexicons::Copy(const wxTTSLexicons& lexicons)
{
    m_lexicons = lexicons.m_lexicons;
}

bool wxTTSLexicons::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_lexicons.GetCount(), wxT("lexicon-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_lexicons.GetCount(); i++)
        m_lexicons[i].Save(stream, dataStream);

    return true;
}

bool wxTTSLexicons::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    int lexiconCount = 0;
    wxVariant var;
    wxDataStreamHelper helper(stream, dataStream);
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("lexicon-count"))
            lexiconCount = var.GetInteger();
        var.MakeNull();
    }

    m_lexicons.Clear();
    int i;
    for (i = 0; i < lexiconCount; i++)
    {
        wxTTSLexicon lexicon;
        lexicon.Load(stream, dataStream);
        m_lexicons.Add(lexicon);
    }

    return true;
}

// wxTTSAlphabetPhone

bool wxTTSAlphabetPhone::operator==(const wxTTSAlphabetPhone& phone) const
{
    return m_phone == phone.m_phone && m_description == phone.m_description &&
        m_exampleWord == phone.m_exampleWord &&
        m_examplePronunciation == phone.m_examplePronunciation &&
        m_language == phone.m_language &&
        wxTTSLexicon::AttributesEq(m_attributes, phone.m_attributes);
}

void wxTTSAlphabetPhone::Copy(const wxTTSAlphabetPhone& phone)
{
    m_phone = phone.m_phone;
    m_description = phone.m_description;
    m_exampleWord = phone.m_exampleWord;
    m_examplePronunciation = phone.m_examplePronunciation;
    m_language = phone.m_language;
    m_attributes = phone.m_attributes;
}

// wxTTSAlphabet

bool wxTTSAlphabet::operator==(const wxTTSAlphabet& alphabet) const
{
    if (!(m_name == alphabet.m_name && m_language == alphabet.m_language && m_abbreviation == alphabet.m_abbreviation &&
          m_vendor == alphabet.m_vendor && m_description == alphabet.m_description &&
          m_phoneSeparator == alphabet.m_phoneSeparator &&
          m_syllableSeparator == alphabet.m_syllableSeparator &&
          m_wordSeparator == alphabet.m_wordSeparator &&
          m_noStress == alphabet.m_noStress &&
          m_primaryStress == alphabet.m_primaryStress &&
          m_secondaryStress == alphabet.m_secondaryStress
         ))
        return false;
    if (m_phones.GetCount() != alphabet.m_phones.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_phones.GetCount(); i++)
        if (!(m_phones[i] == alphabet.m_phones[i]))
            return false;

    return true;
}

void wxTTSAlphabet::Copy(const wxTTSAlphabet& alphabet)
{
    m_phones = alphabet.m_phones;
    m_name = alphabet.m_name;
    m_abbreviation = alphabet.m_abbreviation;
    m_language = alphabet.m_language;
    m_vendor = alphabet.m_vendor;
    m_description = alphabet.m_description;
    m_phoneSeparator = alphabet.m_phoneSeparator;
    m_syllableSeparator = alphabet.m_syllableSeparator;
    m_wordSeparator = alphabet.m_wordSeparator;
    m_noStress = alphabet.m_noStress;
    m_primaryStress = alphabet.m_primaryStress;
    m_secondaryStress = alphabet.m_secondaryStress;
}

void wxTTSAlphabet::Add(const wxString& phone, const wxString& descr)
{
    m_phones.Add(wxTTSAlphabetPhone(phone, descr));
}

/*

XML format for alphabets:

<?xml version="1.0" encoding="UTF8"?>
<alphabet version="1.0" xml:lang="en-US" name="CereVoice" abbreviation="" description="" vendor="CereProc"
 phone-separator="" syllable-separator=""
>

<phone value="" example-word="" example-pronunciation="" description="" equivalents="x-sampa:xyz,sapi:abc"/>

<vocal-gesture name="" description=""/>

</alphabet>

*/

// Load from XML
bool wxTTSAlphabet::LoadXML(const wxString& filename)
{
    m_phones.Clear();

    wxXmlDocument content;
    if (content.Load(filename))
    {
        wxXmlNode* root = content.GetRoot();
        if (!root)
            return false;

        m_name = root->GetAttribute(wxT("name"), wxEmptyString);
        m_abbreviation = root->GetAttribute(wxT("abbreviation"), wxEmptyString);
        m_vendor = root->GetAttribute(wxT("vendor"), wxEmptyString);
        m_language = root->GetAttribute(wxT("language"), wxEmptyString);
        m_description = root->GetAttribute(wxT("description"), wxEmptyString);
        m_supportsEquivalents = root->GetAttribute(wxT("supports-equivalents"), wxEmptyString);

        m_phoneSeparator = root->GetAttribute(wxT("phone-separator"), wxEmptyString);
        m_syllableSeparator = root->GetAttribute(wxT("syllable-separator"), wxEmptyString);
        m_wordSeparator = root->GetAttribute(wxT("word-separator"), wxEmptyString);
        m_noStress = root->GetAttribute(wxT("no-stress"), wxEmptyString);
        m_primaryStress = root->GetAttribute(wxT("primary-stress"), wxEmptyString);
        m_secondaryStress = root->GetAttribute(wxT("secondary-stress"), wxEmptyString);

        for (wxXmlNode* node = root->GetChildren(); node; node = node->GetNext())
        {
            if (node->GetName() == wxT("phone"))
            {
                wxTTSAlphabetPhone phone;
                phone.m_phone = node->GetAttribute(wxT("value"), wxEmptyString);
                phone.m_description = node->GetAttribute(wxT("description"), wxEmptyString);
                phone.m_exampleWord = node->GetAttribute(wxT("example-word"), wxEmptyString);
                phone.m_examplePronunciation = node->GetAttribute(wxT("example-pronunciation"), wxEmptyString);
                phone.m_language = node->GetAttribute(wxT("lang"), wxEmptyString);
                wxString equivalents = node->GetAttribute(wxT("equivalents"), wxEmptyString);
                wxArrayString arr = DataUtilities::StringToArray(equivalents, wxT(","));
                size_t i;
                for (i = 0; i < arr.GetCount(); i++)
                {
                    wxString equivalent = arr[i];
                    if (equivalent.Find(wxT(':')) != wxNOT_FOUND)
                    {
                        wxString alphabet = equivalent.BeforeFirst(wxT(':'));
                        wxString value = equivalent.AfterFirst(wxT(':'));
                        value.Replace(wxT("SPACE"), wxT(" "));
                        value.Replace(wxT("EMPTY"), wxT(""));
                        phone.m_attributes.Add(wxVariant(value, alphabet));
                    }
                }
                m_phones.Add(phone);
            }
        }

        // There may be no phones defined if we simply want to register this as a valid alphabet.
        return true;
    }

    return false;
}

// wxTTSAlphabets

void wxTTSAlphabets::Copy(const wxTTSAlphabets& alphabets)
{
    m_alphabets = alphabets.m_alphabets;
}

// Find by name and language. If we can't find for a specify language,
// strip off specific language variant and try again. Then try "en", then
// use first.
int wxTTSAlphabets::Find(const wxString& name, const wxString& language) const
{
    int idx = DoFind(name, language);
    if (idx != -1)
        return idx;

    if (language.Find(wxT("_")) != wxNOT_FOUND)
    {
        wxString lang = language.BeforeFirst(wxT('_'));
        idx = DoFind(name, language);
        if (idx != -1)
            return idx;
    }

    idx = DoFind(name, wxT("en_GB"));
    if (idx != -1)
        return idx;

    idx = DoFind(name, wxT("en"));
    if (idx != -1)
        return idx;

    return DoFind(name, wxEmptyString);
}

int wxTTSAlphabets::DoFind(const wxString& name, const wxString& language) const
{
    size_t i;
    for (i = 0; i < m_alphabets.GetCount(); i++)
    {
        const wxTTSAlphabet& a(m_alphabets[i]);
        if ((a.GetName() == name || a.GetAbbreviation() == name || a.GetName().Matches(name) || a.GetAbbreviation().Matches(name))
             &&
              (a.GetLanguage() == wxT("*") || a.GetLanguage() == language || language.IsEmpty()))
            return (int) i;
    }
    return -1;
}

// Load XML files from given folder
bool wxTTSAlphabets::LoadFromFolder(const wxString& folder)
{
    if (!wxDirExists(folder))
        return false;

    wxArrayString files;
    wxDir::GetAllFiles(folder, & files, wxT("*.xml"));
    size_t i;
    for (i = 0; i < files.GetCount(); i++)
    {
        wxString filename = files[i];
        wxTTSAlphabet alphabet;
        if (alphabet.LoadXML(filename))
            m_alphabets.Add(alphabet);
    }

    return true;
}

// Load on demand
bool wxTTSAlphabets::EnsureLoaded()
{
    if (!IsLoaded())
    {
        wxASSERT(!m_folder.IsEmpty());
        if (m_folder.IsEmpty() || !wxDirExists(m_folder))
            return false;

        SetLoaded(LoadFromFolder(m_folder));
        return IsLoaded();
    }
    else
        return true;
}

// Convert a phoneme string from one alphabet to another.
wxString wxTTSAlphabets::ConvertPhonemes(const wxString& phonemes, const wxString& alphabetName1, const wxString& alphabetName2, const wxString& lang,
    wxArrayString& untranslated) const
{
    wxString destPhonemes;

    wxASSERT(IsLoaded());

    int alphabetIdx1 = Find(alphabetName1, lang);
    int alphabetIdx2 = Find(alphabetName2, lang);
    if (alphabetIdx1 != -1 && alphabetIdx2 != -1)
    {
        const wxTTSAlphabet& alphabet1 = GetAlphabets()[alphabetIdx1];
        const wxTTSAlphabet& alphabet2 = GetAlphabets()[alphabetIdx2];

        wxArrayString equivs1 = DataUtilities::StringToArray(alphabet1.GetSupportsEquivalents(), wxT(","));
        wxArrayString equivs2 = DataUtilities::StringToArray(alphabet2.GetSupportsEquivalents(), wxT(","));

        const wxTTSAlphabet* alphabetToUse = NULL;
        bool mapDirection = true; // Map from value to equivalent (true) or from an equivalent to the value (false)

        if (equivs1.Index(alphabetName2) != wxNOT_FOUND)
        {
            alphabetToUse = & alphabet1;
            mapDirection = true;
        }
        else if (equivs2.Index(alphabetName1) != wxNOT_FOUND)
        {
            alphabetToUse = & alphabet2;
            mapDirection = false;
        }
        else
            return destPhonemes;

        // TODO: we need to first tokenize the source phonemes, taking into account
        // separators and maybe stress markers

        wxString tokens = phonemes;

        wxString phonemeFound;
        wxString phonemeTranslation;
        while (!tokens.IsEmpty())
        {
            // If we translating from an alphabet with no phone separators, we need
            // to add them explicitly.
            if (!destPhonemes.IsEmpty())
            {
                if (alphabet1.GetPhoneSeparator().IsEmpty())
                    destPhonemes << alphabet2.GetPhoneSeparator();
            }

            phonemeFound = wxEmptyString;
            phonemeTranslation = wxEmptyString;

            int idx = -1;
            if (mapDirection)
            {
                idx = FindBiggestPhonemeMatchByPhone(tokens, * alphabetToUse, alphabetName2, phonemeFound, phonemeTranslation);
            }
            else
            {
                idx = FindBiggestPhonemeMatchByEquivalent(tokens, * alphabetToUse, alphabetName1, phonemeFound, phonemeTranslation);
            }
            // Didn't find anything: move on.
            if (idx == -1 || phonemeFound.Length() == 0)
            {
                untranslated.Add(tokens[0]);
                tokens = tokens.Mid(1);
            }
            else
            {
                tokens = tokens.Mid(phonemeFound.Length());
            }
            destPhonemes += phonemeTranslation;
        }
    }

    return destPhonemes;
}

// Find the largest phoneme in the alphabet that matches against this string.
// Look in the m_phone field.
int wxTTSAlphabets::FindBiggestPhonemeMatchByPhone(const wxString& phonemes, const wxTTSAlphabet& alphabet,
    const wxString& destAlphabetName, wxString& phonemeFound, wxString& phonemeTranslation) const
{
    int len = -1;
    int largestIdx = -1;
    wxString largestPhonemeFound;
    wxString largestPhonemeTranslation;
    size_t i;
    for (i = 0; i < alphabet.GetPhones().GetCount(); i++)
    {
        wxString phone = alphabet.GetPhones()[i].m_phone;
        if ((int) phone.Length() > len && phonemes.Length() >= phone.Length() && phonemes.Mid(0, phone.Length()) == phone)
        {
            wxString equiv = wxTTSLexicon::GetAttribute(alphabet.GetPhones()[i].m_attributes, destAlphabetName);

            len = phone.Length();
            largestPhonemeFound = phone;
            largestPhonemeTranslation = equiv;
            largestIdx = i;
        }
    }
    phonemeFound = largestPhonemeFound;
    phonemeTranslation = largestPhonemeTranslation;
    return largestIdx;
}

// Find the largest equivalent phoneme in the alphabet that matches against this string.
// Look in the equivalents (m_attributes field)
int wxTTSAlphabets::FindBiggestPhonemeMatchByEquivalent(const wxString& phonemes, const wxTTSAlphabet& alphabet, const wxString& equivAlphabet,
        wxString& phonemeFound, wxString& phonemeTranslation) const
{
    int len = -1;
    int largestIdx = -1;
    wxString largestPhonemeFound;
    wxString largestPhonemeTranslation;
    size_t i;
    for (i = 0; i < alphabet.GetPhones().GetCount(); i++)
    {
        // Find the equivalent e.g. ipa:T
        wxString equiv = wxTTSLexicon::GetAttribute(alphabet.GetPhones()[i].m_attributes, equivAlphabet);
        if (!equiv.IsEmpty())
        {
            if ((int) equiv.Length() > len && phonemes.Length() >= equiv.Length() && phonemes.Mid(0, equiv.Length()) == equiv)
            {
                len = equiv.Length();
                largestPhonemeFound = equiv;
                largestPhonemeTranslation = alphabet.GetPhones()[i].m_phone;
                largestIdx = i;
            }
        }
    }
    phonemeFound = largestPhonemeFound;
    phonemeTranslation = largestPhonemeTranslation;
    return largestIdx;
}
