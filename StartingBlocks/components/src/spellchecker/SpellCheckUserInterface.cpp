#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "spellchecker/SpellCheckUserInterface.h"

wxSpellCheckUserInterface::wxSpellCheckUserInterface(wxSpellCheckEngineInterface* pSpellChecker /*= NULL*/)
{
    m_strMisspelledWord = wxEmptyString;
    m_strReplaceWithText = wxEmptyString;
    m_strContext = wxEmptyString;
    m_pSpellCheckEngine = pSpellChecker;
    
    m_nLastAction = ACTION_INITIAL;
}

wxSpellCheckUserInterface::~wxSpellCheckUserInterface()
{
}
