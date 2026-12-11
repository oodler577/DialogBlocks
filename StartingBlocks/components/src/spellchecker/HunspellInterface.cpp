// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "spellchecker/HunspellInterface.h"

#include <wx/filename.h>
#include <wx/tokenzr.h>
#include <wx/textfile.h>
#include <wx/config.h>

HunspellInterface::HunspellInterface(wxSpellCheckUserInterface* pDlg /* = NULL */)
{
    m_frozen = false;
    m_pSpellUserInterface = pDlg;
    
    if (m_pSpellUserInterface != NULL)
        m_pSpellUserInterface->SetSpellCheckEngine(this);
    
    m_pHunspell = NULL;
    m_bPersonalDictionaryModified = false;
    
    // JACS: don't do this
    // SetDefaultOptions();
    
    // JACS: don't do this immediately
    //  m_PersonalDictionary.LoadPersonalDictionary();
    
    // JACS: don't do this immediately, since the default options will be
    // wrong.
    // InitializeSpellCheckEngine();
}

HunspellInterface::~HunspellInterface()
{
    // JACS: should leave this up to the app
    // SaveUserOptions();
    
    if (m_bPersonalDictionaryModified)
    {
        //if (wxYES == ::wxMessageBox("Would you like to save any of your changes to your personal dictionary?", "Save Changes", wxYES_NO | wxICON_QUESTION))
        m_PersonalDictionary.SavePersonalDictionary();
    }
    
    UninitializeSpellCheckEngine();
    
    if (m_pSpellUserInterface != NULL)
    {
        delete m_pSpellUserInterface;
        m_pSpellUserInterface = NULL;
    }
}

int HunspellInterface::InitializeSpellCheckEngine()
{
    UninitializeSpellCheckEngine();
    
#if wxUSE_UNICODE
    const wxCharBuffer affixBuf(m_strAffixFile.mb_str());
    const wxCharBuffer dictBuf(m_strDictionaryFile.mb_str());
    //m_pHunspell= new MySpell(affixBuf, dictBuf);
    m_pHunspell = Hunspell_create(affixBuf, dictBuf);
#else
    m_pHunspell = Hunspell_create(m_strAffixFile.c_str(), m_strDictionaryFile.c_str());
    //m_pHunspell= new MySpell(m_strAffixFile.c_str(), m_strDictionaryFile.c_str());
#endif
    
    return (m_pHunspell != NULL);
}

int HunspellInterface::UninitializeSpellCheckEngine()
{
    if (m_pHunspell)
    {
        Hunspell_destroy(m_pHunspell);
        m_pHunspell = NULL;
    }
    return TRUE;
}

// JACS: Don't apply options within Freeze/Thaw
void HunspellInterface::Freeze()
{
    m_frozen = true;
}

void HunspellInterface::Thaw()
{
    if (m_frozen)
    {
        m_frozen = false;
        
        UninitializeSpellCheckEngine();
        InitializeSpellCheckEngine();
    }
}

int HunspellInterface::SetDefaultOptions()
{
    wxConfigBase* pConfig = wxConfigBase::Get();
    
    wxString strPath = _T("/wxSpellChecker-") + GetSpellCheckEngineName();
    pConfig->SetPath(strPath);
    
    m_strAffixFile = pConfig->Read(_T("affix-file"), wxString::Format(_T("%s%c%s"), ::wxGetCwd().c_str(), wxFileName::GetPathSeparator(), _T("en_US.aff")));
    m_strDictionaryFile = pConfig->Read(_T("dict-file"), wxString::Format(_T("%s%c%s"), ::wxGetCwd().c_str(), wxFileName::GetPathSeparator(), _T("en_US.dic")));
    
    // Make sure that the table is initially empty
    if (wxFileName::FileExists(m_strAffixFile) == false)
        m_strAffixFile = wxString::Format(_T("%s%c%s"), ::wxGetCwd().c_str(), wxFileName::GetPathSeparator(), _T("en_US.aff"));
    if (wxFileName::FileExists(m_strDictionaryFile) == false)
        m_strDictionaryFile = wxString::Format(_T("%s%c%s"), ::wxGetCwd().c_str(), wxFileName::GetPathSeparator(), _T("en_US.dic"));
    
    SpellCheckEngineOption AffixFileOption(_T("affix-file"), _T("Affix File"), m_strAffixFile, SpellCheckEngineOption::FILE);
    AddOptionToMap(AffixFileOption);
    SpellCheckEngineOption DictFileOption(_T("dict-file"), _T("Dictionary File"), m_strDictionaryFile, SpellCheckEngineOption::FILE);
    AddOptionToMap(DictFileOption);
    
    return TRUE;
}

int HunspellInterface::SetOption(SpellCheckEngineOption& Option)
{
    // MySpell doesn't really have any options that I know of other than the affix and
    // dictionary files.  To change those, a new MySpell instance must be created though
    
    // First make sure that either the affix or dict file have changed
    if (Option.GetName() == _T("affix-file"))
    {
        if (m_strAffixFile == Option.GetValueAsString())
            return true;  // Even though the option didn't change, it isn't an error, so return true
        else
            m_strAffixFile = Option.GetValueAsString();
    }
    else if (Option.GetName() == _T("dict-file"))
    {
        if (m_strDictionaryFile == Option.GetValueAsString())
            return true;  // Even though the option didn't change, it isn't an error, so return true
        else
            m_strDictionaryFile = Option.GetValueAsString();
    }
    else
        return false; // We don't understand this option so return the error
    
    if (!IsFrozen())
    {  
        return InitializeSpellCheckEngine();
    }
    else
        return true;
    
}

wxString HunspellInterface::CheckSpelling(wxString strText)
{
    if (m_pHunspell == NULL)
        return wxEmptyString;
    
    int nDiff = 0;
    
    strText += _T(" ");
    
    // See also wxGetRichTextToken in richtextutils.cpp
    wxString strDelimiters(_T(" \t\r\n.,?!@#$%^&*()-=_+[]{}\\|;:\"<>/~0123456789"));
    wxString apostrophes = _T("'");
    // Hard space
    strDelimiters << (wxChar) 160;

#if wxUSE_UNICODE
    // From: http://en.wikipedia.org/wiki/Quotation_mark,_non-English_usage

    strDelimiters += (wxChar) 8220; // Start double quote
    strDelimiters += (wxChar) 8221; // end double quote

    strDelimiters += (wxChar) 8222; // German start double quote (end is 8220)
    strDelimiters += (wxChar) 8218; // German start single quote
    
    strDelimiters += (wxChar) 187; // Finnish/Swedish double quotation
    strDelimiters += (wxChar) 8211; // Finnish/Swedish alternative denotation at the beginning of quoted speech

    strDelimiters += (wxChar) 8249; // French start single quote
    strDelimiters += (wxChar) 8250; // French end single quote
    strDelimiters += (wxChar) 171; // French start double quote
    strDelimiters += (wxChar) 187; // French end double quote

    // From: http://en.wikipedia.org/wiki/Dash
    strDelimiters += (wxChar) 8210; // Figure dash
    strDelimiters += (wxChar) 8211; // en dash
    strDelimiters += (wxChar) 8212; // em dash
    strDelimiters += (wxChar) 8213; // horizontal bar
    strDelimiters += (wxChar) 8275; // swung dash

    strDelimiters += (wxChar) 8230; // ellipsis

    apostrophes += (wxChar) 8216; // Left single-quote mark
    apostrophes += (wxChar) 8217; // End single-quote, or apostrophe
#endif

    wxStringTokenizer tkz(strText, strDelimiters);
    while ( tkz.HasMoreTokens() )
    {
        wxString token = tkz.GetNextToken();
        int TokenStart = tkz.GetPosition() - token.Length() - 1;
        TokenStart += nDiff;  // Take into account any changes to the size of the strText

        // Strip off leading/trailing apostrophes
        while (!token.IsEmpty() && apostrophes.Find(token[0]) != wxNOT_FOUND)
        {
            token = token.Mid(1);
            TokenStart ++;
        }
        while (!token.IsEmpty() && apostrophes.Find(token[token.Length()-1]) != wxNOT_FOUND)
        {
            token = token.Mid(0, token.Length()-1);
        }
        
        // process token here
        // if  (!(m_pHunspell->spell(token)))
        if (!IsWordInDictionary(token))
        {
            // If this word is in the always ignore list, then just move on
            if (m_AlwaysIgnoreList.Index(token) != wxNOT_FOUND)
                continue;
                /*
                // If this word is in the personal dictionary, then just move on
                if (m_PersonalDictionary.IsWordInDictionary(token))
                continue;
            */

            // JACS 2016-08-06
            // Suggestions might have the correct spelling if punctuation was
            // stripped off (some dictionaries seem to contain periods and dashes).
            {
                wxArrayString suggestions = GetNormalisedSuggestions(token);
                if (suggestions.Index(token) != wxNOT_FOUND)
                    continue;
            }

            bool bReplaceFromMap = FALSE;
            StringToStringMap::iterator WordFinder = m_AlwaysReplaceMap.find(token);
            if (WordFinder != m_AlwaysReplaceMap.end())
                bReplaceFromMap = TRUE;
            
            int nUserReturnValue = 0;
            
            if (!bReplaceFromMap)
            {
                // Define the context of the word
                DefineContext(strText, TokenStart, token.Length());
                
                // Print out the misspelling and get a replacement from the user 
                // Present the dialog so the user can tell us what to do with this word
                nUserReturnValue = GetUserCorrection(token);  //Show function will show the dialog and not return until the user makes a decision
            }
            
            if (nUserReturnValue == wxSpellCheckUserInterface::ACTION_CLOSE)
            {
                break;
            }
            else if ((nUserReturnValue == wxSpellCheckUserInterface::ACTION_REPLACE) || bReplaceFromMap)
            {
                wxString strReplacementText = (bReplaceFromMap) ? (*WordFinder).second : m_pSpellUserInterface->GetReplacementText();
                // Increase/Decreate the character difference so that the next loop is on track
                nDiff += strReplacementText.Length() - token.Length();
                // Replace the misspelled word with the replacement */
                strText.replace(TokenStart, token.Length(), strReplacementText);
            }
        }
    }
    
    // JACS: commenting out - what's it for??
    // Ah - because we added a space previously.
    strText = strText.Left(strText.Len() - 1);
    
    return strText;
}

wxArrayString HunspellInterface::GetSuggestions(const wxString& strMisspelledWord)
{
    return GetNormalisedSuggestions(strMisspelledWord);
}

wxArrayString HunspellInterface::GetNormalisedSuggestions(const wxString& strMisspelledWord)
{
    wxArrayString wxReturnArray;
    wxReturnArray.Empty();
    
    if (m_pHunspell)
    {
        char **wlst = NULL;
        
#if wxUSE_UNICODE
        wxString encoding(wxT("ISO-8859-1"));
        const char *enc = Hunspell_get_dic_encoding(m_pHunspell);
        if (enc)
            encoding = wxString::FromAscii(enc);

        wxCSConv conv(encoding);
        const wxCharBuffer wordBuf(strMisspelledWord.mb_str(conv));
        if (!wordBuf)
            return wxReturnArray;
        int ns = Hunspell_suggest(m_pHunspell, &wlst,wordBuf);
#else
        int ns = Hunspell_suggest(m_pHunspell, &wlst,strMisspelledWord.c_str());
#endif
        
        for (int i=0; i < ns; i++)
        {
            wxString word(wlst[i], conv);

            // Since the application will segment words at this punctuation,
            // we don't want to have this in the suggestions.
            if (!word.IsEmpty() && (word[word.Length()-1] == wxT('.') || word[word.Length()-1] == wxT('-')))
                word = word.Left(word.Length()-1);

            wxReturnArray.Add(word);
            // free(wlst[i]);
        }
        Hunspell_free_list(m_pHunspell, &wlst, ns);
        // free(wlst);
    }
    
    return wxReturnArray;
}

bool HunspellInterface::IsWordInDictionary(const wxString& strWord)
{
    if (m_pHunspell == NULL)
        return false;
#if wxUSE_UNICODE
    wxString encoding(wxT("ISO-8859-1"));
    const char *enc = Hunspell_get_dic_encoding(m_pHunspell);
    if (enc)
        encoding = wxString::FromAscii(enc);

    wxCSConv conv(encoding);
    const wxCharBuffer wordBuf(strWord.mb_str(conv));
    if (!wordBuf)
        return false;
    if (!wordBuf)
        return false;

    return ((Hunspell_spell(m_pHunspell, wordBuf) == 1) || (m_PersonalDictionary.IsWordInDictionary(strWord)));
#else
    return ((Hunspell_spell(m_pHunspell, strWord) == 1) || (m_PersonalDictionary.IsWordInDictionary(strWord)));
#endif
}

int HunspellInterface::AddWordToDictionary(const wxString& strWord)
{
    m_PersonalDictionary.AddWord(strWord);
    m_PersonalDictionary.SavePersonalDictionary();
    m_bPersonalDictionaryModified = true;
    return true;
}

int HunspellInterface::RemoveWordFromDictionary(const wxString& strWord)
{
    m_PersonalDictionary.RemoveWord(strWord);
    m_PersonalDictionary.SavePersonalDictionary();
    m_bPersonalDictionaryModified = true;
    return true;
}

int HunspellInterface::ClearWordsFromDictionary()
{
    m_PersonalDictionary.ClearWords();
    m_PersonalDictionary.SavePersonalDictionary();
    m_bPersonalDictionaryModified = true;
    return true;
}

wxArrayString HunspellInterface::GetWordListAsArray()
{
    return m_PersonalDictionary.GetWordListAsArray();
}

// Since MySpell doesn't have a concept of a personal dictionary, we can create a file
// to hold new words and if spell check fails then we check this map before asking the user
// It's not the best (as it won't support the affix feature of MySpell), but it'll work

