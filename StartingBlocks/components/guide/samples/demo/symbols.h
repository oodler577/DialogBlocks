/////////////////////////////////////////////////////////////////////////////
// Name:        symbols.h
// Purpose:     ScriptTracks symbols file
// Author:      Julian Smart
// Modified by:
// Created:     2002-03-26
// RCS-ID:      $Id: symbols.h,v 1.1 2005/12/01 06:50:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ST_SYMBOLS_H_
#define _ST_SYMBOLS_H_

//// Build settings

// ScriptTracks version
#define stVERSION_NUMBER            0.1

// Whether to have titles for pop-up menus
#define stUSE_MENU_TITLES 0

// Whether to use themes (currently an obsolete concept but we might revive it)
#define stUSE_THEMES 0

// Whether to have a splash screen
#define stUSE_SPLASH_SCREEN 0

// Whether to use new report scheme
#define stUSE_NEW_REPORT_SCHEME 1

// Whether to use FL; otherwise, use splitter windows
// This allows us to compile ST on platforms not supported by FL

#define stUSE_FL_TOOLBAR 0

#ifdef __WXMSW__
#define stUSE_FL 0
#else
#define stUSE_FL 0

#ifdef stUSE_FL_TOOLBAR
#undef stUSE_FL_TOOLBAR
#endif

#define stUSE_FL 0
#define stUSE_FL_TOOLBAR 0
#endif

// Whether to use bitmaps to draw tracks
#define stUSE_BITMAP_TRACKS 0

// Whether to expire the beta
#define stEXPIRE_BETA 1

// When to expire
#define stEXPIRY_DATE wxDateTime(1, wxDateTime::Sep, 2002)
//#define stEXPIRY_DATE wxDateTime(1, wxDateTime::Jun, 2002)

// Whether to be pre-registered (e.g. for betas)
#define stUSE_PREREGISTERED 1

// Whether to include key maintenance dialog
#ifdef __WXDEBUG__
#define stUSE_KEY_MAINTENANCE_DIALOG 1
#else
#define stUSE_KEY_MAINTENANCE_DIALOG 0
#endif

// Text highlighting works better on some platforms
// than others
#ifdef __WXMSW__
#define stUSE_TEXT_HIGHLIGHTING 1
#else
#define stUSE_TEXT_HIGHLIGHTING 0
#endif

// Max number of cards in unregistered mode
#define stRESTRICTION_MAX_CARDS 40

// Max number of tracks in unregistered mode
#define stRESTRICTION_MAX_TRACKS 5

// Number of times used until we start nagging
#define stNAG_THRESHOLD 20

// Time between nags in seconds
// 10 minutes
#define stNAG_INTERVAL (60 * 10)

// Max number of characters to display in each label
#define stOUTLINE_VIEW_LABEL_WIDTH 80

// Misc symbols
#define stSYMBOL_WEBSITE            wxT("http://www.anthemion.co.uk/storylines")
#define stSYMBOL_ACCESS_ACCOUNT     wxT("http://www.anthemion.co.uk")

#define stSAMPLE_FILENAME wxT("Doctors.stk")

#endif
