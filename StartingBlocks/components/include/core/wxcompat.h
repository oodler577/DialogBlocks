/////////////////////////////////////////////////////////////////////////////
// Name:        core/wxcompat.h
// Purpose:     Definitions to help with compatibility between versions of
//              wxWidgets
// Author:      Julian Smart
// Modified by:
// Created:     2014-09-14
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WXCOMPAT_H_
#define _WXCOMPAT_H_

#if !wxCHECK_VERSION(2,9,0)
#define wxPENSTYLE_SOLID wxSOLID
#define wxPENSTYLE_DOT wxDOT
#define wxPENSTYLE_DASH wxDASH
#define wxPENSTYLE_LONG_DASH wxLONG_DASH

#define wxBRUSHSTYLE_SOLID wxSOLID

#define wxBrushStyle int
#define wxPenStyle int
#endif

#endif
    // _WXCOMPAT_H_
