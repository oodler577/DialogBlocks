// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "spellchecker/SpellCheckDialogInterface.h"

wxSpellCheckDialogInterface::wxSpellCheckDialogInterface(wxSpellCheckEngineInterface* SpellChecker):
    wxSpellCheckUserInterface(SpellChecker)
{
}

wxSpellCheckDialogInterface::wxSpellCheckDialogInterface(wxWindow *parent, wxSpellCheckEngineInterface* SpellChecker /*= NULL*/)
: wxScrollingDialog(parent, -1, wxString(wxT("Spell-Checker")),wxDefaultPosition, wxSize(330,245), wxDEFAULT_DIALOG_STYLE),
wxSpellCheckUserInterface(SpellChecker)
{
}

wxSpellCheckDialogInterface::~wxSpellCheckDialogInterface()
{
}

int wxSpellCheckDialogInterface::PresentSpellCheckUserInterface(const wxString& strMisspelling)
{
    // If the dialog is being presented, then default the previous action flag first
    SetMisspelledWord(strMisspelling);
    
    m_nLastAction = ACTION_INITIAL;
    
    ShowModal();
    
    return m_nLastAction;
}
