// For compilers that support precompilation, includes "wx/wx.h"
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "spellchecker/PersonalDictionary.h"

#include <wx/filename.h>
#include <wx/textfile.h>

PersonalDictionary::PersonalDictionary(wxString strFileName /*= _T(".wxSpellCheckerPersonalDictionary")*/)
{
  m_strDictionaryFileName = strFileName;
  m_DictionaryWords.Clear();
}

PersonalDictionary::~PersonalDictionary()
{
}
  
bool PersonalDictionary::LoadPersonalDictionary()
{
#if 0
    wxFileName sPath; 
    sPath.Assign(wxFileName::GetCwd(), m_strDictionaryFileName);
#endif
    wxFileName sPath(m_strDictionaryFileName); 

  wxTextFile DictFile(sPath.GetFullPath());
  if (!DictFile.Exists())
  {
    return false;
  }
  if (!DictFile.Open())
  {
      wxLogError(_("Unable to open personal dictionary file"));
    //wxMessageBox(_("Unable to open personal dictionary file"));
    return false;
  }

  m_DictionaryWords.Clear();
  if (DictFile.GetLineCount() > 0)
  {
    wxString strWord;
    for ( strWord = DictFile.GetFirstLine(); !DictFile.Eof(); strWord = DictFile.GetNextLine() )
    {
      strWord.Trim(FALSE); // Trim on the left
      strWord.Trim(TRUE);  // Trim on the right
      if (strWord.IsEmpty() || strWord == _T(";"))
        continue;
  
      m_DictionaryWords.Add(strWord);
    }
    // Handle the last line
    strWord.Trim(FALSE); // Trim on the left
    strWord.Trim(TRUE);  // Trim on the right
  
    if (!(strWord.IsEmpty()) && (strWord != _T(";")))
      m_DictionaryWords.Add(strWord);
  }
  
  DictFile.Close();
  return true;
}


bool PersonalDictionary::SavePersonalDictionary()
{
#if 0
  wxFileName sPath; 
  sPath.Assign(wxFileName::GetCwd(), m_strDictionaryFileName);
#endif
  wxFileName sPath(m_strDictionaryFileName);

  wxTextFile DictFile(sPath.GetFullPath());
  
  // Remove any existing personal dictionary files
  if (DictFile.Exists())
    ::wxRemoveFile(sPath.GetFullPath());
  
  if (!DictFile.Create())
  {
    wxLogError(_("Unable to open personal dictionary file"));
    return false;
  }

  //DictFile.Clear();
  for (unsigned int i=0; i<m_DictionaryWords.GetCount(); i++)
    DictFile.AddLine(m_DictionaryWords[i]);

  DictFile.Write();
  DictFile.Close();
  return true;
}

bool PersonalDictionary::IsWordInDictionary(const wxString& strWord)
{
  return (m_DictionaryWords.Index(strWord) != wxNOT_FOUND);
}

void PersonalDictionary::AddWord(const wxString& strWord)
{
  m_DictionaryWords.Add(strWord);
  m_DictionaryWords.Sort();
}

void PersonalDictionary::RemoveWord(const wxString& strWord)
{
  m_DictionaryWords.Remove(strWord);
}

wxArrayString PersonalDictionary::GetWordListAsArray()
{
  return m_DictionaryWords;
}

void PersonalDictionary::ClearWords()
{
    m_DictionaryWords.Clear();
}
