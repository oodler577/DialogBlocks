/////////////////////////////////////////////////////////////////////////////
// Name:        pxsymbols.h
// Purpose:     UI framework symbols
// Author:      Julian Smart
// Modified by:
// Created:     27/7/98
// RCS-ID:      $Id: pxsymbols.h,v 1.13 2007/06/18 22:51:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSYMBOLS_H_
#define _PM_PMSYMBOLS_H_

//// OPTIONS

#include "core/wxcompat.h"
#include "uiutils/extraids.h"

// Use improved XML implementation
#define pxUSE_NEW_XML_IO    1

// Use wxAUI
#ifndef pxUSE_AUI
#if wxCHECK_VERSION(2,8,0) && !defined(PREVIOUS_VERSION)
#define pxUSE_AUI           1
#else
#define pxUSE_AUI           0
#endif
#endif

#if pxUSE_AUI
#define pxClientNotebook wxAuiNotebook
#define pxWorkspaceNotebook wxAuiNotebook
#else
#define pxClientNotebook wxNotebook
#define pxWorkspaceNotebook wxNotebook
#endif

#if pxUSE_AUI
#define pxUSE_GUIDELIB_DOCKING 1
#else
#define pxUSE_GUIDELIB_DOCKING 1
#endif

// On wxOSX/Cocoa 3.x, toolbars for small buttons are a bit broken.
// So use an AUI toolbar instead.
#if wxCHECK_VERSION(2,9,0) && defined(__WXMAC__)
#define pxUSE_AUI_TOOLBAR_FOR_CONTAINER 1
#else
#define pxUSE_AUI_TOOLBAR_FOR_CONTAINER 0
#endif

#if pxUSE_AUI_TOOLBAR_FOR_CONTAINER
class wxAuiToolBar;
#define pxCONTAINERTOOLBARCLASS wxAuiToolBar
#define pxCUSTOMISABLETOOLBARCLASS wxCustomisableAuiToolBar
#define pxTOOLBAR_DEFAULT_STYLE wxAUI_TB_NO_AUTORESIZE
#else
#define pxCONTAINERTOOLBARCLASS wxToolBar
#define pxCUSTOMISABLETOOLBARCLASS wxCustomisableToolBar
#define pxTOOLBAR_DEFAULT_STYLE wxNO_BORDER|wxTB_FLAT|wxTB_HORIZONTAL|wxTB_NODIVIDER
#endif

// Whether to provide some Guide-compatible names
#define pxUSE_GUIDE_COMPATIBILITY 1

// Whether to use a toolbar managed by the frame/wxWidgets
#define pxUSE_FRAME_MANAGED_TOOLBAR 1

// Whether to use new, wxAuiNotebook-based tab management
#define pxUSE_AUI_TABS 1

// Whether to show folders in a tab instead of transient container
// window (experimental)
#define pxUSE_TABBED_FOLDERS 1

// Whether to select the document when showing the project context menu.
// Traditional: select the document. New: don't.
#define pxUSE_CONTEXT_MENU_SELECT_DOCUMENT 0

// Menu ids

#define pxID_SHORTCUT_GO_BUTTON             665
#define pxID_SHORTCUT_CTRL                  666

#define pxID_DOC_NEW                        700
#define pxID_DOC_LEFT                       701
#define pxID_DOC_RIGHT                      702
#define pxID_DOC_DEL                        703
#define pxID_DOC_EDIT_TITLE                 704
#define pxID_DOC_PASTE_NEW_NOTE             705
#define pxID_DOC_TOGGLE_DOCKED              706
#define pxID_DOC_ADD_PROJECT                707
#define pxID_DOC_CLOSE_ALL                  708
#define pxID_DOC_FIND                       709
#define pxID_DOC_SHOW_SEARCH_WINDOW         710
#define pxID_DOC_NEW_NOTE_MENU              711
#define pxID_DOC_SHOW_DOC_TOOLBAR           712
#define pxID_PROJECT_UNDO                   713
#define pxID_PROJECT_REDO                   714
#define pxID_IMPORT                         750
#define pxID_SETTINGS                       751
#define pxID_EXPORT_HTML                    752
#define pxID_CLOSE_DOCUMENT                 753
#define pxID_TOGGLE_MULTIDOCUMENT_MODE      754
#define pxID_CLOSE_WINDOW                   755

#define pxID_NEW_TAB                        756
#define pxID_CLOSE_TAB                      757
#define pxID_CLOSE_OTHER_TABS               758
// Close document without closing tab
#define pxID_CLOSE_DOCUMENT_ONLY            759
#define pxID_STICKY_TAB                     760

#define pxID_TREE_PASTE_BEFORE              800
#define pxID_TREE_PASTE_AFTER               801
#define pxID_TREE_PASTE_AS_CHILD            802
#define pxID_TREE_SWAP_PREVIOUS             803
#define pxID_TREE_SWAP_NEXT                 804
#define pxID_TREE_CUT                       805
#define pxID_TREE_COPY                      806
#define pxID_TREE_DELETE                    807
#define pxID_TREE_RENAME                    808
#define pxID_TREE_CLOSE_PROJECT             809
#define pxID_TREE_MOVE_UNDER_HERE           820

#define pxID_GOTO                           wxID_GOTO
#define pxID_FIND                           811
#define pxID_REPLACE                        812
#define pxID_FIND_NEXT                      wxID_FIND_NEXT
#define pxID_REPLACE_NEXT                   wxID_REPLACE_NEXT

#define pxID_CUSTOMIZE_TOOLBAR              wxID_CUSTOMIZE_TOOLBAR

#define pxID_SORT_CHILDREN                  816
#define pxID_SORT_CHILDREN_UP               821
#define pxID_SORT_CHILDREN_DOWN             822
#define pxID_TAB_STRIP                      817

#define pxID_OPEN_READONLY                  818

// Window ids

#define pxID_LAYOUT_WINDOW_PALETTE          501
#define pxID_LAYOUT_WINDOW_PROJECT          502

#define pxID_WINDOW_PROJECT_TOOLS           503

// Optionally, we can have a notebook containing the
// the main container window and other app-specific
// windows.
#define pxID_WINDOW_CLIENT_AREA_NOTEBOOK    504

// Output window
#define pxID_OUTPUT_WINDOW                  505
#define pxID_TAG_MENU                       506

#define pxID_CLIENT_WINDOW                  600
#define pxID_WELCOME_WINDOW                 601
#define pxID_NOTES_WINDOW                   602
#define pxID_DOCUMENT_COMBOBOX              603
#define pxID_SPLITTER_WINDOW                604
#define pxID_HEADER_WINDOW                  605
#define pxID_CONTAINER_WINDOW               606
#define pxID_TB_CONTAINER_WINDOW            607
#define pxID_TITLE_EDIT_WINDOW              608
#define pxID_SEARCH_CONTAINER_WINDOW        609
#define pxID_SEARCH_EDIT_CTRL               610
#define pxID_NOTES_TOOLBAR                  611
#define pxID_NOTES_POINT_SIZE_COMBOBOX      612
#define pxID_NOTES_FACENAME_COMBOBOX        613
#define pxID_MAIN_NOTEBOOK                  614
#define pxID_SEARCH_LIST_CTRL               615
#define pxID_SEARCH_GO                      616
#define pxID_SEARCH_FIRST                   617
#define pxID_SEARCH_LAST                    618
#define pxID_SEARCH_PREVIOUS                619
#define pxID_SEARCH_NEXT                    620
#define pxID_SEARCH_OPTIONS                 621
#define pxID_EXPLORE                        622
#define pxID_PROJECT_PROPERTIES             623
#define pxID_CLEANPROJECT                   624
#define pxID_DOCUMENT_PROPERTIES            625

#define pxID_IMAGE_COPY                     630
#define pxID_IMAGE_SAVE_TO                  631
#define pxID_IMAGE_PASTE                    632
#define pxID_IMAGE_ZOOM                     633
#define pxID_IMAGE_FULLSCREEN               634
#define pxID_IMAGE_EDIT                     635

#define pxID_NEWDOC_TYPE                    650
#define pxID_NEWDOC_TITLE                   651
#define pxID_NEWDOC_INFO                    652
#define pxID_NEWDOC_CREATE_AS_CHILD         653

#define pxID_URL_CTRL                       660
#define pxID_URL_GO_BUTTON                  661

#define pxID_WINDOW_SETTINGS_TREE           670
#define pxID_WINDOW_SETTINGS_SPLITTER       671
#define pxID_WINDOW_SETTINGS_CONTAINER      672
#define pxID_WINDOW_SETTINGS_HTML_PAGE      673

#define pxID_DOCNAV_CLOSE                   674
#define pxID_DOCNAV_DOCLIST                 675
#define pxID_DOCNAV_PREVIOUS                676
#define pxID_DOCNAV_NEXT                    677

#define pxID_TAG_CLEAR                      840
#define pxID_TAG_EDIT                       841
#define pxID_TAG_FIRST                      842
#define pxID_TAG_LAST                       899

// Some platforms need a bit more spacing
// for buttons
#if defined(__WXMAC__)
#define pxPLATFORM_EXTRA_SPACE 5
#elif defined(__WXGTK__)
#define pxPLATFORM_EXTRA_SPACE 5
#else
#define pxPLATFORM_EXTRA_SPACE 0
#endif

// Flags for saving main window status
#define pxSHOW_STATUS_NORMAL        0
#define pxSHOW_STATUS_MAXIMIZED     1
#define pxSHOW_STATUS_MINIMIZED     2
#define pxSHOW_STATUS_UNKNOWN       3

// Art names
#define pxART_NO_ICON_ID                wxT("ArtNone")
#define pxART_PROJECT_ICON_ID           wxT("ArtProject")
#define pxART_FOLDER_ICON_ID            wxT("ArtFolder")
#define pxART_IMAGE_ICON_ID             wxT("ArtImage")
#define pxART_TEXT_ICON_ID              wxT("ArtText")
#define pxART_URL_ICON_ID               wxT("ArtURL")
#define pxART_SHORTCUT_ICON_ID          wxT("ArtShortcut")

// Return values for pxProjectManager::OnSaveFailure

typedef enum
{
    pxSaveFailureUnknown,
    pxSaveFailureRetry,
    pxSaveFailureCancel,
    pxSaveFailureContinue,
    pxSaveFailureAlternativePath
} pxSaveFailureHandlingType;

/// Values for GetPromptToSave/SetPromptToSave

enum
{
    pxALWAYS_PROMPT_TO_SAVE = 1,
    pxNEVER_PROMPT_TO_SAVE = 2,
    pxDEFAULT_PROMPT_TO_SAVE = 3
};

/// Values for Save flags

enum
{
    pxSAVE_NORMAL =     0x00,
    pxSAVE_QUIET =      0x01,
    pxSAVE_FORCE =      0x02, // same as quiet?
    pxSAVE_INDIVIDUAL = 0x04,  // the document is being saved independently of other docs
    pxSAVE_NO_UPDATE_FROM_VIEW = 0x08  // don't transfer data from view
    //pxSAVE_AUTOSAVE =   0x08  // don't reset the modified flag if autosaving
};

#if pxUSE_GUIDE_COMPATIBILITY
#define pmDocument pxDocument
#define pmView pxView
#define pmFrame pxFrame
#define pmProject pxProject
#define pmProjectManager pxProjectManager
#define pmModule pxModule
#define pmSettingsPage pxSettingsPage
#define pmGetProjectManager pxGetProjectManager
#endif


#endif
  // _PM_PMSYMBOLS_H_

