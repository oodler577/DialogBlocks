/////////////////////////////////////////////////////////////////////////////
// Name:        features.h
// Purpose:     DialogBlocks features
// Author:      Julian Smart
// Modified by:
// Created:     2006-01-20
// RCS-ID:      $Id: wbfeatures.h,v 1.11 2007/07/28 12:09:50 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_FEATURES_H_
#define _WB_FEATURES_H_

// String to use for registration matching
#define wbREG_STRING    _T("Anthemion Software DialogBlocks")
#define wbREG_STRING_BUNDLE _T("Anthemion Software DialogBlocks and HelpBlocks")
#define wbREG_STRING_PERSONAL _T("Anthemion Software DialogBlocks Personal Edition")
#define wbREG_STRING_PROFESSIONAL _T("Anthemion Software DialogBlocks Professional Edition")

#define wbREG_STRING_STANDARD_2006    _T("Anthemion Software DialogBlocks 2006")
#define wbREG_STRING_BUNDLE_2006 _T("Anthemion Software DialogBlocks and HelpBlocks 2006")
#define wbREG_STRING_PROFESSIONAL_2006 _T("Anthemion Software DialogBlocks Professional Edition 2006")
#define wbREG_STRING_BUNDLE_PROFESSIONAL_2006 _T("Anthemion Software DialogBlocks and HelpBlocks Professional Edition 2006")

#define wbREG_STRING_STANDARD_2010    _T("Anthemion Software DialogBlocks 2010")
#define wbREG_STRING_BUNDLE_2010 _T("Anthemion Software DialogBlocks and HelpBlocks 2010")

// Use the same string as 2006 for now, since we're not charging extra.
#define wbREG_STRING_STANDARD_2012    _T("Anthemion Software DialogBlocks 2006")
#define wbREG_STRING_BUNDLE_2012 _T("Anthemion Software DialogBlocks and HelpBlocks 2006")

// Whether to expire the beta
#ifdef DEVELOPMENT_VERSION
#define wbEXPIRE_BETA 0
#else
#define wbEXPIRE_BETA 0
#endif

// When to expire
#define wbEXPIRY_DATE wxDateTime(1, wxDateTime::May, 2007)

// Whether to be pre-registered (e.g. for betas)
#if wbEXPIRE_BETA
#define wbUSE_PREREGISTERED 1
#else
//#define wbUSE_PREREGISTERED 0
#define wbUSE_PREREGISTERED 1
#endif

// Whether personal edition (semi-preregistered)
#define wbUSE_PERSONAL_EDITION 0

// Current registration level (depending on what matching key we find)
// 0 is undefined and so one must test IsRegistered.
#define wbREGISTRATION_UNDEFINED    0

// Whether to include key maintenance dialog
#ifdef __WXDEBUG__
#define wbUSE_KEY_MAINTENANCE_DIALOG 1
#else
#define wbUSE_KEY_MAINTENANCE_DIALOG 0
#endif

// Max number of documents in unregistered mode
#define wbRESTRICTION_MAX_DOCS 30

// Max number of wizard pages in unregistered mode
#define wbRESTRICTION_MAX_WIZARD_PAGES 4

// Number of times used until we start nagging
#define wbNAG_THRESHOLD 20

// Time between nags in seconds
#if wbUSE_PERSONAL_EDITION
// 100 minutes
#define wbNAG_INTERVAL (60 * 100)
#else
// 10 minutes
#define wbNAG_INTERVAL (60 * 10)
#endif



// New edition ids
#define wbEDITION_DEMO                          1
#define wbEDITION_PERSONAL_EDITION              2
#define wbEDITION_STANDARD_2005                 3
#define wbEDITION_STANDARD_2006                 4
#define wbEDITION_PROFESSIONAL_2006             5

#define wbEDITION_STANDARD_2010                 6
#define wbEDITION_STANDARD_2012                 7

#define wbEDITION_HB_BUNDLE_STANDARD_2005       20
#define wbEDITION_HB_BUNDLE_STANDARD_2006       21
#define wbEDITION_HB_BUNDLE_PROFESSIONAL_2006   22
#define wbEDITION_HB_BUNDLE_STANDARD_2010       23
#define wbEDITION_HB_BUNDLE_STANDARD_2012       24

// Old edition ids
// Registered for Personal Edition. You can't upgrade
// the book edition binary to standard just by downloading
// the standard binary. If standard edition finds a matching
// book key, it'll ask the user to upgrade, and then fall
// back to book mode.
// So the only thing the preregistered personal edition gives
// is to supply the book key if not there already.
#define wbREGISTRATION_PERSONAL     wbEDITION_PERSONAL_EDITION

// Registered for normal use
#define wbREGISTRATION_STANDARD     wbEDITION_STANDARD_2005

// Registered for professional use (not yet implemented)
#define wbREGISTRATION_PROFESSIONAL wbEDITION_PROFESSIONAL_2006


//// Feature ids
#define wbFEATURE_CUSTOM_CONTROLS               100
#define wbFEATURE_CUSTOM_COMMANDS               101
#define wbFEATURE_WIZARD_EDITOR                 102
#define wbFEATURE_RC_IMPORT                     103
#define wbFEATURE_CPP_XRC                       104
#define wbFEATURE_GRIDBAGSIZER                  105

// Visual classes
#define wbFEATURE_PROPERTYSHEETDIALOG           110
#define wbFEATURE_LISTBOOK                      111
#define wbFEATURE_TOOLBOOK                      112
#define wbFEATURE_TREEBOOK                      113
#define wbFEATURE_CHOICEBOOK                    114
#define wbFEATURE_GLCANVAS                      115
#define wbFEATURE_HTMLLISTBOX                   116
#define wbFEATURE_AUINOTEBOOK                   117
#define wbFEATURE_PICKERS                       118
#define wbFEATURE_RICHTEXTCTRL                  119
#define wbFEATURE_ANIMATIONCTRL                 120
#define wbFEATURE_COMBOCTRL                     121
#define wbFEATURE_COLLAPSIBLEPANE               122
#define wbFEATURE_HYPERLINKCTRL                 123
#define wbFEATURE_SEARCHCTRL                    124

// Non-visual classes
#define wbFEATURE_DOCVIEW                       150
#define wbFEATURE_AUI                           151

// Tools
#define wbFEATURE_BITMAP_EDITOR                 200
#define wbFEATURE_DRAG_AND_DROP_EDITING         201
#define wbFEATURE_RESOURCE_FOLDER               202
#define wbFEATURE_SNIPPETS                      203

#endif
    // _WB_FEATURES_H_
