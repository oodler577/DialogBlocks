#ifndef __SPELL_CHECK_DIALOG_INTERFACE__
#define __SPELL_CHECK_DIALOG_INTERFACE__

#include "wx/dialog.h"
#include "wx/string.h"

#include "SpellCheckUserInterface.h"
#include "uiutils/scrollingdialog.h"

class wxSpellCheckDialogInterface : public wxScrollingDialog, public wxSpellCheckUserInterface
{
public:
  wxSpellCheckDialogInterface(wxSpellCheckEngineInterface* SpellChecker);
  wxSpellCheckDialogInterface(wxWindow *parent, wxSpellCheckEngineInterface* SpellChecker = NULL);
	virtual ~wxSpellCheckDialogInterface();

public:
	virtual int PresentSpellCheckUserInterface(const wxString& strMisspelling);
};

#endif  // __SPELL_CHECK_DIALOG_INTERFACE__
