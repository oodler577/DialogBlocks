#ifndef __HUNSPELL_CHECK_INTERFACE__
#define __HUNSPELL_CHECK_INTERFACE__

#include "wx/string.h"

// spell checker/thingie
#include "wx/process.h"
#include "wx/txtstrm.h"
#include "wx/file.h"

#include "spellchecker/SpellCheckUserInterface.h"
#include "spellchecker/PersonalDictionary.h"
#include "spellchecker/hunspell/hunspell.h"

// Get rid of the warning about identifiers being truncated in the debugger.  Using the STL collections
// will produce this everywhere.  Must disable at beginning of stdafx.h because it doesn't work if
// placed elsewhere.
#ifdef __VISUALC__
  #pragma warning(disable:4786)
#endif

class HunspellInterface : public wxSpellCheckEngineInterface
{
public:
    HunspellInterface(wxSpellCheckUserInterface* pDlg = NULL);
    ~HunspellInterface();

    // Spell Checker functions
    virtual wxString GetSpellCheckEngineName() { return _T("MySpell"); }
    virtual int InitializeSpellCheckEngine();
    virtual int UninitializeSpellCheckEngine();
    virtual int SetDefaultOptions();
    // JACS: Don't apply options within Freeze/Thaw
    virtual void Freeze();
    virtual void Thaw();
    virtual bool IsFrozen() const { return m_frozen; }
    virtual int SetOption(SpellCheckEngineOption& Option);
    virtual wxString CheckSpelling(wxString strText);
    wxArrayString GetSuggestions(const wxString& strMisspelledWord);

    virtual bool IsWordInDictionary(const wxString& strWord);
    virtual int AddWordToDictionary(const wxString& strWord);
    virtual int RemoveWordFromDictionary(const wxString& strWord);
    virtual int ClearWordsFromDictionary();
    virtual wxArrayString GetWordListAsArray();
    PersonalDictionary* GetPersonalDictionary() { return &m_PersonalDictionary; }

    // Added by JACS
    virtual bool IsValid() const { return m_pHunspell != NULL; }

    // JACS 2016-08-06
    // Some dictionaries (e.g. German) seem to have entries with trailing periods and hyphens
    // (any other punctuation?) so this function gets the suggestions
    // with this punctuation stripped.
    wxArrayString GetNormalisedSuggestions(const wxString& strMisspelledWord);

private:
    Hunhandle * m_pHunspell;

    wxString m_strAffixFile;
    wxString m_strDictionaryFile;

    PersonalDictionary m_PersonalDictionary;

    bool m_frozen;
};

#endif  // __HUNSPELL_CHECK_INTERFACE__
