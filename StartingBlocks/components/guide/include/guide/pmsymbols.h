/////////////////////////////////////////////////////////////////////////////
// Name:        pmsymbols.h
// Purpose:     UI framework symbols
// Author:      Julian Smart
// Modified by:
// Created:     27/7/98
// RCS-ID:      $Id: pmsymbols.h,v 1.13 2007/06/18 22:51:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSYMBOLS_H_
#define _PM_PMSYMBOLS_H_

//// OPTIONS

// Use improved XML implementation
#define pmUSE_NEW_XML_IO    1

// Use wxAUI
#ifndef pmUSE_AUI
#if wxCHECK_VERSION(2,8,0) && !defined(PREVIOUS_VERSION)
#define pmUSE_AUI           1
#else
#define pmUSE_AUI           0
#endif
#endif

#if pmUSE_AUI
#define pmClientNotebook wxAuiNotebook
#define pmWorkspaceNotebook wxAuiNotebook
#else
#define pmClientNotebook wxNotebook
#define pmWorkspaceNotebook wxNotebook
#endif

#if pmUSE_AUI
#define pmUSE_GUIDELIB_DOCKING 1
#else
#define pmUSE_GUIDELIB_DOCKING 1
#endif

#if !wxCHECK_VERSION(2,9,0)
#define wxPENSTYLE_SOLID wxSOLID
#define wxPENSTYLE_LONG_DASH wxLONG_DASH
#define wxPENSTYLE_DASH wxDASH
#define wxPENSTYLE_DOT wxDOT
#define wxBRUSHSTYLE_SOLID wxSOLID
#define wxFontStyle int
#define wxFontWeight int
#define wxFontFamily int
#endif

// Whether to use a toolbar managed by the frame/wxWidgets
#define pmUSE_FRAME_MANAGED_TOOLBAR 1

// Menu ids

#define pmID_SHORTCUT_GO_BUTTON             665
#define pmID_SHORTCUT_CTRL                  666

#define pmID_DOC_NEW                        700
#define pmID_DOC_LEFT                       701
#define pmID_DOC_RIGHT                      702
#define pmID_DOC_DEL                        703
#define pmID_DOC_EDIT_TITLE                 704
#define pmID_DOC_PASTE_NEW_NOTE             705
#define pmID_DOC_TOGGLE_DOCKED              706
#define pmID_DOC_ADD_PROJECT                707
#define pmID_DOC_CLOSE_ALL                  708
#define pmID_DOC_FIND                       709
#define pmID_DOC_SHOW_SEARCH_WINDOW         710
#define pmID_DOC_NEW_NOTE_MENU              711
#define pmID_DOC_SHOW_DOC_TOOLBAR           712
#define pmID_IMPORT                         750
#define pmID_SETTINGS                       751
#define pmID_EXPORT_HTML                    752
#define pmID_CLOSE_DOCUMENT                 753
#define pmID_TOGGLE_MULTIDOCUMENT_MODE      754
#define pmID_CLOSE_WINDOW                   755

#define pmID_TREE_PASTE_BEFORE              800
#define pmID_TREE_PASTE_AFTER               801
#define pmID_TREE_PASTE_AS_CHILD            802
#define pmID_TREE_SWAP_PREVIOUS             803
#define pmID_TREE_SWAP_NEXT                 804
#define pmID_TREE_CUT                       805
#define pmID_TREE_COPY                      806
#define pmID_TREE_DELETE                    807
#define pmID_TREE_RENAME                    808

#define pmID_GOTO                           810
#define pmID_FIND                           811
#define pmID_REPLACE                        812
#define pmID_FIND_NEXT                      813
#define pmID_REPLACE_NEXT                   814

#define pmID_CUSTOMIZE_TOOLBAR              815

#define pmID_SORT_CHILDREN                  816

// Window ids

#define pmID_LAYOUT_WINDOW_PALETTE          501
#define pmID_LAYOUT_WINDOW_PROJECT          502

#define pmID_WINDOW_PROJECT_TOOLS           503

// Optionally, we can have a notebook containing the
// the main container window and other app-specific
// windows.
#define pmID_WINDOW_CLIENT_AREA_NOTEBOOK    504

// Output window
#define pmID_OUTPUT_WINDOW                  505

#define pmID_CLIENT_WINDOW                  600
#define pmID_WELCOME_WINDOW                 601
#define pmID_NOTES_WINDOW                   602
#define pmID_DOCUMENT_COMBOBOX              603
#define pmID_SPLITTER_WINDOW                604
#define pmID_HEADER_WINDOW                  605
#define pmID_CONTAINER_WINDOW               606
#define pmID_TB_CONTAINER_WINDOW            607
#define pmID_TITLE_EDIT_WINDOW              608
#define pmID_SEARCH_CONTAINER_WINDOW        609
#define pmID_SEARCH_EDIT_CTRL               610
#define pmID_NOTES_TOOLBAR                  611
#define pmID_NOTES_POINT_SIZE_COMBOBOX      612
#define pmID_NOTES_FACENAME_COMBOBOX        613
#define pmID_MAIN_NOTEBOOK                  614
#define pmID_SEARCH_LIST_CTRL               615
#define pmID_SEARCH_GO                      616
#define pmID_SEARCH_FIRST                   617
#define pmID_SEARCH_LAST                    618
#define pmID_SEARCH_PREVIOUS                619
#define pmID_SEARCH_NEXT                    620
#define pmID_SEARCH_OPTIONS                 621
#define pmID_EXPLORE                        622
#define pmID_PROJECT_PROPERTIES             623
#define pmID_CLEANPROJECT                   624
#define pmID_DOCUMENT_PROPERTIES            625

#define pmID_IMAGE_COPY                     630
#define pmID_IMAGE_SAVE_TO                  631
#define pmID_IMAGE_PASTE                    632
#define pmID_IMAGE_ZOOM                     633
#define pmID_IMAGE_FULLSCREEN               634
#define pmID_IMAGE_EDIT                     635

#define pmID_NEWDOC_TYPE                    650
#define pmID_NEWDOC_TITLE                   651
#define pmID_NEWDOC_INFO                    652
#define pmID_NEWDOC_CREATE_AS_CHILD         653

#define pmID_URL_CTRL                       660
#define pmID_URL_GO_BUTTON                  661

#define pmID_WINDOW_SETTINGS_TREE           670
#define pmID_WINDOW_SETTINGS_SPLITTER       671
#define pmID_WINDOW_SETTINGS_CONTAINER      672
#define pmID_WINDOW_SETTINGS_HTML_PAGE      673

#define pmID_DOCNAV_CLOSE                   674
#define pmID_DOCNAV_DOCLIST                 675
#define pmID_DOCNAV_PREVIOUS                676
#define pmID_DOCNAV_NEXT                    677

// Some platforms need a bit more spacing
// for buttons
#if defined(__WXMAC__)
#define pmPLATFORM_EXTRA_SPACE 5
#elif defined(__WXGTK__)
#define pmPLATFORM_EXTRA_SPACE 5
#else
#define pmPLATFORM_EXTRA_SPACE 0
#endif

// Flags for saving main window status
#define pmSHOW_STATUS_NORMAL        0
#define pmSHOW_STATUS_MAXIMIZED     1
#define pmSHOW_STATUS_MINIMIZED     2

// Art names
#define pmART_NO_ICON_ID                wxT("ArtNone")
#define pmART_PROJECT_ICON_ID           wxT("ArtProject")
#define pmART_FOLDER_ICON_ID            wxT("ArtFolder")
#define pmART_IMAGE_ICON_ID             wxT("ArtImage")
#define pmART_TEXT_ICON_ID              wxT("ArtText")
#define pmART_URL_ICON_ID               wxT("ArtURL")
#define pmART_SHORTCUT_ICON_ID          wxT("ArtShortcut")

// Return values for pmProjectManager::OnSaveFailure

typedef enum
{
    pmSaveFailureUnknown,
    pmSaveFailureRetry,
    pmSaveFailureCancel,
    pmSaveFailureContinue,
    pmSaveFailureAlternativePath
} pmSaveFailureHandlingType;

#endif
  // _PM_PMSYMBOLS_H_

