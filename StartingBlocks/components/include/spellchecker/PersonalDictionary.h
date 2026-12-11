#ifndef __WX_SPELL_CHECKER_PERSONAL_DICTIONARY__
#define __WX_SPELL_CHECKER_PERSONAL_DICTIONARY__

#include "wx/string.h"

class PersonalDictionary
{
public:
  PersonalDictionary(wxString strFileName = _T(".wxSpellCheckerPersonalDictionary"));
  ~PersonalDictionary();
  
  bool LoadPersonalDictionary();
  bool SavePersonalDictionary();
  bool IsWordInDictionary(const wxString& strWord);
  void AddWord(const wxString& strWord);
  void RemoveWord(const wxString& strWord);
  void ClearWords();
  wxArrayString GetWordListAsArray();
  wxString GetDictionaryFileName() { return m_strDictionaryFileName; }
  void SetDictionaryFileName(const wxString& filename) { m_strDictionaryFileName = filename; }

private:
  wxArrayString m_DictionaryWords;
  wxString m_strDictionaryFileName;
};

#endif // __WX_SPELL_CHECKER_PERSONAL_DICTIONARY__
