/////////////////////////////////////////////////////////////////////////////
// Name:        features.h
// Purpose:     DialogBlocks features
// Author:      Julian Smart
// Modified by:
// Created:     2006-01-20
// RCS-ID:      $Id: wbfeatures.cpp,v 1.12 2007/07/28 12:09:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "dialogblocks.h"

#if defined(__WXDEBUG__) || wbEXPIRE_BETA
#define wbENABLE_DIALOGBLOCKS_2006      1
#define wbENABLE_DIALOGBLOCKS_PRO_2006  0
#define wbENABLE_DIALOGBLOCKS_2010      1
#else
#define wbENABLE_DIALOGBLOCKS_2006      1
#define wbENABLE_DIALOGBLOCKS_PRO_2006  0
#if wbUSE_DB_2010
#define wbENABLE_DIALOGBLOCKS_2010      1
#else
#define wbENABLE_DIALOGBLOCKS_2010      0
#endif
#endif

/// Set up the features and editions info
void wbApp::InitFeatures()
{
    wxEdition* edition = NULL;

    edition = GetShareware().AddEdition(  wbEDITION_DEMO,             /* The identifier for this edition */
                                wxEDITION_BASE,             /* The 'base class' for this edition */
                                wxT("DialogBlocks Demo"),   /* The long name of this edition */
                                wxT("DialogBlocks Demo"),   /* The name that should appear in the titlebar */
                                wxEmptyString);             /* The key string */
    edition->SetDescription(_("The free demo is restricted to 30 elements per dialog or frame, one custom control definition, one custom command definition, non-commercial use, and wizards with no more than four pages. It occasionally nags you to register."));

    edition = GetShareware().AddEdition(  wbEDITION_PERSONAL_EDITION,
                                wbEDITION_DEMO,
                                wxT("DialogBlocks Personal Edition"),
                                wxT("DialogBlocks Personal Edition"),
                                wbREG_STRING_PERSONAL);
    edition->SetDescription(_("This edition is distributed with the wxWidgets book, and is similar to the demo but allows an unlimited number of elements per dialog or frame, and doesn't nag."));

    edition = GetShareware().AddEdition(  wbEDITION_STANDARD_2005,
                                wbEDITION_PERSONAL_EDITION,
                                wxT("DialogBlocks 2005"),
                                wxT("DialogBlocks 2005"),
                                wbREG_STRING);
    edition->SetDescription(_("This is the standard edition lifting the restrictions of the demo and Personal Edition. Owners of DialogBlocks 2005 can still download the latest release for bug fixes, but will need to upgrade to take advantage of new features."));

    edition = GetShareware().AddEdition(  wbEDITION_STANDARD_2006,
                                wbEDITION_STANDARD_2005,
                                wxT("DialogBlocks 2006"),
                                wxT("DialogBlocks 2006"),
                                wbREG_STRING_STANDARD_2006);
    edition->SetDescription(_("This builds on DialogBlocks 2005 with new features."));
#if !wbENABLE_DIALOGBLOCKS_2006
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_STANDARD_2005);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_HB_BUNDLE_STANDARD_2005,
                                wbEDITION_STANDARD_2005,
                                wxT("DialogBlocks and HelpBlocks 2005"),
                                wxT("DialogBlocks 2005"),
                                wbREG_STRING_BUNDLE);
    edition->SetDescription(_("The same as DialogBlocks 2005, but bundled with HelpBlocks."));

    edition = GetShareware().AddEdition(  wbEDITION_HB_BUNDLE_STANDARD_2006,
                                wbEDITION_STANDARD_2006,
                                wxT("DialogBlocks and HelpBlocks 2006"),
                                wxT("DialogBlocks 2006"),
                                wbREG_STRING_BUNDLE_2006);
    edition->SetDescription(_("The same as DialogBlocks 2006, but bundled with HelpBlocks."));
#if !wbENABLE_DIALOGBLOCKS_2006
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_HB_BUNDLE_STANDARD_2005);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_PROFESSIONAL_2006,
                                wbEDITION_STANDARD_2006,
                                wxT("DialogBlocks Professional 2006"),
                                wxT("DialogBlocks Professional 2006"),
                                wbREG_STRING_PROFESSIONAL_2006);
    edition->SetDescription(_("Adds further functionality to DialogBlocks 2006."));
#if !wbENABLE_DIALOGBLOCKS_PRO_2006
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_STANDARD_2006);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_HB_BUNDLE_PROFESSIONAL_2006,
                                wbEDITION_PROFESSIONAL_2006,
                                wxT("DialogBlocks and HelpBlocks Professional 2006"),
                                wxT("DialogBlocks Professional 2006"),
                                wbREG_STRING_BUNDLE_PROFESSIONAL_2006);
    edition->SetDescription(_("The same as DialogBlocks Professional 2006, but bundled with HelpBlocks."));

#if !wbENABLE_DIALOGBLOCKS_PRO_2006
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_HB_BUNDLE_STANDARD_2005);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_STANDARD_2010,
                                wbEDITION_STANDARD_2006,
                                wxT("DialogBlocks 2010"),
                                wxT("DialogBlocks 2010"),
                                wbREG_STRING_STANDARD_2010);
    edition->SetDescription(_("This builds on DialogBlocks 2006 with new features."));
#if !wbENABLE_DIALOGBLOCKS_2010
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_STANDARD_2006);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_HB_BUNDLE_STANDARD_2010,
                                wbEDITION_STANDARD_2010,
                                wxT("DialogBlocks and HelpBlocks 2010"),
                                wxT("DialogBlocks 2010"),
                                wbREG_STRING_BUNDLE_2010);
    edition->SetDescription(_("The same as DialogBlocks 2010, but bundled with HelpBlocks."));
#if !wbENABLE_DIALOGBLOCKS_2010
    edition->Enable(false);
    edition->SetEquivalentEdition(wbEDITION_HB_BUNDLE_STANDARD_2006);
#endif

    edition = GetShareware().AddEdition(  wbEDITION_STANDARD_2012,
#if wbENABLE_DIALOGBLOCKS_2010
                                wbEDITION_STANDARD_2010,
#else
                                wbEDITION_STANDARD_2006,
#endif
                                wxT("DialogBlocks 2012"),
                                wxT("DialogBlocks 2012"),
                                wbREG_STRING_STANDARD_2012);
    edition->SetDescription(_("This builds on DialogBlocks 2006 with new features."));

    edition = GetShareware().AddEdition(  wbEDITION_HB_BUNDLE_STANDARD_2012,
                                wbEDITION_STANDARD_2012,
#if wbUSE_PREREGISTERED
                                wxT("DialogBlocks"),
                                wxT("DialogBlocks"),
#else
                                wxT("DialogBlocks and HelpBlocks 2012"),
                                wxT("DialogBlocks 2012"),
#endif
                                wbREG_STRING_BUNDLE_2012);
    edition->SetDescription(_("The same as DialogBlocks 2012, but bundled with HelpBlocks."));

    wxFeature* feature = NULL;

    feature = GetShareware().AddFeature(wbFEATURE_CUSTOM_CONTROLS,          wbEDITION_STANDARD_2005,        wxT("Custom Controls"));
    feature->SetDescription(_("Custom control definitions allow DialogBlocks to generate appropriate code for existing, externally-defined controls."));

    feature = GetShareware().AddFeature(wbFEATURE_CUSTOM_COMMANDS,          wbEDITION_STANDARD_2005,        wxT("Custom Commands"));
    feature->SetDescription(_("Custom command definitions allow you to add your own menu commands and actions to be done (such as source control checkout) when encountering read-only files."));

    feature = GetShareware().AddFeature(wbFEATURE_WIZARD_EDITOR,            wbEDITION_STANDARD_2005,        wxT("Wizard editor"));
    feature->SetDescription(_("Allows more than four wizard pages to be added to a custom wizard."));

    feature = GetShareware().AddFeature(wbFEATURE_RC_IMPORT,                wbEDITION_STANDARD_2005,        wxT("Windows RC import"));
    feature->SetDescription(_("Allows basic import from dialogs in Windows RC files."));

    feature = GetShareware().AddFeature(wbFEATURE_CPP_XRC,                  wbEDITION_STANDARD_2006,        wxT("XRC to C++ Conversion"));
    feature->SetDescription(_("Allows generation of C++ files containing XRC resources, instead of manually invoking wxrc."));
    
    feature = GetShareware().AddFeature(wbFEATURE_GRIDBAGSIZER,             wbEDITION_STANDARD_2006,        wxT("wxGridBagSizer"));
    feature->SetDescription(_("Supports wxGridBagSizer, with drag and drop of UI elements."));
    
    feature = GetShareware().AddFeature(wbFEATURE_LISTBOOK,                 wbEDITION_STANDARD_2006,        wxT("wxListbook"));
    feature->SetDescription(_("Supports wxListbook, which is similar to wxNotebook but uses a wxListCtrl to control the pages."));
    
    feature = GetShareware().AddFeature(wbFEATURE_CHOICEBOOK,               wbEDITION_STANDARD_2006,        wxT("wxChoicebook"));
    feature->SetDescription(_("Supports wxChoicebook, which is similar to wxNotebook but uses a wxChoice to control the pages."));

#if wbUSE_TREEBOOK
    feature = GetShareware().AddFeature(wbFEATURE_TREEBOOK,                 wbEDITION_STANDARD_2006,        wxT("wxTreebook"));
    feature->SetDescription(_("Supports wxTreebook, which is similar to wxNotebook but uses a wxTreeCtrl to control the pages."));
#endif

    feature = GetShareware().AddFeature(wbFEATURE_PROPERTYSHEETDIALOG,      wbEDITION_STANDARD_2006,        wxT("wxPropertySheetDialog"));
    feature->SetDescription(_("Supports wxPropertySheetDialog, a paged dialog for application settings."));

#if wbUSE_AUI_SUPPORT
    feature = GetShareware().AddFeature(wbFEATURE_AUI,                      wbEDITION_STANDARD_2006,        wxT("wxAui"));
    feature->SetDescription(_("Supports wxAui (Advanced User Interface), providing draggable, undockable windows."));

    feature = GetShareware().AddFeature(wbFEATURE_AUINOTEBOOK,              wbEDITION_STANDARD_2006,        wxT("wxAuiNotebook"));
    feature->SetDescription(_("Supports wxAuiNotebook, an AUI-aware notebook with draggable tabs."));
#endif

#if wbUSE_TOOLBOOK
    feature = GetShareware().AddFeature(wbFEATURE_TOOLBOOK,                 wbEDITION_STANDARD_2006,        wxT("wxToolbook"));
    feature->SetDescription(_("Supports wxToolbook, a book control whose pages are changed using a toolbar."));
#endif

#if wbUSE_SIMPLEHTMLLISTBOX
    feature = GetShareware().AddFeature(wbFEATURE_HTMLLISTBOX,              wbEDITION_STANDARD_2006,        wxT("wxSimpleHtmlListBox"));
    feature->SetDescription(_("Supports wxSimpleHtmlListBox, a listbox whose content is HTML."));
#endif

#if wbUSE_FONTPICKER && wbUSE_COLOURPICKER && wbUSE_FILEPICKER && wbUSE_DIRPICKER
    feature = GetShareware().AddFeature(wbFEATURE_PICKERS,                  wbEDITION_STANDARD_2006,        wxT("Picker Controls"));
    feature->SetDescription(_("Provides support for wxColourPickerCtrl, wxFontPickerCtrl, wxFilePickerCtrl, wxDirPickerCtrl as well as wxDatePickerCtrl."));
#endif

#if wbUSE_RICHTEXTCTRL
    feature = GetShareware().AddFeature(wbFEATURE_RICHTEXTCTRL,              wbEDITION_STANDARD_2006,       wxT("wxRichTextCtrl"));
    feature->SetDescription(_("Supports wxRichTextCtrl, a generic text editor class with formatting capabilities."));
#endif

#if wbUSE_ANIMATIONCTRL
    feature = GetShareware().AddFeature(wbFEATURE_ANIMATIONCTRL,             wbEDITION_STANDARD_2006,       wxT("wxAnimationCtrl"));
    feature->SetDescription(_("Supports wxAnimationCtrl, a simple animation control primarily for displaying animated GIFs."));
#endif

#if wbUSE_HYPERLINKCTRL
    feature = GetShareware().AddFeature(wbFEATURE_HYPERLINKCTRL,             wbEDITION_STANDARD_2006,       wxT("wxHyperlinkCtrl"));
    feature->SetDescription(_("Supports wxHyperlinkCtrl, for displaying clickable URLs."));
#endif

#if wbUSE_COLLAPSIBLEPANE
    feature = GetShareware().AddFeature(wbFEATURE_COLLAPSIBLEPANE,           wbEDITION_STANDARD_2006,       wxT("wxCollapsiblePane"));
    feature->SetDescription(_("Supports wxCollapsiblePane, a container with a button allowing the pane to be collapsed or expanded."));
#endif

    feature = GetShareware().AddFeature(wbFEATURE_SEARCHCTRL,               wbEDITION_STANDARD_2006,       wxT("wxSearchCtrl"));
    feature->SetDescription(_("Supports wxSearchCtrl, for entering search text."));

    // DialogBlocks 2010
    
#if wbUSE_RESOURCES_FOLDER
    feature = GetShareware().AddFeature(wbFEATURE_RESOURCE_FOLDER,          wbEDITION_STANDARD_2010,       wxT("Resource folder"));
    feature->SetDescription(_("Adds a Resource folder, for arbitrary files that will be included in the generated zip file."));
#endif

#if wbUSE_SNIPPETS
    feature = GetShareware().AddFeature(wbFEATURE_SNIPPETS,          wbEDITION_STANDARD_2010,       wxT("Code snippet tool"));
    feature->SetDescription(_("Adds a code snippet tool for quick pasting of common wxWidgets functionality."));
#endif

}

