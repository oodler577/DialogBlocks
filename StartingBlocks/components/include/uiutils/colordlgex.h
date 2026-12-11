/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/colordlgex.h
// Purpose:     wxColourDialogEx switches between different colour dialog
//              implementations
// Author:      Julian Smart
// Created:     2023-01-05
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_COLORDLGGEX_H_
#define _WX_COLORDLGGEX_H_

#include "wx/gdicmn.h"
#include "wx/dialog.h"
#include "wx/colordlg.h"

class wxColourDialog;
class wxGenericColourDialog2;

class wxColourDialogEx: public wxDialog
{
public:
    enum ColourDialogMode { Mode_Native, Mode_Generic };

    wxColourDialogEx();
    wxColourDialogEx(wxWindow *parent,
                          wxColourData *data = NULL);
    virtual ~wxColourDialogEx();

    bool Create(wxWindow *parent, wxColourData *data = NULL);
    void Init();

    wxColourData &GetColourData();

    virtual int ShowModal() ;

    static void SetImplementationMode(ColourDialogMode mode) { sm_mode = mode; }
    static ColourDialogMode GetImplementationMode() { return sm_mode; }

protected:

    wxColourDialog*         m_nativeColourDialog;
    wxGenericColourDialog2* m_genericColourDialog;
    static ColourDialogMode sm_mode;

    DECLARE_DYNAMIC_CLASS(wxGenericColourDialog);
};

#endif // _WX_COLORDLGGEX_H_
