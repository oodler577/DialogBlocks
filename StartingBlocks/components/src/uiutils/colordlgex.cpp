/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/colordlgex.cpp
// Purpose:     wxColourDialogEx switches between different colour dialog
//              implementations
// Author:      Julian Smart
// Created:     2023-01-05
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx.h".
#include "pch/pch.h"

#if wxCHECK_VERSION(3,0,0)
#include "wx/colourdata.h"
#endif

#include "uiutils/colordlgex.h"
#include "uiutils/colrdlgg2.h"
#include "wx/colordlg.h"

IMPLEMENT_DYNAMIC_CLASS(wxColourDialogEx, wxDialog);

wxColourDialogEx::ColourDialogMode wxColourDialogEx::sm_mode = wxColourDialogEx::Mode_Native;

wxColourDialogEx::wxColourDialogEx()
{
    Init();
}

wxColourDialogEx::wxColourDialogEx(wxWindow *parent,
                                             wxColourData *data)
{
    Init();

    Create(parent, data);
}

wxColourDialogEx::~wxColourDialogEx()
{
    if (m_nativeColourDialog)
    {
        delete m_nativeColourDialog;
        m_nativeColourDialog = NULL;
    }
    if (m_genericColourDialog)
    {
        delete m_genericColourDialog;
        m_genericColourDialog = NULL;
    }
}

void wxColourDialogEx::Init()
{
    m_nativeColourDialog = NULL;
    m_genericColourDialog = NULL;

    if (GetImplementationMode() == Mode_Native)
    {
        m_nativeColourDialog = new wxColourDialog;
    }
    else if (GetImplementationMode() == Mode_Generic)
    {
        m_genericColourDialog = new wxGenericColourDialog2;
    }
}

bool wxColourDialogEx::Create(wxWindow *parent, wxColourData *data)
{
    if (GetImplementationMode() == Mode_Native)
    {
        if (m_nativeColourDialog)
            return m_nativeColourDialog->Create(parent, data);
    }
    else if (GetImplementationMode() == Mode_Generic)
    {
        if (m_genericColourDialog)
            return m_genericColourDialog->Create(parent, data);
    }

    return false;
}

wxColourData &wxColourDialogEx::GetColourData()
{
    if (GetImplementationMode() == Mode_Native)
    {
        if (m_nativeColourDialog)
            return m_nativeColourDialog->GetColourData();
    }
    else if (GetImplementationMode() == Mode_Generic)
    {
        if (m_genericColourDialog)
            return m_genericColourDialog->GetColourData();
    }

    {
        // To avoid a crash
        static wxColourData data;
        return data;
    }
}

int wxColourDialogEx::ShowModal()
{
    if (GetImplementationMode() == Mode_Native)
    {
        if (m_nativeColourDialog)
            return m_nativeColourDialog->ShowModal();
    }
    else if (GetImplementationMode() == Mode_Generic)
    {
        if (m_genericColourDialog)
            return m_genericColourDialog->ShowModal();
    }
    return wxID_CANCEL;
}

