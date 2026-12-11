/////////////////////////////////////////////////////////////////////////////
// Name:        uicustomization.h
// Purpose:     UI customization for communicating between app and dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef __UICUSTOMIZATION_H__
#define __UICUSTOMIZATION_H__

/*!
 * wxUICustomization
 */

class wxUICustomization: public wxObject
{
public:
    wxUICustomization() {}

    virtual bool ShowHelp(int WXUNUSED(helpId), wxWindow* WXUNUSED(win)) { return false; }
    virtual bool UseToolTips() const { return true; }
};

#endif
    // __UICUSTOMIZATION_H__
