/////////////////////////////////////////////////////////////////////////////
// Name:        symbols.h
// Purpose:     DialogBlocks symbols file
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-19
// RCS-ID:      $Id: symbols.h,v 1.88 2008/01/25 14:25:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_SYMBOLS_H_
#define _WB_SYMBOLS_H_

#include "wbfeatures.h"

// In case we're including from a non-wxWidgets context
#ifndef wxCHECK_VERSION
#define wxCHECK_VERSION(x,y,z) 0
#endif

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

#ifndef wxADJUST_MINSIZE
#define wxADJUST_MINSIZE 0
#endif

//// Build settings

// Version
#define dbVERSION_NUMBER            5.22
#define dbVERSION_NUMBER_MAJOR      5
#define dbVERSION_NUMBER_MINOR      22
#define dbVERSION_NUMBER_BUILD      0
#define dbVERSION_NUMBER_RC_STRING  "5.22.0.0\000"

// Whether to have titles for pop-up menus
#define wbUSE_MENU_TITLES 0

// Whether to support wxWizard functionality
// (experimental)
#define wbUSE_WIZARD 1

// Whether to compile toolbar support
#define wbUSE_TOOLBAR 1

// Whether to compile statusbar support
#define wbUSE_STATUSBAR 1

// Whether to have a splash screen
#define wbUSE_SPLASH_SCREEN 0

// Whether to use tree book control
#if wxCHECK_VERSION(2,8,0)
#define wbUSE_TREEBOOK 1
#else
#define wbUSE_TREEBOOK 0
#endif

// Whether to use date picker control
#define wbUSE_DATEPICKER 1

#if wxCHECK_VERSION(2,8,0) && !defined(PREVIOUS_VERSION)
#define wbUSE_GENERAL_ADVANCED_STUFF 1
#else
#define wbUSE_GENERAL_ADVANCED_STUFF 0
#endif

// Whether to use font picker control
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_FONTPICKER 1
#else
#define wbUSE_FONTPICKER 0
#endif

// Whether to use colour picker control
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_COLOURPICKER 1
#else
#define wbUSE_COLOURPICKER 0
#endif

// Whether to use file picker control
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_FILEPICKER 1
#else
#define wbUSE_FILEPICKER 0
#endif

// Whether to use dir picker control
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_DIRPICKER 1
#else
#define wbUSE_DIRPICKER 0
#endif

// Whether to use wxRichTextCtrl
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_RICHTEXTCTRL 1
#else
#define wbUSE_RICHTEXTCTRL 0
#endif

// Whether to use wxToolbook
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_TOOLBOOK 1
#else
#define wbUSE_TOOLBOOK 0
#endif

// Whether to use wxAnimationCtrl
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_ANIMATIONCTRL 1
#else
#define wbUSE_ANIMATIONCTRL 0
#endif

// Whether to use wxComboCtrl
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_COMBOCTRL 1
#else
#define wbUSE_COMBOCTRL 0
#endif

// Whether to use wxSimpleHtmlListBox
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_SIMPLEHTMLLISTBOX 1
#else
#define wbUSE_SIMPLEHTMLLISTBOX 0
#endif

// Whether to use wxCollapsiblePane
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_COLLAPSIBLEPANE 1
#else
#define wbUSE_COLLAPSIBLEPANE 0
#endif

// Whether to use wxHyperlinkCtrl
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_HYPERLINKCTRL 1
#else
#define wbUSE_HYPERLINKCTRL 0
#endif

// Support wxMediaCtrl except on wxGTK, for now
#if wbUSE_GENERAL_ADVANCED_STUFF // && wxUSE_MEDIACTRL && !defined(__WXGTK__)
#define wbUSE_MEDIACTRL 1
#else
#define wbUSE_MEDIACTRL 0
#endif

// Whether to have a switcher dialog to switch between DialogBlocks panes
#define wbUSE_SWITCHER_DIALOG 1

// Whether we use a scrolling dialog for preview
#define wbUSE_SCROLLING_DIALOGS 1

/*** The following are not yet implemented ***/

// Whether to use wxGenericAboutDialog
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_ABOUTDIALOG 0
#else
#define wbUSE_ABOUTDIALOG 0
#endif

// Whether to use wxVListBox
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_VLISTBOX 0
#else
#define wbUSE_VLISTBOX 0
#endif

// Whether to use wxVScrolledWindow
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_VSCROLLEDWINDOW 0
#else
#define wbUSE_VSCROLLEDWINDOW 0
#endif

// Whether to use wxHtmlHelpWindow
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_HTMLHELPWINDOW 0
#else
#define wbUSE_HTMLHELPWINDOW 0
#endif

// Whether to use styled text control
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_STYLEDTEXTCTRL 0
#else
#define wbUSE_STYLEDTEXTCTRL 0
#endif

/*** end unimplemented ***/

// Whether to implement wxAuiToolBar
#define wbUSE_AUI_TOOLBAR 1

// Whether to use arbitrary class derivation for any control (experimental)
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_CONTROLDERIVATION 1
#else
#define wbUSE_CONTROLDERIVATION 0
#endif

// Whether to allow the user to choose the class for an event
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_EVENT_EDITOR_CLASS_CHOICE 1
#else
#define wbUSE_EVENT_EDITOR_CLASS_CHOICE 0
#endif

// Whether to show a panel with the elements
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_ELEMENT_CHOOSER_PANEL 1
#else
#define wbUSE_ELEMENT_CHOOSER_PANEL 0
#endif

// Whether to use the Getting Started wizard
#define wbUSE_GETTINGSTARTED_WIZARD 1

// Whether to use the integrity checker
#define wbUSE_INTEGRITY_CHECKER 1

#define wbUSE_TREE_FOR_ANALYSIS_OPTIONS_DIALOG 1

// Whether to include update checking/downloading
#define wbUSE_UPDATE_CHECKING 1

// Whether to use the tool palette
#ifdef __WXDEBUG__
#define wbUSE_TOOL_PALETTE 1
#else
#define wbUSE_TOOL_PALETTE 1
#endif

// Whether to use wxAuiNotebook for the tool palette
#if defined(__WXMAC__)
#define wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE 1
#else
#define wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE 0
#endif

// Whether to use data exchange support for a separate data class
#if defined(__WXDEBUG__)
#define wbUSE_DATA_EXCHANGE 1
#else
#define wbUSE_DATA_EXCHANGE 1
#endif

// For the benefit of the pjd file
#if wbUSE_DATA_EXCHANGE
#define wbDATA_EXCHANGE 1
#endif

// Whether to support function insertion
#if defined(__WXDEBUG__)
#define wbUSE_FUNCTION_INSERTION 1
#else
#define wbUSE_FUNCTION_INSERTION 1
#endif

// Whether to support textures in panels and dialogs
#if defined(__WXDEBUG__)
#define wbUSE_WINDOW_TEXTURES 1
#else
#define wbUSE_WINDOW_TEXTURES 1
#endif

// Whether to use tasks on the tool palette
#if defined(__WXDEBUG__)
#define wbUSE_TASKS 1
#else
#define wbUSE_TASKS 1
#endif

// Whether to use Task tab on the tool palette
#define wbUSE_TASK_PALETTE 1

// Whether to add a Global Defaults page with user global preferences
#define wbUSE_DEFAULTS_PAGE 1

// Whether to support arbitrary top-level classes
#define wbUSE_ARBITRARY_TOP_LEVEL_CLASSES 1

// Whether to support online help
#define wbUSE_ONLINE_HELP_SUPPORT 1

// Whether to use non-tabbed help
#if defined(__WXDEBUG__)
#define wbUSE_NON_TABBED_HELP 1
#else
#define wbUSE_NON_TABBED_HELP 1
#endif

// Whether to use sounds
#define wbUSE_SOUNDS 0

// Whether to use IPC
#ifdef __WXMAC__
#define wbUSE_IPC 0
#else
#define wbUSE_IPC 1
#endif

// Whether to use tabs for Documents, Reference and Support
// It's possible that nested notebooks is causing display problems
// on Win98/ME.
#ifdef __WXMSW__
#define wbUSE_NESTED_NOTEBOOKS 1
#else
#define wbUSE_NESTED_NOTEBOOKS 1
#endif

// Whether to use separate functions for icons and images
#define wbUSE_IMAGE_FUNCTIONS 1

// Service name for communications between DialogBlocks
// and other apps
#if defined(__WXMSW__)
#define wbSERVICE_NAME wxT("DialogBlocks")
#elif defined(__UNIX__)
#define wbSERVICE_NAME wxT("/tmp/dialogblocks_service")
#else
#define wbSERVICE_NAME wxT("8876") // Random number
#endif

// Whether to support AUI in DB projects
#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_AUI_SUPPORT 1
#else
#define wbUSE_AUI_SUPPORT 0
#endif

// Use dynamic UI feature (associate a boolean variable
// with an element)
#ifdef __WXDEBUG__
#define wbUSE_DYNAMIC_UI 1
#else
// Don't activate yet
#define wbUSE_DYNAMIC_UI 0
#endif

// Use wxPropertyGrid instead of wxGrid for editing properties.
#if wbUSE_GENERAL_ADVANCED_STUFF /* && !defined(__WXMAC__) */
#define wbUSE_PROPERTYGRID 1
#else
#define wbUSE_PROPERTYGRID 0
#endif

// Use pages instead of categories
#define wbUSE_PROPERTYGRID_PAGES 1

#if wbUSE_GENERAL_ADVANCED_STUFF
#define wbUSE_DB2007 1
#else
#define wbUSE_DB2007 0
#endif

// Support wxPropertySheetDialog
#if defined(__WXMSW__) && defined(__WXDEBUG__)
#define wbUSE_PROPERTYSHEETDIALOG 1
#else
#define wbUSE_PROPERTYSHEETDIALOG 1
#endif

// Support wxStdDialogButtonSizer
#if defined(__WXMSW__) && defined(__WXDEBUG__)
#define wbUSE_STDDIALOGBUTTONSIZER 1
#else
#define wbUSE_STDDIALOGBUTTONSIZER 1
#endif

// Whether to make use of a separate source code editor
// document, under a separate Source folder.
#define wbUSE_SOURCEEDITOR 1

// Whether to support compiler configurations
#if defined(__WXDEBUG__) && defined(__WXMSW__)
#define wbUSE_CONFIGURATION 1
#else
#define wbUSE_CONFIGURATION 1
#endif

// Whether to support gdb
#define wbUSE_INTEGRATED_DEBUGGER 1

// Whether to support wxGridBagSizer
#if 1 // defined(__WXDEBUG__) && defined(__WXMSW__)
#define wbUSE_GRID_BAG_SIZER 1
#else
#define wbUSE_GRID_BAG_SIZER 0
#endif

// Whether to use custom control definitions
#define wbUSE_CUSTOM_CONTROLS 1

// Whether to make use of advanced editor settings
#define wbUSE_EDITOR_SETTINGS 1

// Whether to make use of advanced editor settings
#if defined(__WXDEBUG__) && defined(__WXMSW__)
#define wbUSE_LARGE_TOOLBAR_BUTTONS 1
#else
#define wbUSE_LARGE_TOOLBAR_BUTTONS 1
#endif

// Whether to use a web or HTML support tab
#if wbUSE_NESTED_NOTEBOOKS
#define wbUSE_SUPPORT_WINDOW 0
#else
#define wbUSE_SUPPORT_WINDOW 0
#endif

// Whether to use a web browser in the support tab
#if defined(__WXMSW__) && wbUSE_NESTED_NOTEBOOKS
#define wbUSE_SUPPORT_BROWSER 0
#else
#define wbUSE_SUPPORT_BROWSER 0
#endif

/// Whether to use wxSTC for output window
#define wbUSE_STC_FOR_OUTPUT_WINDOW 1

/// Whether to support multiple palette modules
#ifdef __WXDEBUG__
#define wbUSE_PALETTE_MODULES 1
#define wbUSE_PALETTE_MODULES_IN_UI 1
#define USE_PALETTE_MODULES
#else
#define wbUSE_PALETTE_MODULES 1
#define wbUSE_PALETTE_MODULES_IN_UI 0
#define USE_PALETTE_MODULES
#endif

/// Whether to support Resources folder
#ifdef __WXDEBUG__
#define wbUSE_RESOURCES_FOLDER 1
#else
#define wbUSE_RESOURCES_FOLDER 0
#endif

/// Whether to support Snippets dialog
#ifdef __WXDEBUG__
#define wbUSE_SNIPPETS 1
#else
#define wbUSE_SNIPPETS 0
#endif

/// Whether to support iPhone
#if defined(__WXDEBUG__) && defined(__WXMSW__)
#define wbUSE_IPHONE 0
#else
#define wbUSE_IPHONE 0
#endif

// Whether to use a combobox or choice for configuration setting.
// On Mac and GTK+, a combobox looks better.
#if defined(__WXGTK__) || (defined(__WXMAC__) && !wxCHECK_VERSION(3,0,0))
#define wbCONFIG_CONTROL_CLASS wxComboBox
#define wbCONFIG_CONTROL_STYLE wxCB_DROPDOWN
#define wbCONFIG_CONTROL_VALUE wxEmptyString,
#define wbCONFIG_CONTROL_COMBOBOX 1
#else
#define wbCONFIG_CONTROL_CLASS wxChoice
#define wbCONFIG_CONTROL_STYLE 0
#define wbCONFIG_CONTROL_COMBOBOX 0
#endif

// Whether to use configurable accelerators
#if defined(__WXDEBUG__) && defined(__WXMSW__)
#define wbUSE_CONFIGURABLE_ACCELERATORS 1
#else
#define wbUSE_CONFIGURABLE_ACCELERATORS 0
#endif

// Whether to use wxSTC for HTML editor
#define wbUSE_STC 1

// Whether to use wxZipper for making .zip files
#define wbUSE_ZIPPER 1

// Whether to allow absolute positioning
#define wbUSE_ABSOLUTE 1

// Whether to compile class variables editor
#define wbUSE_VARIABLE_EDITOR 1

// Whether to compile event handler editor
#define wbUSE_EVENT_EDITOR 1

// Whether to compile frame editor
#define wbUSE_FRAME_EDITOR 1

// Whether to compile custom commands functionality
#define wbUSE_CUSTOM_COMMANDS 1

// Whether to compile built-in help viewer
#if wbUSE_NESTED_NOTEBOOKS
#define wbUSE_BUILT_IN_HELP 1
#else
#define wbUSE_BUILT_IN_HELP 0
#endif

// Whether to use modal help
#ifdef __WXMSW__
#define wbUSE_MODAL_HELP 1
#else
#define wbUSE_MODAL_HELP 1
#endif

// Whether to use wxDebugReport
#if defined(__WXMSW__) && !defined(__WXDEBUG__)
#define wbUSE_DEBUGREPORT 1
#else
#define wbUSE_DEBUGREPORT 0
#endif

// Whether to support VS 2010
#ifdef __WXDEBUG__
#define wbUSE_VS2010 1
#else
#define wbUSE_VS2010 1
#endif

// Whether to override some previous settings and definitely support new DB 2010 features
#define wbUSE_DB_2010 0

#if wbUSE_DB_2010
#undef wbUSE_RESOURCES_FOLDER
#define wbUSE_RESOURCES_FOLDER 1

#undef wbUSE_SNIPPETS
#define wbUSE_SNIPPETS 1
#endif

// Seems to be working OK on 10.13.4
#if defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
#define wbUSE_DIFFERENT_COMBOBOX_FOR_TOOLBAR 1
#else
#define wbUSE_DIFFERENT_COMBOBOX_FOR_TOOLBAR 0
#endif

// Some platforms need a bit more spacing
// for buttons
#if defined(__WXMAC__)
#define wbPLATFORM_EXTRA_SPACE 5
#elif defined(__WXGTK__)
#define wbPLATFORM_EXTRA_SPACE 5
#else
#define wbPLATFORM_EXTRA_SPACE 0
#endif

// The default wxWidgets version if specifying <Any> in version
// (or to set the default version to)
#if wbUSE_PERSONAL_EDITION
#define wbDEFAULT_WX_VERSION wxT("2.8.10")
#else
#define wbDEFAULT_WX_VERSION wxT("2.8.10")
#endif
// Used to initialise wbDialogModuleClientData::m_targetVersion
#define wbDEFAULT_WX_VERSION_SETTINGS wxT("<Any>")

// Misc symbols
#define wbSYMBOL_WEBSITE            wxT("http://www.anthemion.co.uk/dialogblocks")
#define wbSYMBOL_WEBSITE_SUPPORT    wxT("http://www.anthemion.co.uk/dialogblocks/support.htm")

#ifdef __WXMAC__
#define wbSAMPLE_FILENAME           wxT("../../../Samples/Elements/Elements.pjd")
#else
#define wbSAMPLE_FILENAME           wxT("Samples/Elements/Elements.pjd")
#endif

// Code generation
#define wbBEGIN_SPECIAL_COMMENT wxT("////@begin")
#define wbEND_SPECIAL_COMMENT   wxT("////@end")

// Access index
#define wbVARIABLE_ACCESS_NONE          0
#define wbVARIABLE_ACCESS_PUBLIC        1
#define wbVARIABLE_ACCESS_PRIVATE       2
#define wbVARIABLE_ACCESS_PROTECTED     3

// Text file type
enum wbTextFileType { 
    wbTextFileType_Native,      // Use the appropriate type for the platform
    wbTextFileType_Unix,        // line is terminated with 'LF' = 0xA = 10 = '\n'
    wbTextFileType_Windows,     //                         'CR' 'LF'
    wbTextFileType_Mac          //                         'CR' = 0xD = 13 = '\r'
};

// Working mode

/// 0: use global setting
/// 1: use C++
/// 2: generate C++ for XRC
/// 3: work with XRC only

enum wbWorkingModeType {
    wbWORKING_MODE_USE_GLOBAL = 0,
    wbWORKING_MODE_CPP = 1,
    wbWORKING_MODE_CPP_FOR_XRC = 2,
    wbWORKING_MODE_XRC = 3
};


#if wbUSE_DB2007
#define wbDEFAULT_WXWIDGETS_MANUAL wxT("wx28/wx.htb")
#else
#define wbDEFAULT_WXWIDGETS_MANUAL wxT("wx28/wx.htb")
#endif

// A special flag to tell the DoSize implementation
// to use the base implementation.
#define wxSIZE_USE_BASE 0x1000

#endif
    // _WB_SYMBOLS_H_
