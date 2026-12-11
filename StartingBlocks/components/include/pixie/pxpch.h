/////////////////////////////////////////////////////////////////////////////
// Name:        pxpch.h
// Purpose:     Specifies the headers to be precompiled
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxpch.h,v 1.2 2007/01/16 01:49:56 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMPCH_H_
#define _PM_PMPCH_H_

#include <wx/wx.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/image.h>

#include "pixie/pxsymbols.h"
#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"

/*
#ifdef new
#undef new
#endif
*/

#ifdef __WINDOWS__
#include <windows.h>
#endif

/*
// Help to track down memory leaks under wxWindows 2
#if defined(__WXDEBUG__) && wxUSE_GLOBAL_MEMORY_OPERATORS && wxUSE_DEBUG_NEW_ALWAYS
#define new new(__FILE__,__LINE__)
#endif
*/

#ifdef GetClassInfo
#undef GetClassInfo
#endif

#ifdef GetClassName
#undef GetClassName
#endif

#ifdef DrawText
#undef DrawText
#endif

#ifdef GetCharWidth
#undef GetCharWidth
#endif

#ifdef StartDoc
#undef StartDoc
#endif

#ifdef FindWindow
#undef FindWindow
#endif

#ifdef FindResource
#undef FindResource
#endif

#ifdef LoadAccelerators
#undef LoadAccelerators
#endif

#endif // _PM_PMPCH_H_

