/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/buttonsizer.h
// Purpose:     Enhanced button sizer
// Author:      Julian Smart
// Modified by:
// Created:     2020-08-19
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BUTTONSIZER_H_
#define _BUTTONSIZER_H_

#include "wx/sizer.h"

class WXDLLIMPEXP_CORE wxStdDialogButtonSizerEx: public wxStdDialogButtonSizer
{
public:
    // Constructor just creates a new wxBoxSizer, not much else.
    // Box sizer orientation is automatically determined here:
    // vertical for PDAs, horizontal for everything else?
    wxStdDialogButtonSizerEx();

    // All platform-specific code here, checks which buttons exist and add
    // them to the sizer accordingly.
    // Note - one potential hack on Mac we could use here,
    // if m_buttonAffirmative is wxID_SAVE then ensure wxID_SAVE
    // is set to _("Save") and m_buttonNegative is set to _("Don't Save")
    // I wouldn't add any other hacks like that into here,
    // but this one I can see being useful.
    void Realize();

    // Creates the buttons. Note that because wxStdDialogButtonSizer::Realize isn't
    // virtual in standard wxWidgets, the old spacing may be used in certain circumstances.
    static wxSizer* CreateButtons(wxDialog* dialog, int flags);

    // The standard margin size in dialog units
    static int GetMarginSize() { return sm_marginSize; }
    static void SetMarginSize(int sz) { sm_marginSize = sz; }

protected:

    // The standard margin size in dialog units
    static int sm_marginSize;

private:
    DECLARE_CLASS(wxStdDialogButtonSizerEx);
    DECLARE_NO_COPY_CLASS(wxStdDialogButtonSizerEx);
};

// Helper class to set the margin size temporarily
class wxDialogButtonSizerMargin
{
public:
    wxDialogButtonSizerMargin(int marginSize)
    {
        m_oldMarginSize = wxStdDialogButtonSizerEx::GetMarginSize();
    }
    virtual ~wxDialogButtonSizerMargin()
    {
        wxStdDialogButtonSizerEx::SetMarginSize(m_oldMarginSize);
    }

    int m_oldMarginSize;
};

#endif
 // _BUTTONSIZER_H_

