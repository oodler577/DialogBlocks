/////////////////////////////////////////////////////////////////////////////
// Name:        wbmodule.cpp
// Purpose:     DialogBlocks module implementation
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-20
// RCS-ID:      $Id: wbmodule.cpp,v 1.88 2008/01/21 04:58:01 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/config.h>
#include <wx/laywin.h>
#include <wx/image.h>
#include <wx/menuitem.h>
#include <wx/tooltip.h>
#include <wx/cshelp.h>
#include <wx/notebook.h>
#include <wx/wfstream.h>
#include <wx/sstream.h>
#include <wx/txtstrm.h>
#include <wx/filename.h>
#include <wx/tokenzr.h>
#include <wx/zipstrm.h>
#include <wx/ffile.h>

#include "guide/pmsplitwin.h"
#include "guide/pmwelcome.h"
#include "guide/pmtreectrl.h"
#include "guide/pmutils.h"
#include "guide/pmcontain.h"
#include "guide/pmsearch.h"
#include "guide/pmshortcut.h"
#include "guide/pmreportctrl.h"
#include "guide/pmframe.h"
#include "guide/pmsettings.h"
#include "guide/pmroot.h"
#include "guide/pmtextnote.h"
#include "guide/pmfolder.h"
#include "guide/pmtextfolder.h"
#include "guide/pmimage.h"
#include "guide/pmproject.h"
#include "guide/pmhtmldoc.h"

#include "dialogblocks.h"
#include "anthemionutils.h"
#include "wbmodule.h"
#include "wbdocview.h"
#include "wbproxy.h"
#include "wbproxycontrols.h"
#include "wbproxycontrolsadv.h"
#include "wbproxybooks.h"
#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif
#if wbUSE_TOOLBAR || wbUSE_STATUSBAR
#include "wbproxytoolbar.h"
#endif
#if wbUSE_AUI_TOOLBAR
#include "wbproxyauitoolbar.h"
#endif
#include "wbsettings.h"
#include "wbxrcexporter.h"
#include "wbrcimporter.h"
#include "importimagedlg.h"
#include "wbpropeditor.h"
#include "wbproxyapp.h"
#include "regeneratedialog.h"
#include "wbframeemulator.h"
#include "wbtemplatesettingspage.h"
#include "wbresourcesettingspage.h"
#include "wbxrcsettingspage.h"
#include "wbhelpsettingspage.h"
#include "wbformattingsettings.h"
#if wbUSE_DEFAULTS_PAGE
#include "wbdefaultspage.h"
#endif
#include "wbutils.h"
#include "sourcefile.h"
#include "wbelementselector.h"
#include "wxrc.h"

#if wbUSE_EDITOR_SETTINGS
#include "wbeditorsettingspage.h"
#include "wbstylespage.h"
#endif

#if wbUSE_SOURCEEDITOR
#include "wbsourceeditor.h"
#endif

#if wbUSE_BUILT_IN_HELP
//#include "helpctrlex.h"
#endif

#if wbUSE_CONFIGURATION
#include "wbconfigpage.h"
#include "wbconfig.h"
#include "wbpathsettingspage.h"
#include "wbcompilerpathdlg.h"
#endif

#if wbUSE_CUSTOM_CONTROLS
#include "wbcustomcontrolpage.h"
#endif

#if wbUSE_CUSTOM_COMMANDS
#include "customcmdsettingspage.h"
#endif

#if wbUSE_INTEGRATED_DEBUGGER
#include "wbdebugger.h"
#endif

#if wbUSE_AUI_SUPPORT
#include "wbproxywindowsaui.h"
#endif

#if wbUSE_GETTINGSTARTED_WIZARD
#include "wbgettingstartedwizard.h"
#endif

#if wbUSE_DATA_EXCHANGE
#include "wbdataexchangeclassmanager.h"
#include "wbdataexchangewizard.h"
#endif

#if wbUSE_FUNCTION_INSERTION
#include "wbaddfunctiondialog.h"
#endif

#if wbUSE_SWITCHER_DIALOG
#include "uiutils/switcherdlg.h"
#endif

#if wbUSE_UPDATE_CHECKING
#include "dbinstallation.h"
#endif

#include "fileutils/fileutils.h"

#include "wbproxypickers.h"

wbProxyElementIdNameHashMap wbDialogModule::sm_elementIdNameHashMap;
wxLongToLongHashMap wbDialogModule::sm_elementIdValueHashMap;

IMPLEMENT_DYNAMIC_CLASS(wbDialogModule, pmModule)
IMPLEMENT_CLASS(wbDialogModuleClientData, wxObject)

BEGIN_EVENT_TABLE(wbDialogModule, pmModule)

#if wbUSE_SNIPPETS
    EVT_UPDATE_UI(wbID_INSERT_SNIPPET, wbDialogModule::OnUpdateDisable)
#endif

    EVT_MENU(pmID_DOC_NEW, wbDialogModule::OnNewDocument)
    //EVT_UPDATE_UI(pmID_DOC_NEW, wbDialogModule::OnUpdateDisable)
    EVT_UPDATE_UI(pmID_DOC_NEW, wbDialogModule::OnUpdateNewDocument)

    EVT_UPDATE_UI(pmID_FIND, wbDialogModule::OnUpdateDisable)
    EVT_UPDATE_UI(pmID_REPLACE, wbDialogModule::OnUpdateDisable)
    EVT_UPDATE_UI(pmID_GOTO, wbDialogModule::OnUpdateDisable)

    EVT_MENU(wbID_DOC_NEW_NOTE_TEXT, wbDialogModule::OnNewTextNote)
    EVT_MENU(wbID_DOC_NEW_NOTE_FOLDER, wbDialogModule::OnNewFolder)
    EVT_MENU(wbID_DOC_NEW_DIALOG, wbDialogModule::OnNewDialog)
    EVT_MENU(wbID_NEW_TOP_LEVEL_CLASS, wbDialogModule::OnNewDialog)
    EVT_MENU(wbID_DOC_NEW_PANEL, wbDialogModule::OnNewTopLevelPanel)
    EVT_MENU(wbID_NEW_STANDALONE_MENU, wbDialogModule::OnNewStandaloneMenu)
    EVT_MENU(wbID_NEW_STANDALONE_MENUBAR, wbDialogModule::OnNewStandaloneMenuBar)
    EVT_MENU(wbID_NEW_FRAME, wbDialogModule::OnNewFrame)
    EVT_MENU(wbID_NEW_WIZARD, wbDialogModule::OnNewWizard)
    EVT_MENU(wbID_DOC_NEW_IMAGE, wbDialogModule::OnNewBitmap)
//    EVT_MENU(pmID_DOC_PASTE_NEW_NOTE, wbDialogModule::OnPasteNewNote)
    EVT_MENU(wbID_NEW_BUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_BITMAP_BUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CHECKBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TOGGLEBUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CHOICE, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_COMBOBOX, wbDialogModule::OnNewControl)
#if wbUSE_COMBOCTRL
    EVT_MENU(wbID_NEW_COMBOCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_OWNERDRAWNCOMBOBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_BITMAPCOMBOBOX, wbDialogModule::OnNewControl)
#endif
    EVT_MENU(wbID_NEW_RADIOBUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_RADIOBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_STATIC_TEXT, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_STATIC_BITMAP, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_STATIC_BOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_STATIC_LINE_HORIZ, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_STATIC_LINE_VERT, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TEXTCTRL_SINGLE, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TEXTCTRL_MULTIPLE, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_LISTBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CHECKLISTBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SPINBUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SPINCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_GAUGE, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SCROLLBAR, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SLIDER, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_LISTCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TREECTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CALENDARCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_DATEPICKERCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_DIRCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_WIZARD_PAGE, wbDialogModule::OnNewControl)

    EVT_MENU(wbID_NEW_APP, wbDialogModule::OnNewApp)
    EVT_UPDATE_UI(wbID_NEW_APP, wbDialogModule::OnUpdateNewApp)

    EVT_MENU_RANGE(wbID_NEW_CUSTOM_CONTROL_START, wbID_NEW_CUSTOM_CONTROL_END, wbDialogModule::OnNewCustomControl)

    EVT_MENU(wbID_CLASS_HELP, wbDialogModule::OnClassHelp)
    EVT_UPDATE_UI(wbID_CLASS_HELP, wbDialogModule::OnUpdateClassHelp)

    EVT_MENU(wbID_REFRESH_LAYOUT, wbDialogModule::OnRefreshLayout)
    EVT_UPDATE_UI(wbID_REFRESH_LAYOUT, wbDialogModule::OnUpdateRefreshLayout)

    EVT_MENU(wbID_REGENERATE_ALL, wbDialogModule::OnRegenerateAll)
    EVT_UPDATE_UI(wbID_REGENERATE_ALL, wbDialogModule::OnUpdateRegenerateAll)

    EVT_MENU(wbID_NEW_PANEL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SPLITTER_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SCROLLED_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SASH_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SASH_LAYOUT_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_GRID, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_HTML_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_GLCANVAS, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_NOTEBOOK, wbDialogModule::OnNewControl)
#if wbUSE_AUI_SUPPORT
    EVT_MENU(wbID_NEW_AUINOTEBOOK, wbDialogModule::OnNewControl)
#endif
    EVT_MENU(wbID_NEW_LISTBOOK, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CHOICEBOOK, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TREEBOOK, wbDialogModule::OnNewControl)

    EVT_MENU(wbID_NEW_COLOURPICKERCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_FONTPICKERCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_FILEPICKERCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_DIRPICKERCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_TOOLBOOK, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_RICHTEXTCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_ANIMATIONCTRL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_HTMLLISTBOX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIMPLEHTMLLISTBOX, wbDialogModule::OnNewControl)
#if wbUSE_COLLAPSIBLEPANE
    EVT_MENU(wbID_NEW_COLLAPSIBLEPANE, wbDialogModule::OnNewControl)
#endif
#if wbUSE_HYPERLINKCTRL
    EVT_MENU(wbID_NEW_HYPERLINKCTRL, wbDialogModule::OnNewControl)
#endif
    EVT_MENU(wbID_NEW_SEARCHCTRL, wbDialogModule::OnNewControl)
#if wbUSE_VLISTBOX
    EVT_MENU(wbID_NEW_VLISTBOX, wbDialogModule::OnNewControl)
#endif
#if wbUSE_VSCROLLEDWINDOW
    EVT_MENU(wbID_NEW_VSCROLLEDWINDOW, wbDialogModule::OnNewControl)
#endif
#if wbUSE_STYLEDTEXTCTRL
    EVT_MENU(wbID_NEW_STYLEDTEXTCTRL, wbDialogModule::OnNewControl)
#endif
#if wbUSE_HTMLHELPWINDOW
    EVT_MENU(wbID_NEW_HTMLHELPWINDOW, wbDialogModule::OnNewControl)
#endif

    EVT_MENU(wbID_TASK_DATA_EXCHANGE, wbDialogModule::OnDataExchangeTask)
    EVT_UPDATE_UI(wbID_TASK_DATA_EXCHANGE, wbDialogModule::OnUpdateDataExchangeTask)

    EVT_MENU(wbID_DOC_PROPERTIES, wbDialogModule::OnProperties)
   
    EVT_MENU(wbID_NEW_SIZER_BOX_VERT, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_BOX_HORIZ, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_STATICBOX_VERT, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_STATICBOX_HORIZ, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_GRID, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_FLEX, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SIZER_GRID_BAG, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_SPACER, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_FOREIGN, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_CONTEXT_HELP_BUTTON, wbDialogModule::OnNewControl)

    EVT_MENU(pmID_DOC_DEL, wbDialogModule::OnDeleteElement)

    EVT_UPDATE_UI(wbID_DOC_NEW_NOTE_TEXT, wbDialogModule::OnUpdateNewTextNote)
    EVT_UPDATE_UI(wbID_DOC_NEW_NOTE_FOLDER, wbDialogModule::OnUpdateNewFolder)
    EVT_UPDATE_UI(wbID_DOC_NEW_DIALOG, wbDialogModule::OnUpdateNewDialog)
    EVT_UPDATE_UI(wbID_DOC_NEW_PANEL, wbDialogModule::OnUpdateNewDialog)
    EVT_UPDATE_UI(wbID_NEW_TOP_LEVEL_CLASS, wbDialogModule::OnUpdateNewDialog)
    EVT_UPDATE_UI(wbID_NEW_FRAME, wbDialogModule::OnUpdateNewFrame)
    EVT_UPDATE_UI(wbID_NEW_IPHONE_FRAME, wbDialogModule::OnUpdateNewFrame)
    EVT_UPDATE_UI(wbID_NEW_WIZARD, wbDialogModule::OnUpdateNewWizard)
    EVT_UPDATE_UI(pmID_DOC_DEL, wbDialogModule::OnUpdateDeleteElement)

    EVT_UPDATE_UI(wbID_NEW_BUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_BITMAP_BUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CHECKBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TOGGLEBUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CHOICE, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_COMBOBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_COMBOCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_OWNERDRAWNCOMBOBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_BITMAPCOMBOBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_RADIOBUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_RADIOBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STATIC_TEXT, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STATIC_BITMAP, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STATIC_BOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STATIC_LINE_HORIZ, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STATIC_LINE_VERT, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TEXTCTRL_SINGLE, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TEXTCTRL_MULTIPLE, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_LISTBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CHECKLISTBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SPINBUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SPINCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_GAUGE, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SCROLLBAR, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SLIDER, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_LISTCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TREECTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_FOREIGN, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_PANEL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_GRID, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SCROLLED_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SPLITTER_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SASH_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SASH_LAYOUT_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_NOTEBOOK, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_GLCANVAS, wbDialogModule::OnUpdateNewControl)
#if wbUSE_AUI_SUPPORT
    EVT_UPDATE_UI(wbID_NEW_AUINOTEBOOK, wbDialogModule::OnUpdateNewControl)
#endif
    EVT_UPDATE_UI(wbID_NEW_LISTBOOK, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CHOICEBOOK, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TREEBOOK, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SPACER, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CONTEXT_HELP_BUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_DOC_NEW_IMAGE, wbDialogModule::OnUpdateNewBitmap)
    EVT_UPDATE_UI(wbID_NEW_SPLITTER_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SCROLLED_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_GRID, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_HTML_WINDOW, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_CALENDARCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_DIRCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_FONTPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_DATEPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_STANDALONE_MENU, wbDialogModule::OnUpdateNewStandaloneMenu)
    EVT_UPDATE_UI(wbID_NEW_STANDALONE_MENUBAR, wbDialogModule::OnUpdateNewStandaloneMenuBar)
#if wbUSE_WIZARD
    EVT_UPDATE_UI(wbID_NEW_WIZARD_PAGE, wbDialogModule::OnUpdateNewControl)
#endif
    EVT_UPDATE_UI(wbID_NEW_COLOURPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_COLOURPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_FILEPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_DIRPICKERCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_TOOLBOOK, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_RICHTEXTCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_ANIMATIONCTRL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_HTMLLISTBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_SIMPLEHTMLLISTBOX, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_COLLAPSIBLEPANE, wbDialogModule::OnUpdateNewControl)
#if wbUSE_HYPERLINKCTRL
    EVT_UPDATE_UI(wbID_NEW_HYPERLINKCTRL, wbDialogModule::OnUpdateNewControl)
#endif
    EVT_UPDATE_UI(wbID_NEW_SEARCHCTRL, wbDialogModule::OnUpdateNewControl)
#if wbUSE_VLISTBOX
    EVT_UPDATE_UI(wbID_NEW_VLISTBOX, wbDialogModule::OnUpdateNewControl)
#endif
#if wbUSE_VSCROLLEDWINDOW
    EVT_UPDATE_UI(wbID_NEW_VSCROLLEDWINDOW, wbDialogModule::OnUpdateNewControl)
#endif
#if wbUSE_STYLEDTEXTCTRL
    EVT_UPDATE_UI(wbID_NEW_STYLEDTEXTCTRL, wbDialogModule::OnUpdateNewControl)
#endif
#if wbUSE_HTMLHELPWINDOW
    EVT_UPDATE_UI(wbID_NEW_HTMLHELPWINDOW, wbDialogModule::OnUpdateNewControl)
#endif

    EVT_UPDATE_UI(wbID_NEW_SIZER_BOX_VERT, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_BOX_HORIZ, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_STATICBOX_VERT, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_STATICBOX_HORIZ, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_GRID, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_FLEX, wbDialogModule::OnUpdateNewSizer)
    EVT_UPDATE_UI(wbID_NEW_SIZER_GRID_BAG, wbDialogModule::OnUpdateNewSizer)

#if wbUSE_FRAME_EDITOR
    EVT_MENU(wbID_NEW_MENUBAR, wbDialogModule::OnNewMenuBar)
    EVT_MENU(wbID_NEW_MENU, wbDialogModule::OnNewMenu)
    EVT_MENU(wbID_NEW_MENU_ITEM, wbDialogModule::OnNewMenuItem)
    EVT_MENU(wbID_NEW_SUBMENU, wbDialogModule::OnNewSubmenu)
    EVT_MENU(wbID_NEW_MENU_SEPARATOR, wbDialogModule::OnNewMenuSeparator)
    EVT_UPDATE_UI(wbID_NEW_MENUBAR, wbDialogModule::OnUpdateNewMenuBar)
    EVT_UPDATE_UI(wbID_NEW_MENU, wbDialogModule::OnUpdateNewMenu)
    EVT_UPDATE_UI(wbID_NEW_MENU_ITEM, wbDialogModule::OnUpdateNewMenuItem)
    EVT_UPDATE_UI(wbID_NEW_SUBMENU, wbDialogModule::OnUpdateNewSubmenu)
    EVT_UPDATE_UI(wbID_NEW_MENU_SEPARATOR, wbDialogModule::OnUpdateNewMenuSeparator)
#endif

#if wbUSE_TOOLBAR
    EVT_MENU(wbID_NEW_TOOLBAR, wbDialogModule::OnNewToolBar)
    EVT_MENU(wbID_NEW_TOOL_BUTTON, wbDialogModule::OnNewToolButton)
    EVT_MENU(wbID_NEW_TOOL_CHOICE, wbDialogModule::OnNewChoiceTool)
    EVT_MENU(wbID_NEW_TOOL_COMBOBOX, wbDialogModule::OnNewComboBoxTool)
    EVT_MENU(wbID_NEW_TOOL_TEXTCTRL, wbDialogModule::OnNewTextCtrlTool)
    EVT_MENU(wbID_NEW_TOOL_SPINCTRL, wbDialogModule::OnNewSpinCtrlTool)
    EVT_MENU(wbID_NEW_TOOL_SEPARATOR, wbDialogModule::OnNewToolSeparator)
    EVT_UPDATE_UI(wbID_NEW_TOOLBAR, wbDialogModule::OnUpdateNewToolBar)
    EVT_UPDATE_UI(wbID_NEW_TOOL_BUTTON, wbDialogModule::OnUpdateNewTool)
    EVT_UPDATE_UI(wbID_NEW_TOOL_CHOICE, wbDialogModule::OnUpdateNewTool)
    EVT_UPDATE_UI(wbID_NEW_TOOL_COMBOBOX, wbDialogModule::OnUpdateNewTool)
    EVT_UPDATE_UI(wbID_NEW_TOOL_TEXTCTRL, wbDialogModule::OnUpdateNewTool)
    EVT_UPDATE_UI(wbID_NEW_TOOL_SPINCTRL, wbDialogModule::OnUpdateNewTool)
    EVT_UPDATE_UI(wbID_NEW_TOOL_SEPARATOR, wbDialogModule::OnUpdateNewTool)
#endif

#if wbUSE_AUI_TOOLBAR
    EVT_MENU(wbID_NEW_AUI_TOOLBAR, wbDialogModule::OnNewAuiToolBar)
    EVT_UPDATE_UI(wbID_NEW_AUI_TOOLBAR, wbDialogModule::OnUpdateNewAuiToolBar)
#endif

#if wbUSE_STATUSBAR
    EVT_MENU(wbID_NEW_STATUSBAR, wbDialogModule::OnNewStatusBar)
    EVT_UPDATE_UI(wbID_NEW_STATUSBAR, wbDialogModule::OnUpdateNewStatusBar)
#endif
    
#if wbUSE_STDDIALOGBUTTONSIZER
    EVT_MENU(wbID_NEW_STDDIALOGBUTTONSIZER, wbDialogModule::OnNewStdDialogButtonSizer)
    EVT_UPDATE_UI(wbID_NEW_STDDIALOGBUTTONSIZER, wbDialogModule::OnUpdateNewStdDialogButtonSizer)
#endif
#if wbUSE_PROPERTYSHEETDIALOG
    EVT_MENU(wbID_NEW_PROPERTYSHEETDIALOG, wbDialogModule::OnNewPropertySheetDialog)
    EVT_UPDATE_UI(wbID_NEW_PROPERTYSHEETDIALOG, wbDialogModule::OnUpdateNewPropertySheetDialog)
#endif
#if wbUSE_MEDIACTRL
    EVT_MENU(wbID_NEW_MEDIACTRL, wbDialogModule::OnNewControl)
    EVT_UPDATE_UI(wbID_NEW_MEDIACTRL, wbDialogModule::OnUpdateNewControl)
#endif

    EVT_MENU(wbID_TEST_DIALOG, wbDialogModule::OnTestDialog)
    EVT_MENU(wbID_TEST_RESIZEABLE_DIALOG, wbDialogModule::OnTestResizeableDialog)
    EVT_UPDATE_UI(wbID_TEST_DIALOG, wbDialogModule::OnUpdateTestDialog)
    EVT_UPDATE_UI(wbID_TEST_RESIZEABLE_DIALOG, wbDialogModule::OnUpdateTestDialog)

    EVT_MENU(wbID_ALIGN_LEFT, wbDialogModule::OnAlignLeft)
    EVT_MENU(wbID_ALIGN_RIGHT, wbDialogModule::OnAlignRight)
    EVT_MENU(wbID_ALIGN_CENTRE_HORIZ, wbDialogModule::OnAlignCentreHorizontally)
    EVT_MENU(wbID_ALIGN_STRETCH_HORIZ, wbDialogModule::OnAlignStretchHorizontally)
    EVT_MENU(wbID_ALIGN_TOP, wbDialogModule::OnAlignTop)
    EVT_MENU(wbID_ALIGN_BOTTOM, wbDialogModule::OnAlignBottom)
    EVT_MENU(wbID_ALIGN_CENTRE_VERT, wbDialogModule::OnAlignCentreVertically)
    EVT_MENU(wbID_ALIGN_STRETCH_VERT, wbDialogModule::OnAlignStretchVertically)
    EVT_UPDATE_UI(wbID_ALIGN_LEFT, wbDialogModule::OnUpdateAlignLeft)
    EVT_UPDATE_UI(wbID_ALIGN_RIGHT, wbDialogModule::OnUpdateAlignRight)
    EVT_UPDATE_UI(wbID_ALIGN_CENTRE_HORIZ, wbDialogModule::OnUpdateAlignCentreHorizontally)
    EVT_UPDATE_UI(wbID_ALIGN_STRETCH_HORIZ, wbDialogModule::OnUpdateAlignStretchHorizontally)
    EVT_UPDATE_UI(wbID_ALIGN_TOP, wbDialogModule::OnUpdateAlignTop)
    EVT_UPDATE_UI(wbID_ALIGN_BOTTOM, wbDialogModule::OnUpdateAlignBottom)
    EVT_UPDATE_UI(wbID_ALIGN_CENTRE_VERT, wbDialogModule::OnUpdateAlignCentreVertically)
    EVT_UPDATE_UI(wbID_ALIGN_STRETCH_VERT, wbDialogModule::OnUpdateAlignStretchVertically)

    EVT_MENU(wbID_BORDER_LEFT, wbDialogModule::OnBorderLeft)
    EVT_MENU(wbID_BORDER_RIGHT, wbDialogModule::OnBorderRight)
    EVT_MENU(wbID_BORDER_TOP, wbDialogModule::OnBorderTop)
    EVT_MENU(wbID_BORDER_BOTTOM, wbDialogModule::OnBorderBottom)
    EVT_UPDATE_UI(wbID_BORDER_LEFT, wbDialogModule::OnUpdateBorderLeft)
    EVT_UPDATE_UI(wbID_BORDER_RIGHT, wbDialogModule::OnUpdateBorderRight)
    EVT_UPDATE_UI(wbID_BORDER_TOP, wbDialogModule::OnUpdateBorderTop)
    EVT_UPDATE_UI(wbID_BORDER_BOTTOM, wbDialogModule::OnUpdateBorderBottom)

    EVT_MENU(wbID_STRETCH_FACTOR, wbDialogModule::OnStretchFactor)
    EVT_UPDATE_UI(wbID_STRETCH_FACTOR, wbDialogModule::OnUpdateStretchFactor)

    EVT_MENU(wbID_DESCRIBE_ELEMENT, wbDialogModule::OnDescribeElement)
    EVT_UPDATE_UI(wbID_DESCRIBE_ELEMENT, wbDialogModule::OnUpdateDescribeElement)

    EVT_MENU(wbID_OPEN_XRC, wbDialogModule::OnOpenXRC)
    EVT_MENU(wbID_EXPORT_XRC, wbDialogModule::OnExportXRC)
    EVT_MENU(wbID_IMPORT_XRC, wbDialogModule::OnImportXRC)
    EVT_MENU(wbID_IMPORT_RC, wbDialogModule::OnImportRC)
    EVT_MENU(wbID_EXPORT_XRC_NO_PROMPT, wbDialogModule::OnExportXRCNoPrompt)
    EVT_MENU(wbID_TEST_XRC, wbDialogModule::OnTestXRC)
    EVT_UPDATE_UI(wbID_OPEN_XRC, wbDialogModule::OnUpdateOpenXRC)
    EVT_UPDATE_UI(wbID_EXPORT_XRC, wbDialogModule::OnUpdateExportXRC)
    EVT_UPDATE_UI(wbID_IMPORT_XRC, wbDialogModule::OnUpdateImportXRC)
    EVT_UPDATE_UI(wbID_IMPORT_RC, wbDialogModule::OnUpdateImportRC)
    EVT_UPDATE_UI(wbID_EXPORT_XRC_NO_PROMPT, wbDialogModule::OnUpdateExportXRC)
    EVT_UPDATE_UI(wbID_TEST_XRC, wbDialogModule::OnUpdateTestXRC)

#if wbUSE_LARGE_TOOLBAR_BUTTONS
    EVT_MENU(wbID_NEW_ELEMENT, wbDialogModule::OnNewElement)
    EVT_UPDATE_UI(wbID_NEW_ELEMENT, wbDialogModule::OnUpdateNewElement)
#endif

    EVT_UPDATE_UI(wbID_DOC_PROPERTIES, wbDialogModule::OnUpdateProperties)

    EVT_MENU(wbID_IMPORT_BITMAPS, wbDialogModule::OnImportImages)
    EVT_UPDATE_UI(wbID_IMPORT_BITMAPS, wbDialogModule::OnUpdateImportImages)

    EVT_MENU(wbID_PASTE_IMAGE, wbDialogModule::OnPasteNewImage)
    EVT_UPDATE_UI(wbID_PASTE_IMAGE, wbDialogModule::OnUpdatePasteNewImage)

    EVT_MENU(wbID_SHOW_DIALOG_EDITOR, wbDialogModule::OnShowDialogEditor)
    EVT_MENU(wbID_SHOW_CODE_EDITOR_H, wbDialogModule::OnShowCodeEditorH)
    EVT_MENU(wbID_SHOW_CODE_EDITOR_CPP, wbDialogModule::OnShowCodeEditorCPP)
    EVT_MENU(wbID_SHOW_CODE_EDITOR_XRC, wbDialogModule::OnShowCodeEditorXRC)

    EVT_UPDATE_UI(wbID_SHOW_DIALOG_EDITOR, wbDialogModule::OnUpdateIfDialogDocSelected)
    EVT_UPDATE_UI(wbID_SHOW_CODE_EDITOR_H, wbDialogModule::OnUpdateIfDialogDocSelected)
    EVT_UPDATE_UI(wbID_SHOW_CODE_EDITOR_CPP, wbDialogModule::OnUpdateIfDialogDocSelected)
    EVT_UPDATE_UI(wbID_SHOW_CODE_EDITOR_XRC, wbDialogModule::OnUpdateIfDialogDocSelected)

    EVT_MENU(wbID_SHOW_DESCRIPTION_WINDOW, wbDialogModule::OnShowDescriptionWindow)
    EVT_UPDATE_UI(wbID_SHOW_DESCRIPTION_WINDOW, wbDialogModule::OnUpdateShowDescriptionWindow)

    EVT_MENU(wbID_SHOW_PROJECT_OUTLINE, wbDialogModule::OnShowProjectOutlineWindow)
    EVT_UPDATE_UI(wbID_SHOW_PROJECT_OUTLINE, wbDialogModule::OnUpdateShowProjectOutlineWindow)

    EVT_MENU(wbID_SHOW_SIZERS, wbDialogModule::OnShowSizers)
    EVT_UPDATE_UI(wbID_SHOW_SIZERS, wbDialogModule::OnUpdateShowSizers)

#if wbUSE_DIFFERENT_COMBOBOX_FOR_TOOLBAR
    EVT_CHOICE(wbID_PLATFORM_SELECTOR, wbDialogModule::OnChangePlatform)
#else
    EVT_COMBOBOX(wbID_PLATFORM_SELECTOR, wbDialogModule::OnChangePlatform)
#endif
    EVT_UPDATE_UI(wbID_PLATFORM_SELECTOR, wbDialogModule::OnUpdateChangePlatform)

#if wbUSE_CONFIGURATION
    EVT_MENU(wbID_SHOW_OUTPUT_WINDOW, wbDialogModule::OnShowOutputWindow)
    EVT_UPDATE_UI(wbID_SHOW_OUTPUT_WINDOW, wbDialogModule::OnUpdateShowOutputWindow)

#if wbCONFIG_CONTROL_COMBOBOX
    EVT_COMBOBOX(wbID_CONFIG_SELECTOR, wbDialogModule::OnChangeConfiguration)
#else
    EVT_CHOICE(wbID_CONFIG_SELECTOR, wbDialogModule::OnChangeConfiguration)
#endif

    EVT_UPDATE_UI(wbID_CONFIG_SELECTOR, wbDialogModule::OnUpdateChangeConfiguration)

    EVT_MENU(wbID_CREATE_MAKEFILE, wbDialogModule::OnGenerateMakefile)
    EVT_UPDATE_UI(wbID_CREATE_MAKEFILE, wbDialogModule::OnUpdateGenerateMakefile)

    EVT_MENU(wbID_BUILD_PROJECT, wbDialogModule::OnBuildProject)
    EVT_UPDATE_UI(wbID_BUILD_PROJECT, wbDialogModule::OnUpdateBuildProject)

    EVT_MENU(wbID_REBUILD_PROJECT, wbDialogModule::OnRebuildProject)
    EVT_UPDATE_UI(wbID_REBUILD_PROJECT, wbDialogModule::OnUpdateRebuildProject)

    EVT_MENU(wbID_RUN_PROJECT, wbDialogModule::OnRunProject)
    EVT_UPDATE_UI(wbID_RUN_PROJECT, wbDialogModule::OnUpdateRunProject)

    EVT_MENU(wbID_BUILD_AND_RUN_PROJECT, wbDialogModule::OnBuildAndRunProject)
    EVT_UPDATE_UI(wbID_BUILD_AND_RUN_PROJECT, wbDialogModule::OnUpdateBuildAndRunProject)

    EVT_MENU(wbID_DEBUG_PROJECT, wbDialogModule::OnDebugProject)
    EVT_UPDATE_UI(wbID_DEBUG_PROJECT, wbDialogModule::OnUpdateDebugProject)

    EVT_MENU(wbID_CLEAN_PROJECT, wbDialogModule::OnCleanProject)
    EVT_UPDATE_UI(wbID_CLEAN_PROJECT, wbDialogModule::OnUpdateCleanProject)

    EVT_MENU(wbID_BUILD_FRAMEWORK, wbDialogModule::OnBuildFramework)
    EVT_UPDATE_UI(wbID_BUILD_FRAMEWORK, wbDialogModule::OnUpdateBuildFramework)

    EVT_MENU(wbID_CLEAN_FRAMEWORK, wbDialogModule::OnCleanFramework)
    EVT_UPDATE_UI(wbID_CLEAN_FRAMEWORK, wbDialogModule::OnUpdateCleanFramework)

    EVT_MENU(wbID_STOP_PROCESS, wbDialogModule::OnStopProcess)
    EVT_UPDATE_UI(wbID_STOP_PROCESS, wbDialogModule::OnUpdateStopProcess)

    EVT_MENU(wbID_SHOW_CONFIGURATIONS, wbDialogModule::OnShowConfigurations)
    EVT_UPDATE_UI(wbID_SHOW_CONFIGURATIONS, wbDialogModule::OnUpdateShowConfigurations)

    EVT_MENU(wbID_GOTO_SOURCE_LINE, wbDialogModule::OnShowSourceFile)
    EVT_UPDATE_UI(wbID_GOTO_SOURCE_LINE, wbDialogModule::OnUpdateShowSourceFile)
#endif

    EVT_MENU(wbID_ADD_SOURCE_FILES, wbDialogModule::OnAddSourceFiles)
    EVT_UPDATE_UI(wbID_ADD_SOURCE_FILES, wbDialogModule::OnUpdateAddSourceFiles)

    EVT_MENU(wbID_ADD_RESOURCE_FILES, wbDialogModule::OnAddResourceFiles)
    EVT_UPDATE_UI(wbID_ADD_RESOURCE_FILES, wbDialogModule::OnUpdateAddResourceFiles)

    EVT_MENU(wbID_SORT_ITEMS, wbDialogModule::OnSortItems)

    EVT_MENU(wbID_ADD_IMAGE_FILES, wbDialogModule::OnAddImageFiles)
    EVT_UPDATE_UI(wbID_ADD_IMAGE_FILES, wbDialogModule::OnUpdateAddImageFiles)

    EVT_MENU(wbID_ADD_ELEMENT, wbDialogModule::OnAddElement)
    EVT_UPDATE_UI(wbID_ADD_ELEMENT, wbDialogModule::OnUpdateAddElement)

    EVT_MENU(wbID_REPLACE_ELEMENT, wbDialogModule::OnReplaceElement)
    EVT_UPDATE_UI(wbID_REPLACE_ELEMENT, wbDialogModule::OnUpdateReplaceElement)

#if wbUSE_CUSTOM_COMMANDS
    EVT_MENU_RANGE(wbID_CONTENT_MENU_CUSTOM_FIRST, wbID_CONTENT_MENU_CUSTOM_LAST, wbDialogModule::OnContextCustomCommand)
    EVT_MENU_RANGE(wbID_TOOLS_MENU_CUSTOM_FIRST, wbID_TOOLS_MENU_CUSTOM_LAST, wbDialogModule::OnToolsCustomCommand)
    EVT_MENU(wbID_EDIT_CUSTOM_COMMANDS, wbDialogModule::OnEditCustomCommands)
#endif

#if wbUSE_GETTINGSTARTED_WIZARD
    EVT_MENU(wbID_GETTING_STARTED_WIZARD, wbDialogModule::OnSetupWizard)
#endif

    EVT_MENU(wbID_RESTORE_DEFAULT_PERSPECTIVE, wbDialogModule::OnRestoreDefaultPerspective)

    EVT_MENU(wbID_CHECK_FOR_UPDATES, wbDialogModule::OnCheckForUpdates)
    EVT_MENU(wbID_SUPPORT, wbDialogModule::OnSupport)

    EVT_MENU(wbID_TASK_ANALYZE, wbDialogModule::OnAnalyze)
    EVT_UPDATE_UI(wbID_TASK_ANALYZE, wbDialogModule::OnUpdateAnalyze)

    EVT_MENU(wbID_TASK_INSERT_FUNCTION, wbDialogModule::OnInsertFunction)
    EVT_UPDATE_UI(wbID_TASK_INSERT_FUNCTION, wbDialogModule::OnUpdateInsertFunction)

    EVT_MENU(wbID_SHOW_SWITCHER_DIALOG, wbDialogModule::OnShowSwitcher)

    // iPhone

    EVT_MENU(wbID_NEW_IPHONE_FRAME, wbDialogModule::OnNewFrame)
    EVT_MENU(wbID_NEW_IPHONE_PANEL, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_IPHONE_SCROLLED_WINDOW, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_IPHONE_BUTTON, wbDialogModule::OnNewControl)
    EVT_MENU(wbID_NEW_IPHONE_BITMAP_BUTTON, wbDialogModule::OnNewControl)

    EVT_UPDATE_UI(wbID_NEW_IPHONE_FRAME, wbDialogModule::OnUpdateNewFrame)
    EVT_UPDATE_UI(wbID_NEW_IPHONE_BUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_IPHONE_BITMAP_BUTTON, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_IPHONE_PANEL, wbDialogModule::OnUpdateNewControl)
    EVT_UPDATE_UI(wbID_NEW_IPHONE_SCROLLED_WINDOW, wbDialogModule::OnUpdateNewControl)

END_EVENT_TABLE()

/// Constructor.
wbDialogModule::wbDialogModule()
{
    SetPriority(pmMEDIUM_PRIORITY);

    m_editorSplitterSize = 200;
    m_propertyEditorSplitterSize = 100;
    m_propertyEditorWindowSize = -1;

    m_lastProjectForConfig = NULL;
    m_newElementMenu = NULL;
}

bool wbDialogModule::OnInit()
{
    wbProxy::InitialiseStandardIdentifiers();
    wbProxy::InitialiseForwardDeclarations();
    return true;
}

bool wbDialogModule::OnInitUI()
{
    return true;
}

void wbDialogModule::OnExit()
{
    wbProxy::CleanupStandardIdentifiers();
    wbEventHandlerInfos::ClearCache();
    if (m_newElementMenu)
        delete m_newElementMenu;
    m_newElementMenu = NULL;
}

/// Called to add permanent (document-independent) menu items to
/// the menubar for the main window or undocked window.
bool wbDialogModule::AddPermanentMenuItems(wxMenuBar* menuBar, bool undockedFrame)
{
    wxMenu *elementMenu = new wxMenu;

    wxMenu* staticMenu = new wxMenu;
    wxMenu* buttonMenu = new wxMenu;
    wxMenu* listsMenu = new wxMenu;
    wxMenu* textMenu = new wxMenu;
    wxMenu* rangeMenu = new wxMenu;
    wxMenu* pickerMenu = new wxMenu;
    wxMenu* bookMenu = new wxMenu;
    wxMenu* sizerMenu = new wxMenu;
    wxMenu* windowMenu = new wxMenu;
    wxMenu* advancedMenu = new wxMenu;

    buttonMenu->Append(wbID_NEW_BUTTON, wbPrependCtrlAccel(_("Add wxButton\tCtrl+Alt+B")), _("Adds a wxButton."));
    buttonMenu->Append(wbID_NEW_BITMAP_BUTTON, _("Add wxBitmapButton\tCtrl+Alt+P"), _("Adds a wxBitmapButton."));
    buttonMenu->Append(wbID_NEW_TOGGLEBUTTON, _("Add wxToggleButton"), _("Adds a wxToggleButton."));
    buttonMenu->Append(wbID_NEW_SPINBUTTON, _("Add wxSpinButton\tCtrl+Alt+N"), _("Adds a wxSpinButton"));
    buttonMenu->Append(wbID_NEW_RADIOBUTTON, _("Add wxRadioButton\tCtrl+Alt+R"), _("Adds a wxRadioButton."));
    buttonMenu->Append(wbID_NEW_CHECKBOX, _("Add wxCheckBox\tCtrl+Alt+C"), _("Adds a wxCheckBox."));
    buttonMenu->Append(wbID_NEW_CONTEXT_HELP_BUTTON, _("Add wxContextHelpButton"), _("Adds a wxContextHelpButton."));

    buttonMenu->AppendSeparator();
    buttonMenu->Append(wbID_NEW_SPACER, _("Add Spacer\tCtrl+Alt+Space"), _("Adds a spacer."));

    listsMenu->Append(wbID_NEW_LISTBOX, _("Add wxListBox\tCtrl+Alt+L"), _("Adds a wxListBox."));
    listsMenu->Append(wbID_NEW_COMBOBOX, _("Add wxComboBox\tCtrl+Alt+Y"), _("Adds a wxComboBox."));
    listsMenu->Append(wbID_NEW_CHOICE, _("Add wxChoice\tCtrl+Alt+U"), _("Adds a wxChoice."));
    listsMenu->Append(wbID_NEW_CHECKLISTBOX, _("Add wxCheckListBox"), _("Adds a wxCheckListBox."));
    listsMenu->Append(wbID_NEW_LISTCTRL, _("Add wxListCtrl"), _("Adds a wxListCtrl."));
    listsMenu->Append(wbID_NEW_RADIOBOX, _("Add wxRadioBox\tCtrl+Alt+O"), _("Adds a wxRadioBox."));
#if wbUSE_COMBOCTRL
    listsMenu->Append(wbID_NEW_COMBOCTRL, _("Add wxComboCtrl"), _("Adds a wxComboCtrl."));
    listsMenu->Append(wbID_NEW_OWNERDRAWNCOMBOBOX, _("Add wxOwnerDrawnComboBox"), _("Adds a wxOwnerDrawnComboBox."));
    listsMenu->Append(wbID_NEW_BITMAPCOMBOBOX, _("Add wxBitmapComboBox"), _("Adds a wxBitmapComboBox."));
#endif
#if wbUSE_SIMPLEHTMLLISTBOX
    listsMenu->Append(wbID_NEW_HTMLLISTBOX, _("Add wxHtmlListBox"), _("Adds a wxHtmlListBox."));
    listsMenu->Append(wbID_NEW_SIMPLEHTMLLISTBOX, _("Add wxSimpleHtmlListBox"), _("Adds a wxSimpleHtmlListBox."));
#endif

    textMenu->Append(wbID_NEW_TEXTCTRL_SINGLE, _("Add wxTextCtrl (single-line)\tCtrl+Alt+T"), _("Adds a single-line wxTextCtrl."));
    textMenu->Append(wbID_NEW_TEXTCTRL_MULTIPLE, _("Add wxTextCtrl (multiline)\tCtrl+Alt+M"), _("Adds a multiline wxTextCtrl."));
#if wbUSE_RICHTEXTCTRL
    textMenu->Append(wbID_NEW_RICHTEXTCTRL, _("Add wxRichTextCtrl"), _("Adds a wxRichTextCtrl."));
#endif
    textMenu->Append(wbID_NEW_SEARCHCTRL, _("Add wxSearchCtrl"), _("Adds a wxSearchCtrl."));

    rangeMenu->Append(wbID_NEW_SCROLLBAR, _("Add wxScrollBar"), _("Adds a wxScrollBar."));
    rangeMenu->Append(wbID_NEW_SPINCTRL, _("Add wxSpinCtrl\tCtrl+Alt+S"), _("Adds a wxSpinCtrl."));
    rangeMenu->Append(wbID_NEW_SLIDER, wbPrependCtrlAccel(_("Add wxSlider\tCtrl+Alt+E")), _("Adds a wxSlider."));

    bookMenu->Append(wbID_NEW_NOTEBOOK, _("Add wxNotebook"), _("Adds a wxNotebook."));
#if wbUSE_AUI_SUPPORT
    bookMenu->Append(wbID_NEW_AUINOTEBOOK, _("Add wxAuiNotebook"), _("Adds a wxAuiNotebook."));
#endif
    bookMenu->Append(wbID_NEW_LISTBOOK, _("Add wxListbook"), _("Adds a wxListbook."));
    bookMenu->Append(wbID_NEW_CHOICEBOOK, _("Add wxChoicebook"), _("Adds a wxChoicebook."));
#if wbUSE_TREEBOOK
    bookMenu->Append(wbID_NEW_TREEBOOK, _("Add wxTreebook"), _("Adds a wxTreebook."));
#endif
#if wbUSE_TOOLBOOK
    bookMenu->Append(wbID_NEW_TOOLBOOK, _("Add wxToolbook"), _("Adds a wxToolbook."));
#endif

    pickerMenu->Append(wbID_NEW_DATEPICKERCTRL, _("Add wxDatePickerCtrl"), _("Adds a wxDatePickerCtrl."));

#if wbUSE_FONTPICKER && wbUSE_COLOURPICKER && wbUSE_FILEPICKER && wbUSE_DIRPICKER
    pickerMenu->Append(wbID_NEW_COLOURPICKERCTRL, _("Add wxColourPickerCtrl"), _("Adds a wxColourPickerCtrl."));
    pickerMenu->Append(wbID_NEW_FONTPICKERCTRL, _("Add wxFontPickerCtrl"), _("Adds a wxFontPickerCtrl."));
    pickerMenu->Append(wbID_NEW_FILEPICKERCTRL, _("Add wxFilePickerCtrl"), _("Adds a wxFilePickerCtrl."));
    pickerMenu->Append(wbID_NEW_DIRPICKERCTRL, _("Add wxDirPickerCtrl"), _("Adds a wxDirPickerCtrl."));
#endif

    staticMenu->Append(wbID_NEW_STATIC_TEXT, _("Add wxStaticText\tCtrl+Alt+A"), _("Adds a wxStaticText."));
    staticMenu->Append(wbID_NEW_STATIC_BITMAP, _("Add wxStaticBitmap\tCtrl+Alt+Q"), _("Adds a wxStaticBitmap."));
    staticMenu->Append(wbID_NEW_STATIC_BOX, _("Add wxStaticBox\tCtrl+Alt+K"), _("Adds a wxStaticBox."));
    staticMenu->Append(wbID_NEW_STATIC_LINE_HORIZ, _("Add wxStaticLine (horizontal)\tCtrl+Alt+I"), _("Adds a horizontal wxStaticLine."));
    staticMenu->Append(wbID_NEW_STATIC_LINE_VERT, _("Add wxStaticLine (vertical)\tCtrl+Alt+J"), _("Adds a vertical wxStaticLine."));
    staticMenu->Append(wbID_NEW_GAUGE, _("Add wxGauge\tCtrl+Alt+G"), _("Adds a wxGauge."));
#if wbUSE_ANIMATIONCTRL
    staticMenu->Append(wbID_NEW_ANIMATIONCTRL, _("Add wxAnimationCtrl"), _("Adds a wxAnimationCtrl."));
#endif

    windowMenu->Append(wbID_NEW_PANEL, _("Add wxPanel\tCtrl+Alt+Z"), _("Adds a wxPanel."));
    windowMenu->Append(wbID_NEW_SCROLLED_WINDOW, _("Add wxScrolledWindow"), _("Adds a wxScrolledWindow."));
    windowMenu->Append(wbID_NEW_SPLITTER_WINDOW, _("Add wxSplitterWindow"), _("Adds a wxSplitterWindow."));
    windowMenu->Append(wbID_NEW_SASH_WINDOW, _("Add wxSashWindow"), _("Adds a wxSashWindow."));
    windowMenu->Append(wbID_NEW_SASH_LAYOUT_WINDOW, _("Add wxSashLayoutWindow"), _("Adds a wxSashLayoutWindow."));
#if wbUSE_WIZARD
    windowMenu->Append(wbID_NEW_WIZARD_PAGE, _("Add wxWizardPage"), _("Adds a wxWizardPage."));
#endif
#if wbUSE_STATUSBAR
    windowMenu->Append(wbID_NEW_STATUSBAR, _("Add wxStatusBar"), _("Adds a wxStatusBar."));
#endif
#if wbUSE_COLLAPSIBLEPANE
    windowMenu->Append(wbID_NEW_COLLAPSIBLEPANE, _("Add wxCollapsiblePane"), _("Adds a wxCollapsiblePane."));
#endif

    advancedMenu->Append(wbID_NEW_FOREIGN, wbPrependCtrlAccel(_("Add Foreign Window\tCtrl+Alt+F")), _("Adds a foreign window."));
    advancedMenu->Append(wbID_NEW_TREECTRL, _("Add wxTreeCtrl"), _("Adds a wxTreeCtrl."));
    advancedMenu->Append(wbID_NEW_DIRCTRL, _("Add wxDirCtrl"), _("Adds a wxDirCtrl."));
    advancedMenu->Append(wbID_NEW_CALENDARCTRL, _("Add wxCalendarCtrl"), _("Adds a wxCalendarCtrl."));
    advancedMenu->Append(wbID_NEW_GRID, _("Add wxGrid"), _("Adds a wxGrid."));
    advancedMenu->Append(wbID_NEW_HTML_WINDOW, _("Add wxHtmlWindow"), _("Adds a wxHtmlWindow."));
    advancedMenu->Append(wbID_NEW_GLCANVAS, _("Add wxGLCanvas"), _("Adds a wxGLCanvas."));
#if wbUSE_HYPERLINKCTRL
    advancedMenu->Append(wbID_NEW_HYPERLINKCTRL, _("Add wxHyperlinkCtrl"), _("Adds a wxHyperlinkCtrl."));
#endif
#if wbUSE_MEDIACTRL
    advancedMenu->Append(wbID_NEW_MEDIACTRL, _("Add wxMediaCtrl"), _("Adds a wxMediaCtrl"));
#endif

    sizerMenu->Append(wbID_NEW_SIZER_BOX_HORIZ, wbPrependCtrlAccel(_("Add wxBoxSizer (horizontal)\tCtrl+Alt+H")), _("Adds a horizontal wxBoxSizer."));
    sizerMenu->Append(wbID_NEW_SIZER_BOX_VERT, wbPrependCtrlAccel(_("Add wxBoxSizer (vertical)\tCtrl+Alt+V")), _("Adds a vertical wxBoxSizer."));
    sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_HORIZ, _("Add wxStaticBoxSizer (horizontal)"), _("Adds a horizontal wxStaticBoxSizer."));
    sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_VERT, _("Add wxStaticBoxSizer (vertical)"), _("Adds a vertical wxStaticBoxSizer."));
    sizerMenu->Append(wbID_NEW_SIZER_GRID, _("Add wxGridSizer"), _("Adds a wxGridSizer."));
    sizerMenu->Append(wbID_NEW_SIZER_FLEX, _("Add wxFlexGridSizer"), _("Adds a wxFlexGridSizer."));
#if wbUSE_GRID_BAG_SIZER
    // if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_GRIDBAGSIZER))
        sizerMenu->Append(wbID_NEW_SIZER_GRID_BAG, _("Add wxGridBagSizer"));
#endif
#if wbUSE_STDDIALOGBUTTONSIZER
    sizerMenu->Append(wbID_NEW_STDDIALOGBUTTONSIZER, _("Add wxStdDialogButtonSizer"), _("Adds a wxStdDialogButtonSizer."));
#endif

    elementMenu->Append(wbID_DOC_NEW_DIALOG, _("Add &Dialog"), _("Adds a top-level wxDialog."));
    elementMenu->Append(wbID_DOC_NEW_PANEL, _("Add Top-Level &Panel"), _("Adds a top-level wxPanel."));
#if wbUSE_WIZARD
    elementMenu->Append(wbID_NEW_WIZARD, _("Add &Wizard"), _("Adds a wxWizard."));
#endif
#if wbUSE_FRAME_EDITOR
    elementMenu->Append(wbID_NEW_FRAME, _("Add &Frame"), _("Adds a wxFrame."));
#endif
#if wbUSE_PROPERTYSHEETDIALOG
    // if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_PROPERTYSHEETDIALOG))
        elementMenu->Append(wbID_NEW_PROPERTYSHEETDIALOG, _("Add P&roperty Sheet Dialog"), _("Adds a wxPropertySheetDialog."));
#endif
#if wbUSE_ARBITRARY_TOP_LEVEL_CLASSES
    elementMenu->Append(wbID_NEW_TOP_LEVEL_CLASS, _("Add W&indow at Top Level"), _("Adds an arbitrary window class as a top-level element."));
#endif

    elementMenu->Append(wbID_NEW_STANDALONE_MENU, _("Add &Menu"), _("Adds a standalone wxMenu."));
    elementMenu->Append(wbID_NEW_STANDALONE_MENUBAR, _("Add &Menubar"), _("Adds a standalone wxMenuBar."));

    elementMenu->Append(wbID_DOC_NEW_IMAGE, _("Add &Image"), _("Adds an image."));
    elementMenu->Append(wbID_DOC_NEW_NOTE_TEXT, _("Add &Text Document"), _("Adds a text document."));
    elementMenu->Append(wbID_DOC_NEW_NOTE_FOLDER, _("Add &Folder"), _("Adds a folder."));
    elementMenu->AppendSeparator();
    elementMenu->Append(wbID_NEW_APP, _("Add &Application Class"), _("Adds an application class."));
#if wbUSE_SOURCEEDITOR
    elementMenu->AppendSeparator();
    elementMenu->Append(wbID_ADD_SOURCE_FILES, _("Add &Source Files"), _("Adds a source file."));
#endif
    elementMenu->AppendSeparator();
    elementMenu->Append(wbID_TEST_DIALOG, _("&Test Window\tF5"), _("Tests the window."));
    elementMenu->Append(wbID_TEST_XRC, _("Test &XRC Window\tF6"), _("Tests the window using XRC."));
    elementMenu->Append(wbID_REFRESH_LAYOUT, _("&Refresh Window\tF7"), _("Refreshes the selected window."));
    elementMenu->Append(wbID_REGENERATE_ALL, _("Re&generate All"), _("Regenerates code for whole project."));
    elementMenu->AppendSeparator();
    elementMenu->Append(wbID_NEW_STATIC, _("Static Controls"), staticMenu);
    elementMenu->Append(wbID_NEW_BUTTON_ELEMENT, _("Buttons"), buttonMenu);
    elementMenu->Append(wbID_NEW_LIST_ELEMENT, _("Lists"), listsMenu);
    elementMenu->Append(wbID_NEW_FIELD_ELEMENT, _("Text"), textMenu);
    elementMenu->Append(wbID_NEW_RANGE_ELEMENT, _("Range"), rangeMenu);
    elementMenu->Append(wbID_NEW_PICKER, _("Pickers"), pickerMenu);
    elementMenu->Append(wbID_NEW_BOOK, _("Books"), bookMenu);
    elementMenu->Append(wbID_NEW_WINDOW, _("Containers"), windowMenu);
    elementMenu->Append(wbID_NEW_ADVANCED, _("Advanced"), advancedMenu);
    elementMenu->Append(wbID_NEW_SIZER, _("Sizers"), sizerMenu);
#if 0
    elementMenu->AppendSeparator();
    elementMenu->Append(pmID_DOC_DEL, _("&Delete Element"));
#endif
#if wbUSE_FRAME_EDITOR || wbUSE_TOOLBAR
    elementMenu->AppendSeparator();
#endif
#if wbUSE_FRAME_EDITOR
    wxMenu* menuBarMenu = new wxMenu;
    menuBarMenu->Append(wbID_NEW_MENUBAR, _("Add wxMenuBar"));
    menuBarMenu->AppendSeparator();
    menuBarMenu->Append(wbID_NEW_MENU, _("Add menu"));
    menuBarMenu->Append(wbID_NEW_MENU_ITEM, _("Add menu item"));
    menuBarMenu->Append(wbID_NEW_SUBMENU, _("Add submenu"));
    menuBarMenu->AppendSeparator();
    menuBarMenu->Append(wbID_NEW_MENU_SEPARATOR, _("Add separator"));

    elementMenu->Append(wbID_NEW_MENU_MENU, _("Menubar"), menuBarMenu);
#endif
#if wbUSE_TOOLBAR
    wxMenu* toolBarMenu = new wxMenu;
    toolBarMenu->Append(wbID_NEW_TOOLBAR, _("Add wxToolBar"));
#if wbUSE_AUI_TOOLBAR
    toolBarMenu->Append(wbID_NEW_AUI_TOOLBAR, _("Add wxAuiToolBar"));
#endif
    toolBarMenu->AppendSeparator();
    toolBarMenu->Append(wbID_NEW_TOOL_BUTTON, _("Add button tool"));
    toolBarMenu->Append(wbID_NEW_TOOL_CHOICE, _("Add wxChoice tool"));
    toolBarMenu->Append(wbID_NEW_TOOL_COMBOBOX, _("Add wxComboBox tool"));
    toolBarMenu->Append(wbID_NEW_TOOL_TEXTCTRL, _("Add wxTextCtrl tool"));
    toolBarMenu->Append(wbID_NEW_TOOL_SPINCTRL, _("Add wxSpinCtrl tool"));
    toolBarMenu->AppendSeparator();
    toolBarMenu->Append(wbID_NEW_TOOL_SEPARATOR, _("Add separator"));

    elementMenu->Append(wbID_NEW_TOOL_MENU, _("Toolbar"), toolBarMenu);
#endif

    int menuIndex = menuBar->FindMenu(_("&Edit"));
    if (menuIndex == wxNOT_FOUND)
        menuBar->Append(elementMenu, _("E&lement"));
    else
        menuBar->Insert(menuIndex+1, elementMenu, _("E&lement"));
    
	return true;
}

/// Called to add permanent (document-independent) tools to
/// the main toolbar for the main window or undocked window.
bool wbDialogModule::AddPermanentToolBarItems(wxToolBar* toolBar, bool undocked)
{
	return true;
}

/// Called to add zero or more pages to the settings dialog.
/// TODO: some way of specifying applying changes to views.
bool wbDialogModule::AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent)
{
    dialog->AddPanel(_("Help"), new wbHelpSettingsPage(panelParent));
    dialog->AddPanel(_("Project"), new wbProjectSettingsPage(panelParent));
    dialog->AddPanel(_("C++ Generation"), new wbCPPCodeGenerationSettingsPage(panelParent));
    dialog->AddPanel(_("XRC Generation"), new wbXRCCodeGenerationSettingsPage(panelParent));
    dialog->AddPanel(_("Resources"), new wbResourceSettingsPage(panelParent));
#if wbUSE_CUSTOM_CONTROLS
    dialog->AddPanel(_("Custom Controls"), new wbCustomControlSettingsPage(panelParent));
#endif
#if wbUSE_CUSTOM_COMMANDS
    dialog->AddPanel(_("Custom Commands"), new wbCustomCommandSettingsPage(panelParent));
#endif
    dialog->AddPanel(_("Templates"), new wbTemplateSettingsPage(panelParent));
    dialog->AddPanel(_("Formatting"), new wbFormattingSettingsPage(panelParent));

#if wbUSE_EDITOR_SETTINGS
    dialog->AddPanel(_("Code Editor"), new wbEditorSettingsPage(panelParent));
    dialog->AddPanel(_("Code Editor/Styles"), new wbEditorStylesSettingsPage(panelParent));
#endif

#if wbUSE_CONFIGURATION
    dialog->AddPanel(_("Configurations"), new wbConfigurationSettingsPage(wbCONFIG_PAGE_STYLE_FULL, NULL, panelParent, wxID_ANY, wxDefaultPosition,
                                                                          wxSize(200, 100)));
    dialog->AddPanel(_("Paths"), new wbPathSettingsPage(panelParent, wxID_ANY, wxDefaultPosition, wxSize(200, 100)));
#endif
#if wbUSE_DEFAULTS_PAGE
    dialog->AddPanel(_("Global Defaults"), new wbGlobalDefaultsSettingsPage(panelParent, wxID_ANY, wxDefaultPosition, wxSize(200, 100)));
#endif

    return true;
}

// Called just before the project is opened. If
// it returns FALSE, the open is vetoed.
bool wbDialogModule::OnProjectOpenPre(pmProject* project, const wxString& filename)
{
#if wbUSE_CUSTOM_COMMANDS
    // TODO: check filename is returned from project at this point
    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, wxEmptyString, wxT("before-project-load"));
#endif

    return true;
}

/// Called just after the project has been read, e.g. to do
/// final initialisation such as linking structures.
// bool wbDialogModule::ProjectPostLoad(pmProject* project)
bool wbDialogModule::OnProjectOpenPost(pmProject* project, const wxString& filename)
{
    LinkProxies(project->GetProjectRootNode());

    // Read external symbol files if defined by the user for this project,
    // so we don't duplicate identifiers.
    ReadExternalSymbols(project);

#if wbUSE_CONFIGURATION
    // Set up any initial configuration, if necessary
    AddInitialConfigurations(project);

    UpdateConfigSelector(project);
#endif
    
    if (!CheckProjectIntegrity(project))
    {
        wxString msg(_("Sorry, this project cannot be opened as-is; it may contain elements\ncreated with a different version of DialogBlocks.\nDo you wish to delete the unrecognised elements (OK), or cancel the project open operation (Cancel)?"));
        if (wxOK == wxMessageBox(msg, _("DialogBlocks Project Problem"), wxICON_QUESTION|wxOK|wxCANCEL, wxGetApp().GetTopWindow()))
        {
            DeleteInconsistentElements(project);
            project->SetModified(true);
        }
        else
        {
            // Will indicate to calling code to close/delete this project
            return false;
        }
    }
    
#if wbUSE_CUSTOM_COMMANDS
    // TODO: check filename is returned from project at this point
    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, wxEmptyString, wxT("after-project-load"));
#endif

#if wbUSE_INTEGRITY_CHECKER
    wxGetApp().GetIntegrityChecker().ClearErrors();
    wxGetApp().GetIntegrityChecker().AutoCheck();
#endif

    return true;
}

// Called before the project is saved.
bool wbDialogModule::OnProjectSavePre(pmProject* project, const wxString& filename)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
        project->SetXmlEncoding(clientData->m_projectEncoding);

	wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
	if (dialogDoc)
	{
		wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
		if (view)
		{
            if (clientData && clientData->GetAutoSaving())
            {
                // Don't close editor controls if auto-saving. Better to have slightly
                // out of date save file than muck up the focus.
            }
            else
			    view->ClosePropertyEditorControls();
		}
	}
#if wbUSE_CUSTOM_COMMANDS
    // TODO: check filename is returned from project at this point
    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, wxEmptyString, wxT("before-project-save"));
#endif

    return true;
}

// Called after the project is saved.
bool wbDialogModule::OnProjectSavePost(pmProject* project, const wxString& filename)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
    {
        wxString fullPath = clientData->m_xrcFilename;
        if (!fullPath.IsEmpty())
            ExportXRC(project, false);
    }

#if defined(__WXMAC__) && !wxCHECK_VERSION(2,9,0)
    wxFileName fn(filename) ;
    fn.MacSetDefaultTypeAndCreator() ;
#endif

#if wbUSE_CUSTOM_COMMANDS
    // TODO: check filename is returned from project at this point
    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, wxEmptyString, wxT("after-project-save"));
#endif

    // Finally, save the resource archive, if necessary.
    CreateZipResourceArchive(project);

    // Create a C++ file from the XRC files, if necessary
    CreateCPPFileContainingXRC(project);

    // Clear auto-save data for this file so we don't try to recover from a potentially autodated file
    wxGetApp().GetAutoSave().ClearAutoSaveInfo(wxT("AutoSaveFiles"), * pmGetProjectManager().GetConfig(), filename);

    wxString autoSaveFile = wxGetApp().GetAutoSave().GetAutoSaveFileName(filename);
    if (wxFileExists(autoSaveFile))
        wxRemoveFile(autoSaveFile);

    // Regenerate any project file if necessary
    if (GetSelectedConfiguration() && GetSelectedConfiguration()->GetTemplateName() == wxT("VC++ Project"))
        SaveProjectFilesIfNecessary(project);

    return true;
}

// Called just after a new project object has been created.
// If this function returns false, the creation is vetoed.
// This function is called for both new project creation and
// when a project is opened.
bool wbDialogModule::OnProjectCreate(pmProject* project)
{
    // Provide some client data, so we can store the XRC
    // filename and other data.
    project->SetClientData(GetClassInfo(), new wbDialogModuleClientData);
    return true;
}

// Called just before the project is closed.
bool wbDialogModule::OnProjectClosePre(pmProject* project)
{
#if wbUSE_CONFIGURATION
    if (wxGetApp().IsProcessRunning() && wxGetApp().GetBuildProject() == project)
    {
        if (!wxGetApp().KillCurrentProcess(true))
            return false;
    }
#endif

#if wbUSE_INTEGRITY_CHECKER
    wxGetApp().GetIntegrityChecker().ClearErrors();
    wbSuppressIntegrityChecking::StartSuppressAutoCheck();
#endif

    return true;
}

// Called just before the project is closed.
bool wbDialogModule::OnProjectClosePost(pmProject* project)
{
#if wbUSE_INTEGRITY_CHECKER
    wbSuppressIntegrityChecking::EndSuppressAutoCheck();
#endif

    return true;
}

// Allows app to make file writeable, e.g. by using version control. If returns
// true, no more modules are send OnFileReadOnly
bool wbDialogModule::OnFileReadOnly(pmProject* project, const wxString& filename)
{
#if wbUSE_CUSTOM_COMMANDS
    wbCustomCommandParameters params;
    params.m_eventId = wxT("write-to-readonly-file");
    
    if (project)
    {
        params.m_fullProjectPath = project->GetFilename();
        params.m_projectDir = project->GetProjectFolder();
        params.m_projectName = wxFileNameFromPath(project->GetFilename());
    }
    
    params.m_filename = filename;
        
    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(params);                
#endif
    return true;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
bool wbDialogModule::ProjectEnumerateAttributes(pmProject* project, pmVariantArray& attributes)
{
    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(GetClassInfo()), wbDialogModuleClientData);
    wxASSERT (clientData != NULL);
    if (!clientData)
        return false;
    
    // attributes.Add(wxVariant(clientData->m_fileFormat, _T("file_format")));
    attributes.Add(wxVariant(clientData->m_xrcFilename, _T("xrc_filename")));
    // attributes.Add(wxVariant(clientData->m_convertImagesToXPM, _T("convert_images_to_xpm")));
    attributes.Add(wxVariant(clientData->m_imageMode, _T("image_mode")));

    attributes.Add(wxVariant(clientData->m_inlineImages, _T("inline_images")));
    attributes.Add(wxVariant(clientData->m_generateCPPForXRC, _T("generate_cpp_for_xrc")));
    attributes.Add(wxVariant((long) clientData->m_workingMode, _T("working_mode")));
    attributes.Add(wxVariant(clientData->m_useHelpForTooltips, _T("use_help_text_for_tooltips")));
    attributes.Add(wxVariant(clientData->m_translateStrings, _T("translate_strings")));
    attributes.Add(wxVariant(clientData->m_makeUnicodeStrings, _T("make_unicode_strings")));
    attributes.Add(wxVariant(clientData->m_extractStrings, _T("extract_strings")));
    attributes.Add(wxVariant(clientData->m_userName, _T("user_name")));
    attributes.Add(wxVariant(clientData->m_copyright, _T("copyright_string")));
    attributes.Add(wxVariant(clientData->m_resourcePrefix, _T("resource_prefix")));
    attributes.Add(wxVariant(clientData->m_useTwoStepConstruction, _T("use_two_step_construction")));
    attributes.Add(wxVariant(clientData->m_useEnums, _T("use_enums")));
    attributes.Add(wxVariant(clientData->m_sizerPixelCompatibility, wxT("use_sizer_pixel_compatibility")));
    attributes.Add(wxVariant(clientData->m_generateForXRCEd, _T("generate_for_xrced")));
    attributes.Add(wxVariant(clientData->m_generateVirtualEventHandlers, _T("generate_virtual_eventhandlers")));
    attributes.Add(wxVariant(clientData->m_platform, _T("current_platform")));
    attributes.Add(wxVariant(clientData->m_targetVersion, _T("target_wx_version")));
    attributes.Add(wxVariant(clientData->m_appKind, _T("app_kind")));

    // Templates
    attributes.Add(wxVariant(clientData->m_cppHeaderComment, _T("cpp_header_comment")));
    attributes.Add(wxVariant(clientData->m_cppImplementationComment, _T("cpp_implementation_comment")));
    attributes.Add(wxVariant(clientData->m_cppSymbolsFileComment, _T("cpp_symbols_file_comment")));
    attributes.Add(wxVariant(clientData->m_cppHeaderPreamble, _T("cpp_header_preamble")));
    attributes.Add(wxVariant(clientData->m_cppImplementationPreamble, _T("cpp_implementation_preamble")));
    attributes.Add(wxVariant(clientData->m_cppFunctionDeclarationComment, _T("cpp_function_declaration_comment")));
    attributes.Add(wxVariant(clientData->m_cppFunctionImplementationComment, _T("cpp_function_implementation_comment")));

    // Resources
    attributes.Add(wxVariant(clientData->m_resourceHeader, _T("resource_file_header")));
    attributes.Add(wxVariant(clientData->m_resourceImplementation, _T("resource_file_implementation")));
    attributes.Add(wxVariant(clientData->m_resourceClassName, _T("resource_class_name")));

    // App
    attributes.Add(wxVariant(clientData->m_appClassHeader, _T("app_file_header")));
    attributes.Add(wxVariant(clientData->m_appClassImplementation, _T("app_file_implementation")));
    attributes.Add(wxVariant(clientData->m_appClassName, _T("app_class_name")));
    attributes.Add(wxVariant(clientData->m_generateAppClass, _T("generate_app_class")));

    // List of filenames for include files to search for identifiers
    attributes.Add(wxVariant(clientData->m_externalSymbolFilenames, _T("external_symbol_filenames")));

    // Current configuration
    attributes.Add(wxVariant(clientData->m_configuration, _T("configuration")));

    // Encoding for source files
    attributes.Add(wxVariant(clientData->m_sourceEncoding, _T("source_encoding")));

    // Encoding for XRC files
    attributes.Add(wxVariant(clientData->m_xrcEncoding, _T("xrc_encoding")));

    // Encoding for project files
    attributes.Add(wxVariant(clientData->m_projectEncoding, _T("project_encoding")));

    // Archive for resources
    attributes.Add(wxVariant(clientData->m_resourceArchive, _T("resource_archive")));

    // File type
    attributes.Add(wxVariant((long) clientData->m_textFileType, _T("text_file_type")));

    // Whether to use tabs
    attributes.Add(wxVariant((bool) clientData->m_useTabs, _T("use_tabs")));

    // Number of spaces per indent
    attributes.Add(wxVariant((long) clientData->m_indentSize, _T("indent_size")));

    // Whitespace after function return type
    attributes.Add(wxVariant(clientData->m_whiteSpaceAfterReturnType, _T("whitespace_after_return_type")));

    // Filename for generated C++ file of XRC resources
    attributes.Add(wxVariant(clientData->m_resourceCPP, _T("resource_xrc_cpp")));

    // Use archive for resources
    attributes.Add(wxVariant(clientData->m_useResourceArchive, _T("use_resource_archive")));

    // Generate C++ (mutually exclusive with above)
    attributes.Add(wxVariant(clientData->m_useResourceCPP, _T("use_generated_xrc_cpp")));

    // Generate XRC per element even when there is no XRC filename
    attributes.Add(wxVariant(clientData->m_alwaysGenerateXRC, _T("always_generate_xrc")));

    // Use Id name for Name in C++ code if Name not specified
    attributes.Add(wxVariant(clientData->m_useIdNameForName, _T("use_id_name_for_name")));    

    attributes.Add(wxVariant(clientData->m_archiveXrcFiles, _T("archive_xrc_files")));
    attributes.Add(wxVariant(clientData->m_archiveImageFiles, _T("archive_image_files")));
    attributes.Add(wxVariant(clientData->m_archiveAllImageFiles, _T("archive_all_image_files")));
    attributes.Add(wxVariant(clientData->m_xrcRetainRelativePaths, _T("xrc_retain_relative_paths")));
    attributes.Add(wxVariant(clientData->m_xrcGenerateIdTags, _T("xrc_generate_id_tags")));
    attributes.Add(wxVariant(clientData->m_xrcUseNameProperty, _T("xrc_use_name_property")));

    // Whether makefile needs updating
//    attributes.Add(wxVariant(clientData->m_makefileDirty, _T("makefile_dirty")));

    return true;
}

/*
static bool wbReadClientDataSetting(pmProject* project, const wxVariant& attribute, const wxString& match, bool& value)
{
    if (attribute.GetName() == match)
    {
        wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
        wxASSERT (clientData != NULL);
        if (!clientData)
            return false;
        
        value = attribute.GetBool();
        return false;
    }
    return true;
}
*/

/// Recognise an attribute read from the index file.
bool wbDialogModule::ProjectRecogniseAttribute(pmProject* project, const wxVariant& attribute)
{
    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(GetClassInfo()), wbDialogModuleClientData);
    wxASSERT (clientData != NULL);
    if (!clientData)
        return false;
    
    wxString name(attribute.GetName());
    if (name == _T("xrc_filename"))
    {
        clientData->m_xrcFilename = attribute.GetString();
        return true;
    }
#if 0
    else if (name == _T("file_format"))
    {
        clientData->m_fileFormat = attribute.GetString();
        return true;
    }
#endif
    else if (name == _T("convert_images_to_xpm"))
    {
        // Obsolete
        // clientData->m_convertImagesToXPM = attribute.GetBool();
        if (attribute.GetBool())
            clientData->m_imageMode = wbIMAGE_MODE_CONVERT_TO_XPM;
        else
            clientData->m_imageMode = wbIMAGE_MODE_LOAD_IMAGE_AT_RUNTIME;
        return true;
    }
    else if (name == _T("image_mode"))
    {
        clientData->m_imageMode = (int) attribute.GetLong();
        // clientData->m_convertImagesToXPM = (clientData->m_imageMode == wbIMAGE_MODE_CONVERT_TO_XPM);
        return true;
    }
    else if (name == _T("inline_images"))
    {
        clientData->m_inlineImages = attribute.GetBool();
        return true;
    }
    else if (name == _T("generate_cpp_for_xrc"))
    {
        clientData->m_generateCPPForXRC= attribute.GetBool();
        if (clientData->m_generateCPPForXRC)
            clientData->m_workingMode = wbWORKING_MODE_CPP_FOR_XRC;
        return true;
    }
    else if (name == _T("working_mode"))
    {
        clientData->m_workingMode = (wbWorkingModeType) attribute.GetLong();
        return true;
    }
    else if (name == _T("use_help_text_for_tooltips"))
    {
        clientData->m_useHelpForTooltips = attribute.GetBool();
        return true;
    }
    else if (name == _T("use_two_step_construction"))
    {
        clientData->m_useTwoStepConstruction = attribute.GetBool();
        return true;
    }
    else if (name == _T("use_enums"))
    {
        clientData->m_useEnums = attribute.GetBool();
        return true;
    }
    else if (name == wxT("use_sizer_pixel_compatibility"))
    {
        clientData->m_sizerPixelCompatibility = attribute.GetBool();
        return true;
    }
    else if (name == _T("generate_for_xrced"))
    {
        clientData->m_generateForXRCEd = attribute.GetBool();
        return true;
    }
    else if (name == _T("generate_virtual_eventhandlers"))
    {
        clientData->m_generateVirtualEventHandlers = attribute.GetBool();
        return true;
    }
    else if (name == _T("translate_strings"))
    {
        clientData->m_translateStrings = attribute.GetBool();
        return true;
    }
    else if (name == _T("make_unicode_strings"))
    {
        clientData->m_makeUnicodeStrings = attribute.GetBool();
        return true;
    }
    else if (name == _T("extract_strings"))
    {
        clientData->m_extractStrings = attribute.GetBool();
        return true;
    }
    else if (name == _T("user_name"))
    {
        clientData->m_userName = attribute.GetString();
        return true;
    }
    else if (name == _T("copyright_string"))
    {
        clientData->m_copyright = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_prefix"))
    {
        clientData->m_resourcePrefix = attribute.GetString();
        return true;
    }
    else if (name == _T("current_platform"))
    {
        clientData->m_platform = attribute.GetString();
        return true;
    }
    else if (name == _T("target_wx_version"))
    {
        clientData->m_targetVersion = attribute.GetString();
        return true;
    }
    else if (name == _T("app_kind"))
    {
        clientData->m_appKind = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_header_comment"))
    {
        clientData->m_cppHeaderComment = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_implementation_comment"))
    {
        clientData->m_cppImplementationComment = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_header_preamble"))
    {
        clientData->m_cppHeaderPreamble = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_implementation_preamble"))
    {
        clientData->m_cppImplementationPreamble = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_function_declaration_comment"))
    {
        clientData->m_cppFunctionDeclarationComment = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_function_implementation_comment"))
    {
        clientData->m_cppFunctionImplementationComment = attribute.GetString();
        return true;
    }
    else if (name == _T("cpp_symbols_file_comment"))
    {
        clientData->m_cppSymbolsFileComment = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_file_header"))
    {
        clientData->m_resourceHeader = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_file_implementation"))
    {
        clientData->m_resourceImplementation = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_class_name"))
    {
        clientData->m_resourceClassName = attribute.GetString();
        return true;
    }
    else if (name == _T("app_file_header"))
    {
        clientData->m_appClassHeader = attribute.GetString();
        return true;
    }
    else if (name == _T("app_file_implementation"))
    {
        clientData->m_appClassImplementation = attribute.GetString();
        return true;
    }
    else if (name == _T("app_class_name"))
    {
        clientData->m_appClassName = attribute.GetString();
        return true;
    }
    else if (name == _T("generate_app_class"))
    {
        clientData->m_generateAppClass = attribute.GetBool();
        return true;
    }
    else if (name == _T("external_symbol_filenames"))
    {
        // List of filenames for include files to search for identifiers
        clientData->m_externalSymbolFilenames = attribute.GetString();
        return true;
    }
    else if (name == _T("configuration"))
    {
        // Last configuration
        clientData->m_configuration = attribute.GetString();
        return true;
    }
    else if (name == _T("source_encoding"))
    {
        // Encoding for source files
        clientData->m_sourceEncoding = attribute.GetString();
        return true;
    }
    else if (name == _T("xrc_encoding"))
    {
        // Encoding for XRC files
        clientData->m_xrcEncoding = attribute.GetString();
        return true;
    }
    else if (name == _T("project_encoding"))
    {
        // Encoding for project files
        clientData->m_projectEncoding = attribute.GetString();
        return true;
    }
    else if (name == _T("text_file_type"))
    {
        // Encoding for project files
        clientData->m_textFileType = (int) attribute.GetLong();
        return true;
    }
    else if (name == _T("use_tabs"))
    {
        // Whether to use tabs
        clientData->m_useTabs = attribute.GetBool();
        return true;
    }
    else if (name == _T("indent_size"))
    {
        // Spaces per indent
        clientData->m_indentSize = (int) attribute.GetLong();
        return true;
    }
    else if (name == _T("whitespace_after_return_type"))
    {
        // Whitespace after function return type
        clientData->m_whiteSpaceAfterReturnType = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_archive"))
    {
        // Resource archive filename
        clientData->m_resourceArchive = attribute.GetString();
        return true;
    }
    else if (name == _T("resource_xrc_cpp"))
    {
        // Generated C++ filename for XRC resources
        clientData->m_resourceCPP = attribute.GetString();
        return true;
    }
    else if (name == _T("use_resource_archive"))
    {
        // Use resource archive
        clientData->m_useResourceArchive = attribute.GetBool();
        return true;
    }
    else if (name == _T("use_generated_xrc_cpp"))
    {
        // Use generated C++ file for XRC resources
        clientData->m_useResourceCPP = attribute.GetBool();
        return true;
    }
    else if (name == _T("always_generate_xrc"))
    {
        // Generate XRC per element even when there is no XRC filename
        clientData->m_alwaysGenerateXRC = attribute.GetBool();
        return true;
    }
    else if (name == _T("use_id_name_for_name"))
    {
        // Use "Id name" to generate unique Name in C++ code
        clientData->m_useIdNameForName = attribute.GetBool();
        return true;
    }
    else if (name == _T("archive_xrc_files"))
    {
        clientData->m_archiveXrcFiles = attribute.GetBool();
        return true;
    }
    else if (name == _T("archive_image_files"))
    {
        clientData->m_archiveImageFiles = attribute.GetBool();
        return true;
    }
    else if (name == _T("archive_all_image_files"))
    {
        clientData->m_archiveAllImageFiles = attribute.GetBool();
        return true;
    }
    else if (name == _T("xrc_retain_relative_paths"))
    {
        clientData->m_xrcRetainRelativePaths = attribute.GetBool();
        return true;
    }
    else if (name == _T("xrc_use_name_property"))
    {
        clientData->m_xrcUseNameProperty = attribute.GetBool();
        return true;
    }
    else if (name == _T("xrc_generate_id_tags"))
    {
        clientData->m_xrcGenerateIdTags = attribute.GetBool();
        return true;
    }

#if 0
    else if (name == _T("makefile_dirty"))
    {
        // Last configuration
        clientData->m_makefileDirty = attribute.GetBool();
        return true;
    }
#endif
    else
        return false;
}

/// Make makefile dirty (regenerate on next build)
void wbDialogModule::SetMakefileDirty(pmProject* project, wbConfigDataDocument* config, bool dirty, bool setForAllRelatedConfigs)
{
//    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(GetClassInfo()), wbDialogModuleClientData);
//    clientData->m_makefileDirty = dirty;

    if (setForAllRelatedConfigs || !config)
    {
        // Set all configurations if none specified
        wxList configs;
        if (config)
        {
            wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(config->GetTemplateName());

            GetConfigurations(project, configs, templ->GetDisplayName());
        }
        else
        {
            GetConfigurations(project, configs);
        }

        wxObjectList::compatibility_iterator node;
        for (node = configs.GetFirst(); node; node = node->GetNext())
        {
            wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
            doc->SetDirty(dirty);
        }
    }
    else
        config->SetDirty(dirty);

    // Only consider the project modified if a configuration was dirty,
    // to reduce the number of times the project is saved (slower than
    // redundant makefile regeneration)
    if (dirty && project)
        project->SetModified(true);
}

/// Make makefile dirty (regenerate on next build)
bool wbDialogModule::GetMakefileDirty(pmProject* project, wbConfigDataDocument* config)
{
    wbConfigDataDocument* doc = config;
    if (!doc)
        doc = GetSelectedConfiguration();
    if (!doc)
        return false;

    if (doc->GetDirty())
        return true;

#if 0    
    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(GetClassInfo()), wbDialogModuleClientData);
    if (clientData->m_makefileDirty)
        return true;
#endif

    // Check the makefile exists

    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
        return false;

    wxString projectMakefile = doc->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + templ->GetExpandedVariable(doc, wxT("Project makefile"), true);
    return !wxFileExists(projectMakefile);
}

/// Link up the proxy objects, recursively.
void wbDialogModule::LinkProxies(pmDocument* doc)
{
    wbProxy* parentProxy = NULL;
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc)
    {
        parentProxy = dialogDoc->GetProxy();

        wbDialogDocument* dialogDocParent = wxDynamicCast(doc->GetParent(), wbDialogDocument);

        // Use this opportunity to initialise any required data in the top-level
        // dialog document
        if (!dialogDocParent)
            dialogDoc->InitTopLevelDialogDocument();
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        wbDialogDocument* dialogChild = wxDynamicCast(childDoc, wbDialogDocument);
        if (dialogChild)
        {
            wbProxy* childProxy = dialogChild->GetProxy();
            if (childProxy && parentProxy)
            {
                parentProxy->AddChild(childProxy);
                
                // Also set the implementing proxy's parent, if necessary
                wbCustomCtrlProxy* customProxy = wxDynamicCast(childProxy, wbCustomCtrlProxy);
                if (customProxy && customProxy->GetProxyImpl())
                {
                    customProxy->GetProxyImpl()->SetParent(parentProxy);
                }
                
            }
        }
        
        LinkProxies(childDoc);
        
        node = node->GetNext();
    }
}

#if 0
void wbDialogModule::OnNewDocument(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(wxGetActiveWindow(), containerWindow);
}

void wbDialogModule::OnUpdateNewDialog(wxUpdateUIEvent& event)
{
    event.Enable( wxGetApp().GetProjectManager().CanCreateNewDocument() );
}

#endif

/// Finds a suitable document for adding a new element to
wbDialogDocument* wbDialogModule::FindSuitableParentDocument()
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return NULL;

    wbProxy* proxy = doc->GetProxy();
    if (!proxy)
        return NULL;

    // Check if there's a toolbar ancestor and if so, use _that_ as the
    // parent. For example we might be on a control in the toolbar.
    wbProxy* p = proxy;
    while (p)
    {
        wbToolBarProxy* tb = wxDynamicCast(p, wbToolBarProxy);
        if (tb)
            return wxDynamicCast(tb->GetDocument(), wbDialogDocument);
        p = p->GetParent();
    }

    return doc;
}


wbProxy* wbInitProxy(wbProxy* proxy, wbProxy* parent)
{
    if (!proxy->Create(parent))
    {
        delete proxy;
        return NULL;
    }
    else
        return proxy;
}

// Gets the application kind for the selected project
wxString wbDialogModule::GetApplicationKindForProject(pmProject* project)
{
    wxString appKind(wbStandardAppKind);

    if (!project)
        project = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
        appKind = clientData->GetAppKind();

    return appKind;
}

// Creates a proxy for the given id. doc is the parent.
wbProxy* wbDialogModule::CreateProxyForId(int id, wbDialogDocument* doc)
{
#if wbUSE_PALETTE_MODULES
    wxString appKind(wbStandardAppKind);

#if 0
    // Use the currently selected palette to determine how to create the proxy.
    wbDialogDocument* topLevelDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (topLevelDoc)
    {
        appKind = topLevelDoc->GetAppKind();
    }
    else
#endif
    {
        pmProject* project = pmGetProjectManager().GetSelectedProject();
        wbDialogModuleClientData* clientData = GetProjectClientData(project);
        if (clientData)
            appKind = clientData->GetAppKind();
    }

    wbToolkit* proxyCreator = wxGetApp().GetElementDescriptions().FindToolkitModule(appKind);
    if (proxyCreator)
    {
        wbProxy* proxy = NULL;
        if (proxyCreator->CreateProxy(& wxGetApp().GetElementDescriptions(), id, doc, & proxy))
        {
            return proxy;
        }
    }

    return NULL;

#else
    // TODO: here, or before doc->AddElement? Check where OnAddChild is called
    wbProxyTakeEditorValues takeValues;

    wbProxy* parent = NULL;
    if (doc)
        parent = doc->GetProxy();

    wbProxy* proxy = NULL;
    switch (id)
    {
    case wbID_NEW_BUTTON:
        {
            proxy = new wbButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_BITMAP_BUTTON:
        {
            proxy = new wbBitmapButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_COMBOBOX:
        {
            proxy = new wbComboBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_COMBOCTRL
    case wbID_NEW_COMBOCTRL:
        {
            proxy = new wbComboCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_OWNERDRAWNCOMBOBOX:
        {
            proxy = new wbOwnerDrawnComboBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_BITMAPCOMBOBOX:
        {
            proxy = new wbBitmapComboBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_CHOICE:
        {
            proxy = new wbChoiceProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_LISTBOX:
        {
            proxy = new wbListBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_LISTCTRL:
        {
            proxy = new wbListCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_TREECTRL:
        {
            proxy = new wbTreeCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SPINBUTTON:
        {
            proxy = new wbSpinButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SPINCTRL:
        {
            proxy = new wbSpinCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_NOTEBOOK:
        {
            proxy = new wbNotebookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_AUI_SUPPORT
    case wbID_NEW_AUINOTEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_AUINOTEBOOK))
                return NULL;

            proxy = new wbAuiNotebookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_LISTBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_LISTBOOK))
                return NULL;

            proxy = new wbListbookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_CHOICEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_CHOICEBOOK))
                return NULL;

            proxy = new wbChoicebookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_TREEBOOK
    case wbID_NEW_TREEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_TREEBOOK))
                return NULL;

            proxy = new wbTreebookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_TOOLBOOK
    case wbID_NEW_TOOLBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_TOOLBOOK))
                return NULL;

            proxy = new wbToolbookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_TEXTCTRL_SINGLE:
        {
            proxy = new wbTextCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;

            proxy->SetPropertyBool(_T("wxTE_MULTILINE"), false);
            break;
        }
    case wbID_NEW_TEXTCTRL_MULTIPLE:
        {
            proxy = new wbTextCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;

            proxy->SetPropertyBool(_T("wxTE_MULTILINE"), true);
            break;
        }
#if wbUSE_RICHTEXTCTRL
    case wbID_NEW_RICHTEXTCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_RICHTEXTCTRL))
                return NULL;
            proxy = new wbRichTextCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_ANIMATIONCTRL
    case wbID_NEW_ANIMATIONCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_ANIMATIONCTRL))
                return NULL;
            proxy = new wbAnimationCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_STATIC_TEXT:
        {
#if wbUSE_AUI_TOOLBAR
            if (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
            {
                proxy = new wbAuiToolBarLabelProxy;
            }
            else
#endif
            {
                proxy = new wbStaticTextProxy;
            }
            if (!wbInitProxy(proxy, parent))
                return NULL;

            break;
        }
    case wbID_NEW_STATIC_BITMAP:
        {
            proxy = new wbStaticBitmapProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_STATIC_BOX:
        {
            proxy = new wbStaticBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_STATIC_LINE_HORIZ:
        {
            proxy = new wbStaticLineProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;

            proxy->SetPropertyBool(_T("wxLI_HORIZONTAL"), true);
            proxy->SetPropertyBool(_T("wxLI_VERTICAL"), false);
            
            if (parent->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(_T("AlignH"), _T("Expand"));
            else
                proxy->SetPropertyString(_T("AlignV"), _T("Expand"));
            break;
        }
    case wbID_NEW_STATIC_LINE_VERT:
        {
            proxy = new wbStaticLineProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;

            proxy->SetPropertyBool(_T("wxLI_HORIZONTAL"), false);
            proxy->SetPropertyBool(_T("wxLI_VERTICAL"), true);
            
            if (parent->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(_T("AlignV"), _T("Expand"));
            else
                proxy->SetPropertyString(_T("AlignH"), _T("Expand"));
            break;
        }
    case wbID_NEW_RADIOBUTTON:
        {
            proxy = new wbRadioButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_RADIOBOX:
        {
            proxy = new wbRadioBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_CHECKBOX:
        {
            proxy = new wbCheckBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_GAUGE:
        {
            proxy = new wbGaugeProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SLIDER:
        {
            proxy = new wbSliderProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_PANEL:
        {
            proxy = new wbPanelProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_COLLAPSIBLEPANE
    case wbID_NEW_COLLAPSIBLEPANE:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_COLLAPSIBLEPANE))
                return NULL;

            proxy = new wbCollapsiblePaneProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_GRID:
        {
            proxy = new wbGridProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SCROLLED_WINDOW:
        {
            proxy = new wbScrolledWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SPLITTER_WINDOW:
        {
            proxy = new wbSplitterWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SPACER:
        {
#if wbUSE_AUI_TOOLBAR
            if ((parent && parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy))) || (parent && parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
            {
                proxy = new wbAuiToolBarSpacerProxy;
            }
            else
#endif
            {
                proxy = new wbSpacerProxy;
            }
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_FOREIGN:
        {
            proxy = new wbForeignCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_CHECKLISTBOX:
        {
            proxy = new wbCheckListBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_CONTEXT_HELP_BUTTON:
        {
            proxy = new wbContextHelpButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_HTML_WINDOW:
        {
            proxy = new wbHtmlWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_SIMPLEHTMLLISTBOX
    case wbID_NEW_HTMLLISTBOX:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HTMLLISTBOX))
                return NULL;

            proxy = new wbHtmlListBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SIMPLEHTMLLISTBOX:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HTMLLISTBOX))
                return NULL;

            proxy = new wbSimpleHtmlListBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_SCROLLBAR:
        {
            proxy = new wbScrollBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_DIRCTRL:
        {
            proxy = new wbDirCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_CALENDARCTRL:
        {
            proxy = new wbCalendarCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_DOC_NEW_DIALOG:
        {
            NewDialog(wbID_DOC_NEW_DIALOG);
            return NULL;
            break;
        }
    case wbID_NEW_WIZARD:
        {
            NewDialog(wbID_NEW_WIZARD);
            return NULL;
            break;
        }
    case wbID_NEW_PROPERTYSHEETDIALOG:
        {
            NewDialog(wbID_NEW_PROPERTYSHEETDIALOG);
            return NULL;
            break;
        }
    case wbID_NEW_FRAME:
        {
            NewDialog(wbID_NEW_FRAME);
            return NULL;
            break;
        }
    case wbID_NEW_TOP_LEVEL_CLASS:
        {
            NewDialog(wbID_NEW_TOP_LEVEL_CLASS);
            return NULL;
            break;
        }
    case wbID_NEW_WIZARD_PAGE:
        {
            wbWizardProxy* docWizard = wxDynamicCast(parent, wbWizardProxy);
            wbWizardProxy* docParentWizard = parent ? wxDynamicCast(parent->GetParent(), wbWizardProxy) : (wbWizardProxy*) NULL;
            
            if (docWizard || docParentWizard)
            {
                if (!wxGetApp().GetShareware().IsRegistered() ||
                    (wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL))
                {
                    wbWizardProxy* wizardProxy = docWizard ? docWizard : docParentWizard;
                    
                    if (wizardProxy->GetChildren().GetCount() >= wbRESTRICTION_MAX_WIZARD_PAGES)
                    {
                        wxString msg;
                        msg.Printf(_("Sorry, you need to register to add more than %d pages to a wizard."), wbRESTRICTION_MAX_WIZARD_PAGES);
                        wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
                        return NULL;
                    }
                }
            }
            proxy = new wbWizardPageProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_TOGGLEBUTTON:
        {
            proxy = new wbToggleButtonProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_STANDALONE_MENU:
        {
            proxy = new wbStandaloneMenuProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            // TODO
            break;
        }
    case wbID_NEW_STANDALONE_MENUBAR:
        {
            proxy = new wbStandaloneMenuBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            // TODO
            break;
        }
    case wbID_NEW_APP:
        {
            proxy = new wbAppProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            // TODO
            break;
        }
    case wbID_NEW_SASH_WINDOW:
        {
            proxy = new wbSashWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_DATEPICKERCTRL:
        {
            proxy = new wbDatePickerCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_COLOURPICKER
    case wbID_NEW_COLOURPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return NULL;
            
            proxy = new wbColourPickerCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_FONTPICKER
    case wbID_NEW_FONTPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return NULL;
            
            proxy = new wbFontPickerCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_FILEPICKER
    case wbID_NEW_FILEPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return NULL;
            
            proxy = new wbFilePickerCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_DIRPICKER
    case wbID_NEW_DIRPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return NULL;
            
            proxy = new wbDirPickerCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_MEDIACTRL
    case wbID_NEW_MEDIACTRL:
        {
            proxy = new wbMediaCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_STDDIALOGBUTTONSIZER:
        {
            proxy = new wbStdDialogButtonSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SASH_LAYOUT_WINDOW:
        {
            proxy = new wbSashLayoutWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_GLCANVAS:
        {
            proxy = new wbGLCanvasProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SIZER_BOX_HORIZ:
        {
            proxy = new wbBoxSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Horizontal")));
            break;
        }
    case wbID_NEW_SIZER_BOX_VERT:
        {
            proxy = new wbBoxSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Vertical")));
            break;
        }
    case wbID_NEW_SIZER_STATICBOX_HORIZ:
        {
            proxy = new wbStaticBoxSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Horizontal")));
            break;
        }
    case wbID_NEW_SIZER_STATICBOX_VERT:
        {
            proxy = new wbStaticBoxSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Vertical")));
            break;
        }
    case wbID_NEW_SIZER_GRID:
        {
            proxy = new wbGridSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SIZER_FLEX:
        {
            proxy = new wbFlexGridSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SIZER_NOTEBOOK:
        {
            proxy = new wbNotebookProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SIZER_GRID_BAG:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_GRIDBAGSIZER))
                return NULL;

            proxy = new wbGridBagSizerProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_AUI_TOOLBAR
    case wbID_NEW_AUI_TOOLBAR:
        {
            proxy = new wbAuiToolBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_TOOLBAR:
        {
            proxy = new wbToolBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_MENUBAR:
        {
            proxy = new wbMenuBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_STATUSBAR:
        {
            proxy = new wbStatusBarProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
        
    case wbID_NEW_TOOL_BUTTON:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
#if wbUSE_AUI_TOOLBAR
                if (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
                {
                    proxy = new wbAuiToolBarButtonProxy;
                }
                else
#endif
                {
                    proxy = new wbToolBarButtonProxy;
                }
                if (!wbInitProxy(proxy, parent))
                    return NULL;
            }
            break;
        }
    case wbID_NEW_TOOL_SEPARATOR:
        {
            wbDialogDocument* doc = FindSuitableParentDocument();
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
#if wbUSE_AUI_TOOLBAR
                if (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
                {
                    proxy = new wbAuiToolBarSeparatorProxy;
                }
                else
#endif
                {
                    proxy = new wbToolBarSeparatorProxy;
                }
                if (!wbInitProxy(proxy, parent))
                return NULL;
            }
            break;
        }
    case wbID_NEW_TOOL_CHOICE:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbChoiceProxy;
                if (!wbInitProxy(proxy, parent))
                return NULL;
            }
            break;
        }
    case wbID_NEW_TOOL_COMBOBOX:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbComboBoxProxy;
                if (!wbInitProxy(proxy, parent))
                return NULL;
            }
            break;
        }
    case wbID_NEW_TOOL_TEXTCTRL:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbTextCtrlProxy;
                if (!wbInitProxy(proxy, parent))
                return NULL;
             }
            break;
        }
    case wbID_NEW_TOOL_SPINCTRL:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbSpinCtrlProxy;
                if (!wbInitProxy(proxy, parent))
                return NULL;
            }
            break;
        }
        
    case wbID_NEW_MENU:
        {
            if (parent && parent->IsKindOf(CLASSINFO(wbMenuItemProxy)) || parent->IsKindOf(CLASSINFO(wbMenuProxy)))
                proxy = new wbSubmenuProxy;
            else
                proxy = new wbMenuProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_MENU_ITEM:
        {
            proxy = new wbMenuItemProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_SUBMENU:
        {
            proxy = new wbSubmenuProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    case wbID_NEW_MENU_SEPARATOR:
        {
            proxy = new wbMenuSeparatorProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#if wbUSE_HYPERLINKCTRL
    case wbID_NEW_HYPERLINKCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HYPERLINKCTRL))
                return NULL;

            proxy = new wbHyperlinkCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_VLISTBOX
    case wbID_NEW_VLISTBOX:
        {
            proxy = new wbVListBoxProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_VSCROLLEDWINDOW
    case wbID_NEW_VSCROLLEDWINDOW:
        {
            proxy = new wbVScrolledWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_STYLEDTEXTCTRL
    case wbID_NEW_STYLEDTEXTCTRL:
        {
            proxy = new wbStyledTextCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
#if wbUSE_HTMLHELPWINDOW
    case wbID_NEW_HTMLHELPWINDOW:
        {
            proxy = new wbHtmlHelpWindowProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
#endif
    case wbID_NEW_SEARCHCTRL:
        {
            proxy = new wbSearchCtrlProxy;
            if (!wbInitProxy(proxy, parent))
                return NULL;
            break;
        }
    default:
            {
                break;
            }
    }

    // Try custom controls
    if (!proxy)
    {
        int idx = id - wbID_NEW_CUSTOM_CONTROL_START;
        wxArrayString names;
        wxGetApp().GetCustomControlDefinitions().GetNames(names);
        
        if (idx >= 0 && ((size_t) idx < names.GetCount()))
        {
            wxString name = names[(size_t) idx];

            wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(name);
            if (def)
            {
                if (def->m_isBook)
                {
                    wbCustomBookProxy* p = new wbCustomBookProxy;
                    p->InitializeFromDefinition(name);
                    
                    proxy = p;
                }
                else
                {
                    wbCustomCtrlProxy* p = new wbCustomCtrlProxy;
                    p->InitializeFromDefinition(name);
                    
                    proxy = p;
                }                
                
                /// Calls proxy->Create()
                if (!wbInitProxy(proxy, parent))
                    return NULL;
            }
        }
    }
    return proxy;
#endif
    // wbUSE_PALETTE_MODULES
}

/// Create a new element
wbProxy* wbDialogModule::CreateProxy(int id, wbElementCreationMode creationMode, bool takeEditorValues)
{
    if (id == -1)
        return NULL;

    wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescriptionById(id);
    if (def && def->GetCategory() == wxT("Managed Windows"))
    {
        return CreateProxyForId(id, NULL);
    }

    wbDialogDocument* selDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!selDoc || !selDoc->GetProxy())
        return NULL;

    wbProxy* selProxy = selDoc->GetProxy();

    wbDialogDocument* parentDoc = NULL;
    wbProxy* parentProxy = NULL;
    wbProxy* beforeProxy = NULL;

    if (creationMode == wbElementCreateAsChild)
    {
        parentDoc = selDoc;
        parentProxy = selProxy;
    }
    else if (creationMode == wbElementCreateAfter)
    {
        parentDoc = wxDynamicCast(selDoc->GetParent(), wbDialogDocument);
        parentProxy = selProxy->GetParent();

        wbDialogDocument* nextDoc = wxDynamicCast(pmGetProjectManager().FindNextSibling(selDoc), wbDialogDocument);
        if (nextDoc)
        {
            beforeProxy = nextDoc->GetProxy();
        }
    }
    else if (creationMode == wbElementCreateBefore)
    {
        parentDoc = wxDynamicCast(selDoc->GetParent(), wbDialogDocument);
        parentProxy = selProxy->GetParent();
        beforeProxy = selProxy;
    }
    else
        parentDoc = FindSuitableParentDocument();

    if (parentDoc)
    {
        wbProxy* proxy;

        if (takeEditorValues)
        {
            wbProxyTakeEditorValues takeValues;
            proxy = CreateProxyForId(id, parentDoc);
        }
        else
        {
            proxy = CreateProxyForId(id, parentDoc);
        }

        if (proxy)
        {
            if (def)
                def->ApplyToProxy(proxy);

            parentDoc->AddElement(proxy, beforeProxy);
            return proxy;
        }
    }

    return NULL;
}

/// This will replace most of the other individual functions eventually
void wbDialogModule::OnNewControl(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (!doc)
        return;

    wbProxyTakeEditorValues takeValues;
    wbProxy* proxy = CreateProxyForId(event.GetId(), doc);
    if (proxy)
    {
        wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescriptionById(event.GetId());
        if (!def)
        {
            def = wxGetApp().GetElementDescriptions().FindDescription(proxy->GetPropertyString(wxT("Class")));
        }

        if (def)
            def->ApplyToProxy(proxy);
        doc->AddElement(proxy);
    }
}
   
void wbDialogModule::OnNewApp(wxCommandEvent& event)
{
    if (FindAppProxy(NULL))
    {
        wxMessageBox(_("Sorry, there is already an application class element in this project."), _("New Application Element"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
        return;
    }
    int appId = wbID_NEW_APP;
    
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
    {
        wbDialogModuleClientData* clientData = GetProjectClientData(project);

        if (clientData)
        {
            wbToolkit* toolkit = wxGetApp().GetElementDescriptions().FindToolkitModule(clientData->m_appKind);
            if (toolkit)
                appId = toolkit->GetAppId();
        }
    }

    wbProxyTakeEditorValues takeValues;

    // Tells CreateNewDocument what kind of dialog to create
    wbDialogDocument::SetNewWindowType(appId);

    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
    {
        pmProject* project = pmGetProjectManager().GetSelectedProject();
        wbDialogModuleClientData* clientData = GetProjectClientData(project);
        if (clientData)
        {
            pmDocument* parentDoc = clientData->GetDialogsRootNode();
            
            wbDialogDocument::SetInteractive(true);
            
            wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().CreateNewDocument(
            _T("Untitled"), CLASSINFO(wbDialogDocument), parentDoc, containerWindow), wbDialogDocument);
            wbDialogDocument::SetInteractive(false);

            if (doc)
            {
                wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);
                if (view)
                {
                    view->AdjustPalette();
                }
                
                // All configurations will be out of date now
                SetMakefileDirty(project, NULL, true, true);
            }
        }
    }
}

void wbDialogModule::OnUpdateNewApp(wxUpdateUIEvent& event)
{
    // TODO: disable if app object already exists
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

void wbDialogModule::OnUpdateDisable(wxUpdateUIEvent& event)
{
    event.Enable(false);
}

void wbDialogModule::OnClassHelp(wxCommandEvent& event)
{
    InvokeClassHelp();
}

void wbDialogModule::OnUpdateClassHelp(wxUpdateUIEvent& event)
{
}

/// Toggle for describe element/describe property
void wbDialogModule::OnDescribeElement(wxCommandEvent& event)
{
    wbDialogView::SetDescribeElement(!wbDialogView::GetDescribeElement());
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    wbDialogDocument* topLevelDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc && topLevelDoc)
    {
        wbDialogView* view = wxDynamicCast(topLevelDoc->GetView(), wbDialogView);
        if (view)
        {
            view->GetDialogContainerWindow()->
                GetPropertyEditor()->ShowProxyDescription(wbDialogView::GetDescribeElement() ? doc->GetProxy() : NULL);
        }
    }
}

/// Update toggle for describe element/describe property
void wbDialogModule::OnUpdateDescribeElement(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc != NULL);
    event.Check(wbDialogView::GetDescribeElement());
}


void wbDialogModule::OnNewCustomControl(wxCommandEvent& event)
{
    int idx = event.GetId() - wbID_NEW_CUSTOM_CONTROL_START;
    wxArrayString names;
    wxGetApp().GetCustomControlDefinitions().GetNames(names);

    if ((size_t) idx < names.GetCount())
    {
        wbDialogDocument* doc = FindSuitableParentDocument();
        if (!doc)
            return;

        wbProxy* proxy = NULL;

        wbProxyTakeEditorValues takeValues;

        wxString name = names[(size_t) idx];

        wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(name);
        if (def)
        {
            if (def->m_isBook)
            {
                wbCustomBookProxy* p = new wbCustomBookProxy;
                p->InitializeFromDefinition(name);
                
                proxy = p;
            }
            else
            {
                wbCustomCtrlProxy* p = new wbCustomCtrlProxy;
                p->InitializeFromDefinition(name);
                
                proxy = p;
            }                
        }
        
        /// Calls proxy->Create()
        wbInitProxy(proxy, doc->GetProxy());
        
        doc->AddElement(proxy);
    }
}

void wbDialogModule::OnAddSourceFiles(wxCommandEvent& event)
{
#if wbUSE_SOURCEEDITOR
    // wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return;
    
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
    if (doc)
    {
        pmDocument* parentDoc = doc;
        while (parentDoc && !parentDoc->IsFolder())
            parentDoc = parentDoc->GetParent();
        if (!parentDoc)
            return;
        
        wxString filename = wxEmptyString;
        wxString path = project->GetProjectFolder();
        wxString wildcard = _T("C/C++ files (.cpp;.c;.cc;.cxx;.c++;.h;.hpp;.hxx;.h++)|*.cpp;*.c;*.cc;*.cxx;*.c++;*.h;*.hpp;*.hxx;*.h++|All files (*)|*") ;
        
        wxFileDialog dialog(wxTheApp->GetTopWindow(),
            _("Choose new or existing filenames"),
            path, filename ,
            wildcard, wxFD_OPEN|wxFD_MULTIPLE);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            wxArrayString filenames;
            dialog.GetFilenames(filenames);
            wxString dir = dialog.GetDirectory();
            
            // pmDocument* lastDoc = NULL;
            
            size_t i;
            for (i = 0; i < filenames.GetCount(); i++)
            {
                wxString fname = dir + wxT("/") + filenames[i];

                // Add file, and display last file
                AddSourceFile(project, fname, parentDoc, (i == (filenames.GetCount() - 1)));
            }
        }
        else
            return;    
    }
#endif
}

void wbDialogModule::OnAddResourceFiles(wxCommandEvent& event)
{
#if wbUSE_RESOURCES_FOLDER
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return;

#ifndef __WXDEBUG__
    if (!wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_RESOURCE_FOLDER))
        return;
#endif
    
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
    if (doc)
    {
        pmDocument* parentDoc = doc;
        while (parentDoc && !parentDoc->IsFolder())
            parentDoc = parentDoc->GetParent();
        if (!parentDoc)
            return;
        
        wxString filename = wxEmptyString;
        wxString path = project->GetProjectFolder();

        wxString textWildcard = _T("Text files (.txt;.html;.htm;.xml;*.*)|*.txt;*.html;*.htm;*.xml;*.*");
        wxString imageWildcard = _T("Image files (.jpeg;.png;.gif;.bmp;*.xpm)|*.j*pg;*.png;*.gif;*.bmp;*.xpm");
        wxString binaryFileWildcard = _T("Binary/other files (*.*)|*.*");

        wxString wildcard = textWildcard + wxT("|") + imageWildcard + wxT("|") + binaryFileWildcard;
        
        wxFileDialog dialog(wxTheApp->GetTopWindow(),
            _("Choose new or existing filenames"),
            path, filename ,
            wildcard, wxFD_OPEN|wxFD_MULTIPLE);
        
        if (dialog.ShowModal() == wxID_OK)
        {
            wxArrayString filenames;
            dialog.GetFilenames(filenames);
            wxString dir = dialog.GetDirectory();

            int idx = dialog.GetFilterIndex();
            
            // pmDocument* lastDoc = NULL;
            
            size_t i;
            for (i = 0; i < filenames.GetCount(); i++)
            {
                wxString fname = dir + wxT("/") + filenames[i];

                if (idx == 0) // text file
                {
                    // Add file, and display last file
                    AddSourceFile(project, fname, parentDoc, (i == (filenames.GetCount() - 1)));
                }
                else if (idx == 1) // image file
                {
                    ImportImage(fname, project, false);
                }
                else if (idx == 2) // binary/other file
                {
                    // Add file, and display last file
                    AddShortcutDocument(project, fname, parentDoc, (i == (filenames.GetCount() - 1)));
                }
            }
        }
        else
            return;    
    }
#endif
}

void wbDialogModule::OnSortItems(wxCommandEvent& WXUNUSED(event))
{
    // wbDialogModuleClientData* clientData = GetProjectClientData();
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return;
    
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
    if (doc)
    {
        project->SortByTitle(doc, false /* don't sort folders */);
    }
}

#if wbUSE_CUSTOM_COMMANDS
void wbDialogModule::OnContextCustomCommand(wxCommandEvent& event)
{
    wxMenu* menu = wxDynamicCast(event.GetEventObject(), wxMenu);
    if (menu)
    {
        wxMenuItem* item = menu->FindItem(event.GetId());
        if (item)
        {
            wxString str = item->GetItemLabelText();
            wbCustomCommandParameters params;

            pmProject* project = pmGetProjectManager().GetSelectedProject();
            pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY);
            // if (project && doc)
            {
                wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, doc, str);
            }
        }
    }
}

void wbDialogModule::OnToolsCustomCommand(wxCommandEvent& event)
{
    int index = wxGetApp().GetMainFrame()->GetMenuBar()->FindMenu(_("Tools"));
    if (index >= 0)
    {
        wxMenu* menu = wxGetApp().GetMainFrame()->GetMenuBar()->GetMenu(index);
        if (menu)
        {
            wxMenuItem* item = menu->FindItem(event.GetId());
            if (item)
            {
                wxString str = item->GetItemLabelText();
                wbCustomCommandParameters params;
                
                pmProject* project = pmGetProjectManager().GetSelectedProject();
                pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY);
                // if (project && doc)
                {
                    wxGetApp().GetCustomCommandDefinitions().ProcessEvent(project, doc, str);
                }
            }
        }
    }
}

void wbDialogModule::OnEditCustomCommands(wxCommandEvent& event)
{
    wxGetApp().ShowSettings(_("Custom Commands"));
}

#endif


// Adds a single source document; filename must already exist.
bool wbDialogModule::AddSourceFile(pmProject* project, const wxString& filename, pmDocument* parentDoc, bool displayDoc, bool ifNotExists)
{
#if wbUSE_SOURCEEDITOR
    if (!project)
        project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return false;

    if (!parentDoc)
        parentDoc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
    if (!parentDoc)
        return false;

    while (parentDoc && !parentDoc->IsFolder())
        parentDoc = parentDoc->GetParent();
    if (!parentDoc)
        return false;

    wxString fname(filename);
    wxFileName f(fname);
    if (f.MakeRelativeTo(project->GetProjectFolder()))
        fname = f.GetFullPath();
    
#ifdef __WXMSW__
    fname.Replace(wxT("\\"), wxT("/"));
#endif

    wxString file(wxFileNameFromPath(fname));

    if (ifNotExists && FindDocument(project, file, parentDoc))
        return false;

    // Find ordering
    pmDocument* insertBefore = NULL;
    wxObjectList::compatibility_iterator node = parentDoc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        wbSourceEditorDocument* sourceChildDoc = wxDynamicCast(childDoc, wbSourceEditorDocument);
        if (sourceChildDoc)
        {
            wxString childName = sourceChildDoc->GetName();
            if (file < childName)
            {
                insertBefore = childDoc;
                break;
            }
        }

        node = node->GetNext();
    }
    
    wbSourceEditorDocument* newDoc = new wbSourceEditorDocument(file);
    
    parentDoc->AddChild(newDoc, insertBefore);
    newDoc->SetProject(project);
    
    newDoc->CreateFromFile(fname);
    pmGetProjectManager().AssociateDocument(newDoc, parentDoc);

    if (displayDoc)
        pmGetProjectManager().DisplayDocument(newDoc, true);

    // All configurations are now out of date, assuming the extension is
    // a source as opposed to e.g. makefile
    if (!IsMakefile(filename))
        SetMakefileDirty(project, NULL, true);

    return true;
#endif
}

// Adds a single shortcut document; filename must already exist.
bool wbDialogModule::AddShortcutDocument(pmProject* project, const wxString& filename, pmDocument* parentDoc, bool displayDoc, bool ifNotExists)
{
    if (!project)
        project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return false;

    if (!parentDoc)
        parentDoc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
    if (!parentDoc)
        return false;

    while (parentDoc && !parentDoc->IsFolder())
        parentDoc = parentDoc->GetParent();
    if (!parentDoc)
        return false;

    wxString fname(filename);
    wxFileName f(fname);
    if (f.MakeRelativeTo(project->GetProjectFolder()))
        fname = f.GetFullPath();
    
#ifdef __WXMSW__
    fname.Replace(wxT("\\"), wxT("/"));
#endif

    wxString file(wxFileNameFromPath(fname));

    if (ifNotExists && FindDocument(project, file, parentDoc))
        return false;

    pmDocument* insertBefore = NULL;
    // Find ordering
#if 0
    wxObjectList::compatibility_iterator node = parentDoc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        wbSourceEditorDocument* sourceChildDoc = wxDynamicCast(childDoc, wbSourceEditorDocument);
        if (sourceChildDoc)
        {
            wxString childName = sourceChildDoc->GetName();
            if (file < childName)
            {
                insertBefore = childDoc;
                break;
            }
        }

        node = node->GetNext();
    }
#endif

    pmShortcutDocument* newDoc = new pmShortcutDocument(file);
    
    parentDoc->AddChild(newDoc, insertBefore);
    newDoc->SetProject(project);
    
    newDoc->CreateFromFile(fname);
    pmGetProjectManager().AssociateDocument(newDoc, parentDoc);

    if (displayDoc)
        pmGetProjectManager().DisplayDocument(newDoc, true);

    return true;
}

/// Is this a makefile?
bool wbDialogModule::IsMakefile(const wxString& filename) const
{
    wxString withoutExt(filename);
    FileUtilities::StripExtension(withoutExt);
    withoutExt.MakeLower();
    wxString ext = wbGetExtension(filename);

    return (withoutExt == wxT("makefile") || ext == wxT("vcproj") || ext == wxT("dsp"));
}


/// Create an RC file if not found
bool wbDialogModule::CreateDefaultRCFileIfNecessary(pmProject* project, const wxString& rcFilename)
{
    if (!wxFileExists(rcFilename))
    {
        wxString str;
        str << wxT("#include \"wx/msw/wx.rc\"") << wbNEWLINE;
        return wbWriteText(rcFilename, str, project);
    }
    return true;
}

/// Find the default RC filename
wxString wbDialogModule::GetDefaultRCFilename(pmProject* project, const wxString& programName)
{
    wxString rcFilename = programName;
    FileUtilities::StripExtension(rcFilename);
    rcFilename += wxT(".rc");
    rcFilename = project->GetFullPath(rcFilename);
    return rcFilename;
}

void wbDialogModule::OnUpdateAddResourceFiles(wxUpdateUIEvent& event)
{
#if wbUSE_RESOURCES_FOLDER
   wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   event.Enable( doc && clientData && doc->IsDescendant(clientData->GetResourcesRootNode()) );
#endif
}

void wbDialogModule::OnUpdateAddSourceFiles(wxUpdateUIEvent& event)
{
#if wbUSE_SOURCEEDITOR
   wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   event.Enable( doc && clientData && doc->IsDescendant(clientData->GetSourcesRootNode()) );
#endif
}

void wbDialogModule::OnAddImageFiles(wxCommandEvent& event)
{
    // TODO call ImportImages
    // wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   if (doc)
   {
       pmDocument* parentDoc = doc;
       while (parentDoc && !parentDoc->IsFolder())
           parentDoc = parentDoc->GetParent();
       if (!parentDoc)
           return;

       ImportImages(parentDoc);
   }
}

void wbDialogModule::OnUpdateAddImageFiles(wxUpdateUIEvent& event)
{
   wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   event.Enable( doc && clientData && doc->IsDescendant(clientData->GetBitmapsRootNode()) );
}

void wbDialogModule::OnAddElement(wxCommandEvent& event)
{
    wxString appKind(wbStandardAppKind);

    // Use the currently selected palette to determine what elements to show
    wbDialogDocument* topLevelDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (topLevelDoc)
        appKind = topLevelDoc->GetAppKind();

    wbElementSelector dlg(appKind, wxTheApp->GetTopWindow(), -1, _("Add an element"), wbELEMENT_SELECTOR_WINDOWS|wbELEMENT_SELECTOR_SIZERS);
    if (dlg.ShowModal() == wxID_OK)
    {
        int id = dlg.GetSelectedElementId();
        if (id != -1)
        {
            wxCommandEvent newEvent(wxEVT_COMMAND_MENU_SELECTED, id);
            newEvent.SetEventObject(event.GetEventObject());

            ProcessEvent(newEvent);
        }
    }
}

void wbDialogModule::OnUpdateAddElement(wxUpdateUIEvent& event)
{
   wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   event.Enable( doc && clientData && doc->IsDescendant(clientData->GetDialogsRootNode()) );
}

void wbDialogModule::OnReplaceElement(wxCommandEvent& event)
{
    // If we don't find the selection until after the dialog is dismissed,
    // double-clicking the tree in the selection dialog can cause a spurious
    // selection in the editor, and then the wrong element will be replaced.
    wbDialogDocument* topDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    wbDialogDocument* parentDoc = wxDynamicCast(doc->GetParent(), wbDialogDocument);

    wxString appKind(wbStandardAppKind);

    // Use the currently selected palette to determine what elements to show
    if (topDoc)
        appKind = topDoc->GetAppKind();

    wbElementSelector dlg(appKind, wxTheApp->GetTopWindow(), -1, _("Replace the current element"), wbELEMENT_SELECTOR_WINDOWS|wbELEMENT_SELECTOR_SIZERS);
    if (dlg.ShowModal() == wxID_OK)
    {
        int id = dlg.GetSelectedElementId();
        if (id != -1)
        {
            wbProxy* proxy = CreateProxyForId(id, parentDoc);
            wbProxy* existingProxy = doc->GetProxy();
            if (proxy)
            {
                wxString label(_T("Replace ") + doc->GetProxy()->GetTreeTitle());

                wbDialogDocument* newDoc = new wbDialogDocument;
                newDoc->SetProxy(proxy);

                // Allow for e.g. adding essential properties dependent on being a child
                // of this kind of proxy
                parentDoc->GetProxy()->OnAddChild(proxy);

                // Properties we shouldn't replace
                wxArrayString dontReplace;
                dontReplace.Add(wxT("Class"));
                dontReplace.Add(wxT("Base class"));
                dontReplace.Add(wxT("Window kind"));

                // Apply old properties to new proxy, where possible
                size_t i;
                for (i = 0; i < existingProxy->GetProperties().GetCount(); i++)
                {
                    wbProperty* prop = existingProxy->GetProperties().GetNth(i);
                    wxString name(prop->GetName());
                    wbProperty* newProp = proxy->GetProperties().FindProperty(name);
                    wxString newType, oldType;
                    if (newProp)
                    {
                        newType = newProp->GetVariant().GetType();
                        oldType = prop->GetVariant().GetType();
                    }
                    if (newProp && (oldType == newType) && (dontReplace.Index(name) == wxNOT_FOUND))
                    {
                        newProp->GetVariant() = prop->GetVariant();
                    }
                }
                
                topDoc->GetCommandProcessor()->Submit(
                    new wbDialogCommand(label, wbCMD_REPLACE,
                    topDoc, doc, newDoc, parentDoc));
            }
        }
    }
}

void wbDialogModule::OnUpdateReplaceElement(wxUpdateUIEvent& event)
{
   wbDialogModuleClientData* clientData = GetProjectClientData();
   pmDocument* doc = pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD);
   event.Enable( doc && clientData && doc->IsDescendant(clientData->GetDialogsRootNode()) );
}


void wbDialogModule::OnRefreshLayout(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    wbDialogDocument* childDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc)
    {
        pmProject* project = pmGetProjectManager().GetSelectedProject();
        if (project)
        {
            pmDocument* rootDoc = project->GetProjectRootNode();
            if (rootDoc)
            {
                pmGetProjectManager().DisplayDocument(rootDoc, true);
                pmGetProjectManager().UndisplayDocument(doc, NULL);

                if (doc == childDoc)
                    pmGetProjectManager().DisplayDocument(doc, true);
                else
                    pmGetProjectManager().DisplayDocument(doc, true, childDoc);
            }
        }
    }
}

void wbDialogModule::OnUpdateRefreshLayout(wxUpdateUIEvent& event)
{
   wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
   event.Enable( doc != NULL );
}

void wbDialogModule::OnRegenerateAll(wxCommandEvent& event)
{
    Regenerate(wbREGENERATE_CPP|wbREGENERATE_INDIVIDUAL_XRC|wbREGENERATE_PROJECT_XRC|wbREGENERATE_INTERACTIVE|wbREGENERATE_MAKEFILES);
}

/// Regenerate the C++, XRC and makefiles
void wbDialogModule::Regenerate(int flags)
{
    bool deleteFiles = (flags & wbREGENERATE_FULL_REGENERATE) != 0;

    if (flags & wbREGENERATE_INTERACTIVE)
    {
        wbRegenerateDialog dialog(wxTheApp->GetTopWindow());
        if (dialog.ShowModal() == wxID_OK)
        {
            deleteFiles = !dialog.Merge();
            
            if (deleteFiles)
            {
                int ans = wxMessageBox(_("Really overwrite the source code for all elements? You will lose any changes you have made to them."), _("Regenerate source"), wxOK|wxCANCEL|wxICON_QUESTION, wxTheApp->GetTopWindow());
                if (ans == wxCANCEL)
                    return;
            }
        }
        else
            return;
    }

    pmProject* selectedProject = pmGetProjectManager().GetSelectedProject() ;

    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        
        if (project && ((flags & wbREGENERATE_ALL_PROJECTS) || (project == selectedProject)))
        {
            wbDialogModuleClientData* clientData = GetProjectClientData(project);
            if (clientData)
            {
                // First regenerate XRC if filename specified, without prompting
                if ((flags & wbREGENERATE_PROJECT_XRC) && !clientData->m_xrcFilename.IsEmpty())
                    ExportXRC(project, false);
                
                pmDocument* parentDoc = clientData->GetDialogsRootNode();
                if (parentDoc && (flags & (wbREGENERATE_CPP|wbREGENERATE_INDIVIDUAL_XRC)))
                {                    
                    // TODO: check if this has ill-effects on GTK+
#ifndef __WXGTK__
                    wxBusyCursor busy;
#endif
                    wxObjectList::compatibility_iterator node = parentDoc->GetChildren().GetFirst();
                    while (node)
                    {
                        wbDialogDocument* d = wxDynamicCast(node->GetData(), wbDialogDocument);
                        if (d && d->GetProxy())
                        {
                            wxList proxies;
                            d->GetProxy()->FindAllProxiesWithSeparateFiles(proxies);
                            
                            wxObjectList::compatibility_iterator node2 = proxies.GetFirst();
                            while (node2)
                            {
                                wbProxy* p = (wbProxy*) node2->GetData();
                                if (p->GetDocument() &&
                                    !p->GetDocument()->GenerateCode(deleteFiles,
                                        (flags & wbREGENERATE_CPP) != 0,
                                        (flags & wbREGENERATE_INDIVIDUAL_XRC) != 0))
                                {
                                    wxLogError(_("Generation stopped because an output could not be written."));
                                    return;
                                }
                                
                                node2 = node2->GetNext();
                            }
                        }
                        
                        node = node->GetNext();
                    }
                }
                
                // Rebuild zip file forceably
                CreateZipResourceArchive(project, true);            
                
                // Create a C++ file from the XRC files forcibly
                CreateCPPFileContainingXRC(project, true);
                
                // Generate all the makefiles
                if (flags & wbREGENERATE_MAKEFILES)
                    GenerateAllMakefiles(project);
            }
        }
        node = node->GetNext();
    }
}

void wbDialogModule::OnUpdateRegenerateAll(wxUpdateUIEvent& event)
{
   pmProject* project = pmGetProjectManager().GetSelectedProject() ;
   event.Enable( project != NULL );
}

// TODO: better way of saying what controls can be combined with
// what others. Complicated by the fact that a new item may be
// the sibling of the selection.

void wbDialogModule::OnUpdateNewControl(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc != NULL && ((doc->GetProxy() && doc->GetProxy()->IsContainer()
        /*
                                                  && !doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy))
                                                  && !doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxyProxy))
        */
        ) ||
                                (doc->GetProxy() && doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsContainer())));
}

void wbDialogModule::OnUpdateNewSizer(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc != NULL && ((doc->GetProxy() && doc->GetProxy()->IsContainer()
        ) ||
                                (doc->GetProxy() && doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsContainer())));
}

#if wbUSE_FRAME_EDITOR
void wbDialogModule::OnNewMenuBar(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc || !doc->GetProxy())
        return;

    wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
    if (!frameProxy)
        return;

    wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
    if (!frameEmulator || frameEmulator->HasMenuBar())
        return;

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbMenuBarProxy, doc->GetProxy()));
}

void wbDialogModule::OnNewMenu(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc || !doc->GetProxy())
        return;

    wbMenuBarProxy* menuBarProxy = wxDynamicCast(doc->GetProxy(), wbMenuBarProxy);
    wbMenuProxy* menuProxy = wxDynamicCast(doc->GetProxy(), wbMenuProxy);
    wbMenuItemProxy* menuItemProxy = wxDynamicCast(doc->GetProxy(), wbMenuItemProxy);
    if (!menuBarProxy && !menuProxy && !menuItemProxy)
        return;

    wbProxyTakeEditorValues takeValues;

    if (menuBarProxy)
        doc->AddElement(wbInitProxy(new wbMenuProxy, doc->GetProxy()));
    else
        doc->AddElement(wbInitProxy(new wbSubmenuProxy, doc->GetProxy()));
}

void wbDialogModule::OnNewMenuItem(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc || !doc->GetProxy())
        return;

    wbMenuBarProxy* menuBarProxy = wxDynamicCast(doc->GetProxy(), wbMenuBarProxy);
    wbMenuProxy* menuProxy = wxDynamicCast(doc->GetProxy(), wbMenuProxy);
    wbMenuItemProxy* menuItemProxy = wxDynamicCast(doc->GetProxy(), wbMenuItemProxy);
    if (!menuBarProxy && !menuProxy && !menuItemProxy)
        return;

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbMenuItemProxy, doc->GetProxy()));
}

void wbDialogModule::OnNewSubmenu(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc || !doc->GetProxy())
        return;

    wbMenuBarProxy* menuBarProxy = wxDynamicCast(doc->GetProxy(), wbMenuBarProxy);
    wbMenuProxy* menuProxy = wxDynamicCast(doc->GetProxy(), wbMenuProxy);
    wbMenuItemProxy* menuItemProxy = wxDynamicCast(doc->GetProxy(), wbMenuItemProxy);
    if (!menuBarProxy && !menuProxy && !menuItemProxy)
        return;

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbSubmenuProxy, doc->GetProxy()));
}

void wbDialogModule::OnNewMenuSeparator(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc || !doc->GetProxy())
        return;

    wbMenuBarProxy* menuBarProxy = wxDynamicCast(doc->GetProxy(), wbMenuBarProxy);
    wbMenuProxy* menuProxy = wxDynamicCast(doc->GetProxy(), wbMenuProxy);
    wbMenuItemProxy* menuItemProxy = wxDynamicCast(doc->GetProxy(), wbMenuItemProxy);
    if (!menuBarProxy && !menuProxy && !menuItemProxy)
        return;

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbMenuSeparatorProxy, doc->GetProxy()));
}
   
void wbDialogModule::OnUpdateNewMenuBar(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && !frameEmulator->HasMenuBar())
            {
                event.Enable(true);
                return;
            }
        }
    }
    event.Enable(false);
}

void wbDialogModule::OnUpdateNewMenu(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable((doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuBarProxy)) ||
        doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy)) ||
        doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuItemProxy))
        )));
}

void wbDialogModule::OnUpdateNewMenuItem(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable((doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy)) ||
        doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuItemProxy)))));
}

void wbDialogModule::OnUpdateNewSubmenu(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable((doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy)) ||
        doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuItemProxy)))));
}

void wbDialogModule::OnUpdateNewMenuSeparator(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable((doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuProxy)) ||
        doc->GetProxy()->IsKindOf(CLASSINFO(wbMenuItemProxy)))));
}
#endif

#if wbUSE_TOOLBAR
void wbDialogModule::OnNewToolBar(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return;
    if (doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && frameEmulator->HasToolBar())
            {
                return;
            }
        }
    }

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbToolBarProxy, doc->GetProxy()));
}

#if 0
bool wbIsToolBarTool(wbProxy* proxy)
{
    if ( child->IsKindOf(CLASSINFO(wbChoiceProxy)) ||
         child->IsKindOf(CLASSINFO(wbTextCtrlProxy)) ||
         child->IsKindOf(CLASSINFO(wbSpinCtrlProxy)) ||
         child->IsKindOf(CLASSINFO(wbToolBarButtonProxy)) ||
         child->IsKindOf(CLASSINFO(wbToolBarSeparatorProxy)) )
        return true;
    else
        return false;
}
#endif

void wbDialogModule::OnNewToolButton(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxyTakeEditorValues takeValues;

#if wbUSE_AUI_TOOLBAR
        if (doc->GetProxy()->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
            doc->AddElement(wbInitProxy(new wbAuiToolBarButtonProxy, doc->GetProxy()));
        else
#endif
            doc->AddElement(wbInitProxy(new wbToolBarButtonProxy, doc->GetProxy()));
    }
}

void wbDialogModule::OnNewChoiceTool(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxyTakeEditorValues takeValues;

        doc->AddElement(wbInitProxy(new wbChoiceProxy, doc->GetProxy()));
    }
}

void wbDialogModule::OnNewComboBoxTool(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxyTakeEditorValues takeValues;

        doc->AddElement(wbInitProxy(new wbComboBoxProxy, doc->GetProxy()));
    }
}

void wbDialogModule::OnNewTextCtrlTool(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxy* proxy = wbInitProxy(new wbTextCtrlProxy, doc->GetProxy()) ;
        proxy->SetPropertyBool(_T("wxTE_MULTILINE"), false);
        
        wbProxyTakeEditorValues takeValues;

        doc->AddElement(proxy);
    }
}

void wbDialogModule::OnNewSpinCtrlTool(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxyTakeEditorValues takeValues;

        doc->AddElement(wbInitProxy(new wbSpinCtrlProxy, doc->GetProxy()));
    }
}

void wbDialogModule::OnNewToolSeparator(wxCommandEvent& event)
{
    wbDialogDocument* doc = FindSuitableParentDocument();
    if (doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
    {
        wbProxyTakeEditorValues takeValues;

#if wbUSE_AUI_TOOLBAR
        if (doc->GetProxy()->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
            doc->AddElement(wbInitProxy(new wbAuiToolBarSeparatorProxy, doc->GetProxy()));
        else
#endif
            doc->AddElement(wbInitProxy(new wbToolBarSeparatorProxy, doc->GetProxy()));
    }
}

void wbDialogModule::OnUpdateNewToolBar(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && !frameEmulator->HasToolBar())
            {
                event.Enable(true);
                return;
            }
        }
        else
        {
            event.Enable(true);
            return ;
        }
    }
    event.Enable(false);
}

void wbDialogModule::OnUpdateNewTool(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc && doc->GetProxy() &&
        (doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
         (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))));
}

#if wbUSE_LARGE_TOOLBAR_BUTTONS
/// New element toolbar button
void wbDialogModule::OnNewElement(wxCommandEvent& event)
{
    if (!m_newElementMenu)
    {
        m_newElementMenu = new wxMenu;
        m_newElementMenu->Append(wbID_DOC_NEW_DIALOG, _T("Add &Dialog"));
        m_newElementMenu->Append(wbID_DOC_NEW_PANEL, _T("Add &Panel"));
#if wbUSE_WIZARD
        m_newElementMenu->Append(wbID_NEW_WIZARD, _T("Add &Wizard"));
#endif
#if wbUSE_FRAME_EDITOR
        m_newElementMenu->Append(wbID_NEW_FRAME, _T("Add &Frame"));
#endif
#if wbUSE_PROPERTYSHEETDIALOG
        // if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_PROPERTYSHEETDIALOG))
            m_newElementMenu->Append(wbID_NEW_PROPERTYSHEETDIALOG, _("Add P&roperty Sheet Dialog"));
#endif
#if wbUSE_ARBITRARY_TOP_LEVEL_CLASSES
        m_newElementMenu->Append(wbID_NEW_TOP_LEVEL_CLASS, _("Add W&indow"));
#endif
        m_newElementMenu->Append(wbID_NEW_STANDALONE_MENU, _T("Add &Menu"));
        m_newElementMenu->Append(wbID_NEW_STANDALONE_MENUBAR, _T("Add &Menubar"));

        m_newElementMenu->Append(wbID_DOC_NEW_IMAGE, _T("Add &Image"));
        m_newElementMenu->Append(wbID_DOC_NEW_NOTE_TEXT, _T("Add &Text Document"));
        m_newElementMenu->Append(wbID_DOC_NEW_NOTE_FOLDER, _T("Add &Folder"));
        m_newElementMenu->AppendSeparator();
        m_newElementMenu->Append(wbID_NEW_APP, _T("Add &Application Class"));
#if wbUSE_SOURCEEDITOR
        m_newElementMenu->AppendSeparator();
        m_newElementMenu->Append(wbID_ADD_SOURCE_FILES, _T("Add &Source Files"));
#endif
    }
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ((pmFrame*) wxTheApp->GetTopWindow())->GetFrameToolBar()->ScreenToClient(pt);
    ((pmFrame*) wxTheApp->GetTopWindow())->GetFrameToolBar()->PopupMenu(m_newElementMenu, ptClient);
}

void wbDialogModule::OnUpdateNewElement(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}
#endif

#if wbUSE_AUI_TOOLBAR
void wbDialogModule::OnNewAuiToolBar(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return;

#if 0
    if (doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && frameEmulator->HasToolBar())
            {
                return;
            }
        }
    }
#endif

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbAuiToolBarProxy, doc->GetProxy()));
}
void wbDialogModule::OnUpdateNewAuiToolBar(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
        event.Enable(true);
    else
        event.Enable(false);
}
#endif


#if 0
void wbDialogModule::OnUpdateNewChoiceTool(wxUpdateUIEvent& event)
{
}

void wbDialogModule::OnUpdateNewComboBoxTool(wxUpdateUIEvent& event)
{
}

void wbDialogModule::OnUpdateNewTextCtrlTool(wxUpdateUIEvent& event)
{
}

void wbDialogModule::OnUpdateNewSpinCtrlTool(wxUpdateUIEvent& event)
{
}

void wbDialogModule::OnUpdateNewToolSeparator(wxUpdateUIEvent& event)
{
}
#endif

#endif
   // wbUSE_TOOLBAR

#if wbUSE_STATUSBAR
void wbDialogModule::OnNewStatusBar(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return;
    if (doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && frameEmulator->HasStatusBar())
            {
                return;
            }
        }
    }

    wbProxyTakeEditorValues takeValues;

    doc->AddElement(wbInitProxy(new wbStatusBarProxy, doc->GetProxy()));
}

void wbDialogModule::OnUpdateNewStatusBar(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbFrameProxy* frameProxy = wxDynamicCast(doc->GetProxy(), wbFrameProxy);
        if (frameProxy)
        {
            wbFrameEmulator* frameEmulator = wxDynamicCast(frameProxy->GetWindow(), wbFrameEmulator);
            if (frameEmulator && !frameEmulator->HasStatusBar())
            {
                event.Enable(true);
                return;
            }
        }
        else
        {
            event.Enable(true);
            return ;
        }
    }
    event.Enable(false);
}
#endif


void wbDialogModule::OnDeleteElement(wxCommandEvent& event)
{
    wbDialogControlDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogControlDocument);
    if (!doc)
    {
        // If the selection is not a dialog control,
        // skip this and do the normal document deletion thing.
        event.Skip();
        return;
    }

    wbDialogDocument* parentDoc = wxDynamicCast(doc->GetViewableDocument(), wbDialogDocument);
    wxASSERT (parentDoc != NULL);

    if (!parentDoc)
    {
        return;
    }
	wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
	if (dialogDoc)
	{
        if (dialogDoc->GetLocked())
            return;

		wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
		if (view)
		{
			view->ClosePropertyEditorControls();
		}
	}

    parentDoc->DeleteElement(doc);
}

void wbDialogModule::OnUpdateDeleteElement(wxUpdateUIEvent& event)
{
    wbDialogControlDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogControlDocument);
    if (!doc)
    {
        // If the selection is not a dialog control,
        // skip this and do the normal document deletion thing.
        event.Skip();
        return;
    }

    wbDialogDocument* parentDoc = wxDynamicCast(doc->GetViewableDocument(), wbDialogDocument);
    wxASSERT (parentDoc != NULL);

    if (!parentDoc)
    {
        return;
    }

    event.Enable(parentDoc->CanDeleteElement(doc));
}

void wbDialogModule::OnNewDocument(wxCommandEvent& event)
{
    // Actually, this is obsolete, since we disable the ability
    // to create arbitrary new documents at any location.

    // Tells CreateNewDocument what kind of dialog to create
    wbDialogDocument::SetNewWindowType(wbID_DOC_NEW_DIALOG);

    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(wxGetActiveWindow(), containerWindow);
}

void wbDialogModule::OnUpdateNewDocument(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().GetSelectedDocument() != NULL );
}

void wbDialogModule::OnNewTextNote(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(CLASSINFO(pmTextNoteDocument), containerWindow);
}

void wbDialogModule::OnNewFolder(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(CLASSINFO(pmHTMLFolderDocument), containerWindow);
}

void wbDialogModule::OnNewDialog(wxCommandEvent& event)
{
    (void) CreateProxyForId(event.GetId(), NULL);
}

void wbDialogModule::OnNewTopLevelPanel(wxCommandEvent& event)
{
    // TODO - how to distinguish top-level panel?
    //(void) CreateProxyForId(wbID_DOC_NEW_PANEL, NULL);
    NewDialog(wbID_DOC_NEW_PANEL);
}

void wbDialogModule::OnNewWizard(wxCommandEvent& event)
{
    (void) CreateProxyForId(wbID_NEW_WIZARD, NULL);
}

void wbDialogModule::OnNewFrame(wxCommandEvent& event)
{
    (void) CreateProxyForId(wbID_NEW_FRAME, NULL);
}

void wbDialogModule::OnNewStandaloneMenu(wxCommandEvent& event)
{
    NewDialog(wbID_NEW_STANDALONE_MENU);
}

void wbDialogModule::OnNewStandaloneMenuBar(wxCommandEvent& event)
{
    NewDialog(wbID_NEW_STANDALONE_MENUBAR);
}

void wbDialogModule::NewDialog(int windowType)
{
    // Tells CreateNewDocument what kind of dialog to create
    wbDialogDocument::SetNewWindowType(windowType);

    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
    {
        pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
        if (!selDoc || !selDoc->GetProject())
            return;

        wxString wizardFilename(wxT("wizard.png"));

        pmProject* project = selDoc->GetProject();
        wbDialogModuleClientData* clientData = GetProjectClientData(project);

        if (!clientData)
            return;

        // If a wizard dialog, add a new default wizard bitmap
        // if it doesn't already exist.
        if (windowType == wbID_NEW_WIZARD && !project->FindDocumentForFilename(wxT("wizard.png")))
        {
            wxBitmap bitmap;
            wxGetApp().GetAppResources().LoadBitmapResource(bitmap, wxT("wizard.png"), wxBITMAP_TYPE_PNG);
            if (bitmap.Ok())
            {
                wxString filename = wbCreateTempFileName(wxT("png"));
                filename = wxPathOnly(filename);
                filename = filename + wxFILE_SEP_PATH + wxT("wizard.png");
                if (bitmap.SaveFile(filename, wxBITMAP_TYPE_PNG))
                {
                    pmImageNoteDocument* imageDoc = ImportImage(filename, project);
                    if (imageDoc)
                        wizardFilename = imageDoc->GetFilename();
                }
                wxRemoveFile(filename);
            }
        }

        pmDocument* parentDoc = clientData->GetDialogsRootNode();

        // Allow the window to be created as a child of a folder
        if ((selDoc->GetClassInfo() == CLASSINFO(pmHTMLFolderDocument)) &&
            selDoc->IsDescendant(parentDoc))
        {
            parentDoc = selDoc;
        }

        wbDialogDocument::SetInteractive(true);

        // The new dialog dialog is shown within this call.

        wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().CreateNewDocument(
            _T("Untitled"), CLASSINFO(wbDialogDocument), parentDoc, containerWindow), wbDialogDocument);

        // Mark the application kind (palette module name) for the document, and set the appropriate palette.
        // Can we do this earlier, within document creation?
        if (doc && doc->GetView())
        {
            doc->SetAppKind(clientData->GetAppKind());
            ((wbDialogView*) (doc->GetView()))->AdjustPalette();
        }

        wbDialogDocument::SetInteractive(false);

        if (doc && windowType == wbID_NEW_WIZARD)
        {
            doc->GetProxy()->SetPropertyString(wxT("Bitmap"), wizardFilename);
        }

        // We wish to select the box sizer that's automatically
        // created, since this is the starting point.
        if (doc && doc->GetTopLevelSizerProxy() && doc->GetTopLevelSizerProxy()->GetDocument())
        {
            pmGetProjectManager().ShowDocument(doc, true, doc->GetTopLevelSizerProxy()->GetDocument());
        }

        // All configurations are now out of date
        SetMakefileDirty(project, NULL, true);

#if wbUSE_INTEGRITY_CHECKER
        wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
    }
}

void wbDialogModule::OnNewBitmap(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
    {
        pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
        if (!selDoc || !selDoc->GetProject())
            return;

        pmProject* project = selDoc->GetProject();
        wbDialogModuleClientData* clientData = GetProjectClientData(project);
        if (clientData)
        {
            pmGetProjectManager().CreateNewDocument(
                _T("Untitled"), CLASSINFO(pmImageNoteDocument), clientData->GetBitmapsRootNode(), containerWindow);
        }
    }
}


void wbDialogModule::OnUpdatePasteNewNote(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanPasteNewNote(NULL) );
}

void wbDialogModule::OnUpdateNewTextNote(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewFolder(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewDialog(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewFrame(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewStandaloneMenu(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewStandaloneMenuBar(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewWizard(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

void wbDialogModule::OnUpdateNewBitmap(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}

#if wbUSE_STDDIALOGBUTTONSIZER
void wbDialogModule::OnNewStdDialogButtonSizer(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return;

    wbProxyTakeEditorValues takeValues;

    wbStdDialogButtonSizerProxy* proxy = new wbStdDialogButtonSizerProxy;
    proxy->Create(doc->GetProxy());
    // proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Vertical")));
    doc->AddElement(proxy);
}

void wbDialogModule::OnUpdateNewStdDialogButtonSizer(wxUpdateUIEvent& event)
{
    OnUpdateNewSizer(event);
}
#endif

#if wbUSE_PROPERTYSHEETDIALOG
void wbDialogModule::OnNewPropertySheetDialog(wxCommandEvent& event)
{
    if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PROPERTYSHEETDIALOG))
        return;

    NewDialog(wbID_NEW_PROPERTYSHEETDIALOG);
}

void wbDialogModule::OnUpdateNewPropertySheetDialog(wxUpdateUIEvent& event)
{
    event.Enable( pmGetProjectManager().CanCreateNewDocument() );
}
#endif

#if wbUSE_MEDIACTRL
void wbDialogModule::OnNewMediaCtrl(wxCommandEvent& event)
{
}

void wbDialogModule::OnUpdateNewMediaCtrl(wxUpdateUIEvent& event)
{
}
#endif

void wbDialogModule::OnTestDialog(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        doc->TestDialog();
    }
}

void wbDialogModule::OnTestResizeableDialog(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        doc->TestDialog();
    }
}

void wbDialogModule::OnUpdateTestDialog(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable( doc != NULL );
}

void wbDialogModule::OnTestXRC(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        doc->TestXRC();
    }
}

void wbDialogModule::OnUpdateTestXRC(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable( doc != NULL );
}

/// Read config settings
bool wbDialogModule::LoadConfig(wxConfigBase& config)
{
    // Set defaults
    wxConfigInit init(& config);
    init.Init(_T("CodeGeneration/TranslateStrings"), (bool) true);
    init.Init(_T("Windows/DialogEditor/ShowDescriptionWindow"), (bool) true);
    init.Init(_T("Windows/DialogEditor/DescribeElement"), (bool) false);

    config.Read(_T("Windows/DialogEditor/EditorSplitterSize"), & m_editorSplitterSize);
    config.Read(_T("Windows/DialogEditor/PropertyEditorSplitterSize"), & m_propertyEditorSplitterSize);
    config.Read(_T("Windows/DialogEditor/PropertyEditorWindowSize"), & m_propertyEditorWindowSize);

    bool boolValue = wbDialogView::GetShowDescriptionWindow();
    config.Read(_T("Windows/DialogEditor/ShowDescriptionWindow"), & boolValue);

    if (wbHasSmallScreen())
        boolValue = false;

    wbDialogView::SetShowDescriptionWindow(boolValue);

    boolValue = wbDialogView::GetDescribeElement();
    config.Read(_T("Windows/DialogEditor/DescribeElement"), & boolValue);
    wbDialogView::SetDescribeElement(boolValue);

    return true;
}

/// Write config settings
bool wbDialogModule::SaveConfig(wxConfigBase& config)
{
    config.Write(_T("Windows/DialogEditor/EditorSplitterSize"), (long) m_editorSplitterSize);
    config.Write(_T("Windows/DialogEditor/PropertyEditorSplitterSize"), (long) m_propertyEditorSplitterSize);
    config.Write(_T("Windows/DialogEditor/PropertyEditorWindowSize"), (long) m_propertyEditorWindowSize);
    config.Write(_T("Windows/DialogEditor/ShowDescriptionWindow"), wbDialogView::GetShowDescriptionWindow());
    config.Write(_T("Windows/DialogEditor/DescribeElement"), wbDialogView::GetDescribeElement());
    return true;
}

wbDialogView* wbDialogModule::GetProxyView(wbDialogDocument* doc)
{
    wbDialogDocument* viewableDoc = ((wbDialogDocument*) doc->GetViewableDocument());
    wbDialogView* view = ((wbDialogView*)viewableDoc->GetView());
    return view;
}

void wbDialogModule::OnAlignLeft(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Left"), wxT("AlignH"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignH"), _T("Left"));
    }
}

void wbDialogModule::OnAlignRight(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Right"), wxT("AlignH"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignH"), _T("Right"));
    }
}

void wbDialogModule::OnAlignCentreHorizontally(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Centre"), wxT("AlignH"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignH"), _T("Centre"));
    }
}

void wbDialogModule::OnAlignStretchHorizontally(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Expand"), wxT("AlignH"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignH"), _T("Expand"));
    }
}

void wbDialogModule::OnAlignTop(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Top"), wxT("AlignV"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignV"), _T("Top"));
    }
}

void wbDialogModule::OnAlignBottom(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Bottom"), wxT("AlignV"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignV"), _T("Bottom"));
    }
}

void wbDialogModule::OnAlignCentreVertically(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Centre"), wxT("AlignV"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignV"), _T("Centre"));
    }
}

void wbDialogModule::OnAlignStretchVertically(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        wbDialogView* view = GetProxyView(doc);

        wxVariant value(wxT("Expand"), wxT("AlignV"));
        view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

        // doc->GetProxy()->SetPropertyString(_T("AlignV"), _T("Expand"));
    }
}

void wbDialogModule::OnUpdateAlignLeft(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignH")) == _T("Left"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignRight(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignH")) == _T("Right"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignCentreHorizontally(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignH")) == _T("Centre"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignStretchHorizontally(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignH")) == _T("Expand"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignTop(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignV")) == _T("Top"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignBottom(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignV")) == _T("Bottom"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignCentreVertically(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignV")) == _T("Centre"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateAlignStretchVertically(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->GetParent() &&
        doc->GetProxy()->GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        event.Enable(true);
        event.Check(doc->GetProxy()->GetPropertyString(_T("AlignV")) == _T("Expand"));
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnBorderLeft(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxLEFT"));
        if (property)
        {
            wbDialogView* view = GetProxyView(doc);
            
            wxVariant value(! property->GetVariant().GetBool(), wxT("wxLEFT"));
            view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

            // doc->GetProxy()->SetPropertyBool(_T("wxLEFT"), ! property->GetVariant().GetBool());
        }
    }
}

void wbDialogModule::OnBorderRight(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxRIGHT"));
        if (property)
        {
            wbDialogView* view = GetProxyView(doc);
            
            wxVariant value(! property->GetVariant().GetBool(), wxT("wxRIGHT"));
            view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

            // doc->GetProxy()->SetPropertyBool(_T("wxRIGHT"), ! property->GetVariant().GetBool());
        }
    }
}

void wbDialogModule::OnBorderTop(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxTOP"));
        if (property)
        {
            wbDialogView* view = GetProxyView(doc);
            
            wxVariant value(! property->GetVariant().GetBool(), wxT("wxTOP"));
            view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

            // doc->GetProxy()->SetPropertyBool(_T("wxTOP"), ! property->GetVariant().GetBool());
        }
    }
}

void wbDialogModule::OnBorderBottom(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxBOTTOM"));
        if (property)
        {
            wbDialogView* view = GetProxyView(doc);
            
            wxVariant value(! property->GetVariant().GetBool(), wxT("wxBOTTOM"));
            view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

            // doc->GetProxy()->SetPropertyBool(_T("wxBOTTOM"), ! property->GetVariant().GetBool());
        }
    }
}

void wbDialogModule::OnUpdateBorderLeft(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxLEFT"));
        if (property)
        {
            event.Enable(true);
            event.Check (property->GetVariant().GetBool()) ;
        }
        else
        {
            event.Enable(false);
            event.Check(false);
        }
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateBorderRight(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxRIGHT"));
        if (property)
        {
            event.Enable(true);
            event.Check (property->GetVariant().GetBool()) ;
        }
        else
        {
            event.Enable(false);
            event.Check(false);
        }
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateBorderTop(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxTOP"));
        if (property)
        {
            event.Enable(true);
            event.Check (property->GetVariant().GetBool()) ;
        }
        else
        {
            event.Enable(false);
            event.Check(false);
        }
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnUpdateBorderBottom(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("wxBOTTOM"));
        if (property)
        {
            event.Enable(true);
            event.Check (property->GetVariant().GetBool()) ;
        }
        else
        {
            event.Enable(false);
            event.Check(false);
        }
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnStretchFactor(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("Stretch factor"));
        if (property)
        {
            long stretchFactor = property->GetVariant().GetLong();
            if (stretchFactor == 0)
                stretchFactor = 1;
            else
                stretchFactor = 0;

            wbDialogView* view = GetProxyView(doc);
            
            wxVariant value(stretchFactor, wxT("Stretch factor"));
            view->ApplyPropertyValue(doc->GetProxy(), value.GetName(), value);

            // doc->GetProxy()->SetPropertyLong(_T("Stretch factor"), stretchFactor);
        }
    }
}

void wbDialogModule::OnUpdateStretchFactor(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbProperty* property = doc->GetProxy()->GetProperties().FindProperty(_T("Stretch factor"));
        if (property)
        {
            event.Enable(true);
            event.Check(property->GetVariant().GetLong() > 0);
        }
        else
        {
            event.Enable(false);
            event.Check(false);
        }
    }
    else
    {
        event.Check(false);
        event.Enable(false);
    }
}

void wbDialogModule::OnOpenXRC(wxCommandEvent& event)
{
    // TODO
}

void wbDialogModule::OnExportXRC(wxCommandEvent& event)
{
    ExportXRC(NULL, true);
}

void wbDialogModule::OnExportXRCNoPrompt(wxCommandEvent& event)
{
    ExportXRC(NULL, false);
}

void wbDialogModule::ExportXRC(pmProject* project, bool prompt)
{
	if ( !project )
        project = pmGetProjectManager().GetSelectedProject() ;
	if ( project )
	{
        wxString wildcard = _T("*.xrc") ;
        wxString fullPath;
        wxString filename;
        wxString path;

        wbDialogModuleClientData* clientData = GetProjectClientData();
        if (clientData)
        {
            fullPath = clientData->m_xrcFilename;
        }

        if (!fullPath.IsEmpty() && !wxIsAbsolutePath(fullPath))
        {
            fullPath = project->GetProjectFolder() + wxFILE_SEP_PATH + fullPath;
        }
        
        if (prompt || fullPath.IsEmpty())
        {
            filename = wxFileNameFromPath(fullPath);
            path = wxPathOnly(fullPath);
            
            wxFileDialog dialog(wxTheApp->GetTopWindow(),
                _("Export XRC Resource As"),
                path, filename ,
                wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
            
            if (dialog.ShowModal() == wxID_OK)
            {
                fullPath = dialog.GetPath();
                if (clientData)
                    clientData->m_xrcFilename = MakeRelativeTo(project, fullPath) ;
            }
            else
                return;
        }
        
        wxString errMsg;
        errMsg.Printf(_("Could not save to %s"), (const wxChar*) fullPath);

        wxString xrcData;
        {
            wxStringOutputStream stream(& xrcData);
            
            wbXRCExporter exporter(false, false, clientData->m_archiveAllImageFiles) ;
            if (!exporter.Export( project->GetProjectRootNode(), stream, clientData->m_xrcEncoding))
            {
                wxMessageBox(errMsg, _T("XRC Export"), wxICON_EXCLAMATION|wxOK, wxTheApp->GetTopWindow());
                return;
            }
        }
        wbWriteText(fullPath, xrcData, project, clientData->m_xrcEncoding);
	}
}

void wbDialogModule::OnImportXRC(wxCommandEvent& event)
{
	pmProject *project = pmGetProjectManager().GetSelectedProject() ;
	if ( project )
	{
		wxString wildcard = _T("*.xrc") ;
        wxString fullPath;
        wxString filename;
        wxString path;

        wbDialogModuleClientData* clientData = GetProjectClientData();
        if (!clientData)
            return;
        
        {
            filename = wxFileNameFromPath(fullPath);
            path = wxPathOnly(fullPath);
            
            wxFileDialog dialog(wxTheApp->GetTopWindow(),
                _("Import XRC Resource From"),
                path, filename ,
                wildcard, wxFD_OPEN);
            
            if (dialog.ShowModal() == wxID_OK)
            {
                fullPath = dialog.GetPath();
            }
            else
                return;
        }
        
        wxString errMsg;
        errMsg.Printf(_("Could not open %s"), (const wxChar*) fullPath);

        if (!wxFileExists(fullPath))
        {
            wxMessageBox(errMsg, _("XRC Import"), wxICON_EXCLAMATION|wxOK, wxTheApp->GetTopWindow());
            return;
        }
        // Use a hidden dialog to calculate dialog units,
        // and specify whether we will work in dialog units
        // for all imported dialogs.
        wxDialog dummyDialog(NULL, -1, wxT("Dummy"), wxDefaultPosition);
        bool useDialogUnits = false;
        pmGetProjectManager().GetConfig()->Read(wxT("General/UseDialogUnits"), & useDialogUnits);
        wbXRCImporter importer(& dummyDialog, useDialogUnits) ;
        if (!importer.Import( clientData->GetDialogsRootNode() , fullPath  ))
        {
            return;
        }
	}
}

void wbDialogModule::OnImportRC(wxCommandEvent& event)
{
    if (!wxGetApp().GetShareware().IsRegistered() || wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL)
    {
        wxString msg;
        msg.Printf(_("Sorry, RC import is only available in DialogBlocks Standard Edition or above."));
        wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
        return ;
    }

	pmProject *project = pmGetProjectManager().GetSelectedProject() ;
	if ( project )
	{
		wxString wildcard = _T("*.rc") ;
        wxString fullPath;
        wxString filename;
        wxString path;

        wbDialogModuleClientData* clientData = GetProjectClientData();
        if (!clientData)
            return;

        wxArrayString paths;
        
        {
            filename = wxFileNameFromPath(fullPath);
            path = wxPathOnly(fullPath);
            
            wxFileDialog dialog(wxTheApp->GetTopWindow(),
                _("Select RC Files"),
                path, filename ,
                wildcard, wxFD_OPEN|wxFD_MULTIPLE);
            
            if (dialog.ShowModal() == wxID_OK)
            {
                dialog.GetPaths(paths);
            }
            else
                return;
        }

        size_t i;
        for (i = 0; i < paths.GetCount(); i++)
        {
            fullPath = paths[i];
            
            wxString errMsg;
            errMsg.Printf(_("Could not open %s"), (const wxChar*) fullPath);
            
            if (!wxFileExists(fullPath))
            {
                wxMessageBox(errMsg, _("RC Import"), wxICON_EXCLAMATION|wxOK, wxTheApp->GetTopWindow());
                return;
            }
            // Use a hidden dialog to calculate dialog units,
            // and specify whether we will work in dialog units
            // for all imported dialogs.
            wxDialog dummyDialog(NULL, -1, wxT("Dummy"), wxDefaultPosition);
            bool useDialogUnits = false;
            pmGetProjectManager().GetConfig()->Read(wxT("General/UseDialogUnits"), & useDialogUnits);
            wbRCImporter importer(& dummyDialog, useDialogUnits) ;
            if (!importer.Import( clientData->GetDialogsRootNode(), fullPath, clientData->m_sourceEncoding))
            {
                // Nothing to do
            }
        }
	}
}

void wbDialogModule::OnUpdateOpenXRC(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wbDialogModule::OnUpdateExportXRC(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

void wbDialogModule::OnUpdateImportXRC(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

void wbDialogModule::OnUpdateImportRC(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

wbDialogModuleClientData* wbDialogModule::GetProjectClientData(pmProject* project)
{
    wbDialogModuleClientData* clientData = NULL;
    if (!project)
    {
        pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
        if (!selDoc)
            return NULL;
//        if (selDoc->IsKindOf(CLASSINFO(wbDialogDocument)) || selDoc->IsKindOf(CLASSINFO(pmProjectRootNode)))
            project = selDoc->GetProject();
    }
    if (project)
        clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    return clientData;
}

// Called just after a new project has been created, initialised
// and displayed in the tree.
// If this function returns false, the new project is vetoed.
bool wbDialogModule::OnProjectNewPre(pmProject* project, const wxString& filename)
{
    CreateSpecialDocuments(project);
    return true;
}

// Called after the project has been opened and displayed.
bool wbDialogModule::OnProjectOpenPostDisplay(pmProject* project, const wxString& filename)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);

    wxASSERT(clientData != NULL);

    if (!project || !clientData)
        return false;

    // Find the root of the help hierarchy and of the
    // resource hierarchy.
    clientData->m_rootDialogsDocument = project->GetProjectRootNode();
    clientData->m_rootBitmapsDocument = project->GetProjectRootNode();
#if wbUSE_SOURCEEDITOR
    clientData->m_rootSourcesDocument = project->GetProjectRootNode();
#endif
#if wbUSE_RESOURCES_FOLDER
    clientData->m_rootResourcesDocument = project->GetProjectRootNode();
#endif

    wxObjectList::compatibility_iterator node = project->GetProjectRootNode()->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        if (child->IsKindOf(CLASSINFO(pmHTMLDocument)) && child->GetName() == wbROOT_DIALOGS_NAME)
            clientData->m_rootDialogsDocument = child;
        // Backwards compatibility
        else if (child->IsKindOf(CLASSINFO(pmHTMLDocument)) && child->GetName() == wxT("Dialogs"))
        {
            clientData->m_rootDialogsDocument = child;
            child->SetName(wbROOT_DIALOGS_NAME);
            child->UpdateTreeItem();
        }
        else if (child->IsKindOf(CLASSINFO(pmHTMLDocument)) &&
            ((child->GetName() == wbROOT_BITMAPS_NAME) ||
             (child->GetName() == wxT("Bitmaps"))))
            clientData->m_rootBitmapsDocument = child;
#if wbUSE_SOURCEEDITOR
        else if (child->IsKindOf(CLASSINFO(pmHTMLDocument)) &&
             (child->GetName() == wxT("Sources")))
             clientData->m_rootSourcesDocument = child;
#endif
#if wbUSE_RESOURCES_FOLDER
        else if (child->IsKindOf(CLASSINFO(pmHTMLDocument)) &&
             (child->GetName() == wxT("Resources")))
             clientData->m_rootResourcesDocument = child;
#endif
        node = node->GetNext();
    }

    ResetSpecialDocuments(project);

    if (clientData->m_rootDialogsDocument && clientData->m_rootDialogsDocument->GetChildren().GetCount() > 0)
    {
        pmGetProjectManager().ExpandDocument(pmGetProjectManager().GetTreeCtrl(), clientData->m_rootDialogsDocument);
    }

    return true;
}

static wxString gs_DialogFolderText = 
_T("<html>\
<body>\
\
<table cellspacing=3 cellpadding=4 width=\"100%\">\
<tr>\
<td valign=top width=150>\
<img src=\"dialogblocks.bin#zip:dialogblockslogo.png\" align=left>\
</td>\
\
<td align=left>\
<font size=+1><B>Windows</B></font><P>\
\
Add your windows under this folder.\
\
</font>\
</td>\
</tr>\
</table>\
</body>\
</html>");

static wxString gs_BitmapFolderText = 
_T("<html>\
<body>\
\
<table cellspacing=3 cellpadding=4 width=\"100%\">\
<tr>\
<td valign=top width=150>\
<img src=\"dialogblocks.bin#zip:dialogblockslogo.png\" align=left>\
</td>\
\
<td align=left>\
<font size=+1><B>Images</B></font><P>\
\
Add your image resources under this folder.\
\
</font>\
</td>\
</tr>\
</table>\
</body>\
</html>");


static wxString gs_SourcesFolderText = 
_T("<html>\
<body>\
\
<table cellspacing=3 cellpadding=4 width=\"100%\">\
<tr>\
<td valign=top width=150>\
<img src=\"dialogblocks.bin#zip:dialogblockslogo.png\" align=left>\
</td>\
\
<td align=left>\
<font size=+1><B>Sources</B></font><P>\
\
Add your other source files under this folder.\
\
</font>\
</td>\
</tr>\
</table>\
</body>\
</html>");

#if wbUSE_RESOURCES_FOLDER
static wxString gs_ResourcesFolderText = 
_T("<html>\
<body>\
\
<table cellspacing=3 cellpadding=4 width=\"100%\">\
<tr>\
<td valign=top width=150>\
<img src=\"dialogblocks.bin#zip:dialogblockslogo.png\" align=left>\
</td>\
\
<td align=left>\
<font size=+1><B>Resources</B></font><P>\
\
Add arbitrary resources to include in your zip file under this folder.\
\
</font>\
</td>\
</tr>\
</table>\
</body>\
</html>");

#endif


/// Add special folders: Help Files and Resources
bool wbDialogModule::CreateSpecialDocuments(pmProject* project)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    wxASSERT(clientData != NULL);
    if (!clientData)
        return false;

    wxString dialogsFolderText, bitmapsFolderText, sourcesFolderText;
    if (true) // (!wxGetApp().LoadTextResource(helpFolderText, _T("helpfiles.htm")))
        dialogsFolderText = gs_DialogFolderText;

    if (true) // (!wxGetApp().LoadTextResource(resourcesFolderText, _T("resources.htm")))
        bitmapsFolderText = gs_BitmapFolderText;

    if (true) // (!wxGetApp().LoadTextResource(resourcesFolderText, _T("resources.htm")))
        sourcesFolderText = gs_SourcesFolderText;

#if wbUSE_RESOURCES_FOLDER
    wxString resourcesFolderText;
    if (true)
        resourcesFolderText = gs_ResourcesFolderText;
#endif

    wxString bodyString = wbGetSystemColoursBodyTag();
    dialogsFolderText.Replace(wxT("<body>"), bodyString);
    bitmapsFolderText.Replace(wxT("<body>"), bodyString);
    sourcesFolderText.Replace(wxT("<body>"), bodyString);
#if wbUSE_RESOURCES_FOLDER
    resourcesFolderText.Replace(wxT("<body>"), bodyString);
#endif

    pmHTMLDocumentNonPersistent* dialogsFolder = new pmHTMLDocumentNonPersistent(wbROOT_DIALOGS_NAME );
    project->GetProjectRootNode()->AddChild(dialogsFolder);
    dialogsFolder->SetProject(project);
    dialogsFolder->SetText(dialogsFolderText);
    dialogsFolder->CreateNewDocument();
    dialogsFolder->SetLocked(true);
    dialogsFolder->SetIconName(_T("dialogsfolder"));
    dialogsFolder->SetCwd(pmGetProjectManager().GetAppDir());

#if wbUSE_SOURCEEDITOR
    pmHTMLDocumentNonPersistent* sourcesFolder = new pmHTMLDocumentNonPersistent(wbROOT_SOURCES_NAME );
    project->GetProjectRootNode()->AddChild(sourcesFolder);
    sourcesFolder->SetProject(project);
    sourcesFolder->SetText(sourcesFolderText);
    sourcesFolder->CreateNewDocument();
    sourcesFolder->SetLocked(true);
    sourcesFolder->SetIconName(_T("sourcesfolder"));
    sourcesFolder->SetCwd(pmGetProjectManager().GetAppDir());
#endif

    pmHTMLDocumentNonPersistent* bitmapsFolder = new pmHTMLDocumentNonPersistent(wbROOT_BITMAPS_NAME );
    project->GetProjectRootNode()->AddChild(bitmapsFolder);
    bitmapsFolder->SetProject(project);
    bitmapsFolder->SetText(bitmapsFolderText);
    bitmapsFolder->CreateNewDocument();
    bitmapsFolder->SetLocked(true);
    bitmapsFolder->SetIconName(_T("bitmapsfolder"));
    bitmapsFolder->SetCwd(pmGetProjectManager().GetAppDir());

#if wbUSE_RESOURCES_FOLDER

    pmHTMLDocumentNonPersistent* resourcesFolder = NULL;

#ifndef __WXDEBUG__
    if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_RESOURCE_FOLDER))
#endif
    {    
        resourcesFolder = new pmHTMLDocumentNonPersistent(wbROOT_RESOURCES_NAME );
        project->GetProjectRootNode()->AddChild(resourcesFolder);
        resourcesFolder->SetProject(project);
        resourcesFolder->SetText(resourcesFolderText);
        resourcesFolder->CreateNewDocument();
        resourcesFolder->SetLocked(true);
        resourcesFolder->SetIconName(_T("bitmapsfolder"));
        resourcesFolder->SetCwd(pmGetProjectManager().GetAppDir());
    }
#endif

    clientData->m_rootDialogsDocument = dialogsFolder;
    clientData->m_rootBitmapsDocument = bitmapsFolder;
#if wbUSE_SOURCEEDITOR
    clientData->m_rootSourcesDocument = sourcesFolder;
#endif
#if wbUSE_RESOURCES_FOLDER

#ifndef __WXDEBUG__
    if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_RESOURCE_FOLDER))
#endif
    {
        clientData->m_rootResourcesDocument = resourcesFolder;
    }
#endif

    return true;
}

/// Set the HTML for the special documents, each time the
/// index is loaded.
bool wbDialogModule::ResetSpecialDocuments(pmProject* project)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    wxASSERT(clientData != NULL);
    if (!clientData)
        return false;

    wxString dialogsFolderText, bitmapsFolderText, sourcesFolderText;
    if (true) // (!wxGetApp().LoadTextResource(helpFolderText, _T("helpfiles.htm")))
        dialogsFolderText = gs_DialogFolderText;

    if (true) // (!wxGetApp().LoadTextResource(resourcesFolderText, _T("resources.htm")))
        bitmapsFolderText = gs_BitmapFolderText;

    if (true) // (!wxGetApp().LoadTextResource(resourcesFolderText, _T("resources.htm")))
        sourcesFolderText = gs_SourcesFolderText;

#if wbUSE_RESOURCES_FOLDER
    wxString resourcesFolderText;
    if (true)
        resourcesFolderText = gs_ResourcesFolderText;
#endif

    wxString bodyString = wbGetSystemColoursBodyTag();
    dialogsFolderText.Replace(wxT("<body>"), bodyString);
    bitmapsFolderText.Replace(wxT("<body>"), bodyString);
    sourcesFolderText.Replace(wxT("<body>"), bodyString);
#if wbUSE_RESOURCES_FOLDER
    resourcesFolderText.Replace(wxT("<body>"), bodyString);
#endif

    if (clientData->m_rootDialogsDocument && clientData->m_rootDialogsDocument->IsKindOf(CLASSINFO(pmHTMLDocument)))
    {
        pmHTMLDocument* doc = (pmHTMLDocument*) clientData->m_rootDialogsDocument;
        doc->SetCwd(pmGetProjectManager().GetAppDir());
        doc->SetText(dialogsFolderText);
        doc->SetFilename(wxEmptyString);
        if (clientData->m_rootDialogsDocument->GetView())
        {
            clientData->m_rootDialogsDocument->GetView()->TransferDataToView(clientData->m_rootDialogsDocument);
        }
    }

    if (clientData->m_rootBitmapsDocument && clientData->m_rootBitmapsDocument->IsKindOf(CLASSINFO(pmHTMLDocument)))
    {
        pmHTMLDocument* doc = (pmHTMLDocument*) clientData->m_rootBitmapsDocument;
        doc->SetCwd(pmGetProjectManager().GetAppDir());
        doc->SetText(bitmapsFolderText);
        doc->SetFilename(wxEmptyString);
        if (clientData->m_rootBitmapsDocument->GetView())
        {
            clientData->m_rootBitmapsDocument->GetView()->TransferDataToView(clientData->m_rootBitmapsDocument);
        }
    }

#if wbUSE_RESOURCES_FOLDER

#ifndef __WXDEBUG__
    if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_RESOURCE_FOLDER))
#endif
    {
        if (clientData->m_rootResourcesDocument && clientData->m_rootResourcesDocument->IsKindOf(CLASSINFO(pmHTMLDocument)))
        {
            pmHTMLDocument* doc = (pmHTMLDocument*) clientData->m_rootResourcesDocument;
            doc->SetCwd(pmGetProjectManager().GetAppDir());
            doc->SetText(resourcesFolderText);
            doc->SetFilename(wxEmptyString);
            if (clientData->m_rootResourcesDocument->GetView())
            {
                clientData->m_rootResourcesDocument->GetView()->TransferDataToView(clientData->m_rootResourcesDocument);
            }
        }
        else
        {
            pmHTMLDocumentNonPersistent* resourcesFolder = new pmHTMLDocumentNonPersistent(wbROOT_RESOURCES_NAME );
            project->GetProjectRootNode()->AddChild(resourcesFolder);
            resourcesFolder->SetProject(project);
            resourcesFolder->SetText(resourcesFolderText);
            resourcesFolder->CreateNewDocument();
            resourcesFolder->SetLocked(true);
            resourcesFolder->SetIconName(_T("bitmapsfolder"));
            resourcesFolder->SetCwd(pmGetProjectManager().GetAppDir());
            clientData->m_rootResourcesDocument = resourcesFolder;
            pmGetProjectManager().AssociateDocument(pmGetProjectManager().GetTreeCtrl(), resourcesFolder, project->GetProjectRootNode());
            
            if (clientData->m_rootResourcesDocument->GetView())
            {
                clientData->m_rootResourcesDocument->GetView()->TransferDataToView(clientData->m_rootResourcesDocument);
            }
        }
    }
#endif

#if wbUSE_SOURCEEDITOR
    if (!clientData->m_rootSourcesDocument || project->GetProjectRootNode() == clientData->m_rootSourcesDocument)
    {
        pmHTMLDocument* sourcesFolder = new pmHTMLDocument(wbROOT_SOURCES_NAME );
        project->GetProjectRootNode()->AddChild(sourcesFolder);
        sourcesFolder->SetProject(project);
        sourcesFolder->SetText(gs_SourcesFolderText);
        sourcesFolder->CreateNewDocument();
        sourcesFolder->SetLocked(true);
        sourcesFolder->SetIconName(_T("sourcesfolder"));
        sourcesFolder->SetCwd(pmGetProjectManager().GetAppDir());
        clientData->m_rootSourcesDocument = sourcesFolder;
        pmGetProjectManager().AssociateDocument(pmGetProjectManager().GetTreeCtrl(), sourcesFolder, project->GetProjectRootNode());
    }
    if (clientData->m_rootSourcesDocument && clientData->m_rootSourcesDocument->IsKindOf(CLASSINFO(pmHTMLDocument)))
    {
        pmHTMLDocument* doc = (pmHTMLDocument*) clientData->m_rootSourcesDocument;
        doc->SetCwd(pmGetProjectManager().GetAppDir());
        doc->SetText(sourcesFolderText);
        doc->SetFilename(wxEmptyString);
        if (clientData->m_rootSourcesDocument->GetView())
        {
            clientData->m_rootSourcesDocument->GetView()->TransferDataToView(clientData->m_rootSourcesDocument);
        }
    }
#endif

    return true;
}

/// Import images
bool wbDialogModule::ImportImages(pmDocument* parentDoc)
{
    wxString defaultImageDir;
    pmGetProjectManager().GetConfig()->Read(wxT("General/LastImageDir"), & defaultImageDir);

    pmProject* project = pmGetProjectManager().GetSelectedProject();

    // TODO: find the frame
    wxWindow* parent = NULL;

    bool createImageCopies = true;
    pmGetProjectManager().GetConfigValue(_T("General/CopyImages"), createImageCopies);

    wxString msg(_("Please choose one or more images to import into the project."));
    heImportImageDialog importDialog;
    importDialog.SetCreateImageCopies(createImageCopies);
    importDialog.Create(defaultImageDir, project, heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT, true, msg,
        parent, _("Image Chooser"));

    if (importDialog.ShowModal() == wxID_OK)
    {
        createImageCopies = importDialog.GetCreateImageCopies();
        pmGetProjectManager().SetConfigValue(_T("General/CopyImages"), createImageCopies);

        defaultImageDir = importDialog.GetSelectedImageFolder();
        pmGetProjectManager().GetConfig()->Write(wxT("General/LastImageDir"), defaultImageDir);

        wxArrayString imageFiles = importDialog.GetMultipleSelection();
        if (imageFiles.GetCount() > 0)
        {
            pmDocument* lastDoc = NULL;
            int i;
            for (i = 0; i < (int) imageFiles.GetCount(); i++)
            {
                wxString filename(imageFiles[(size_t) i]);

                lastDoc = ImportImage(filename, project, createImageCopies);
            }
            if (lastDoc)
                pmGetProjectManager().DisplayDocument(lastDoc, true);
        }
        return true;
    }
    else
        return false;
}

pmImageNoteDocument* wbDialogModule::ImportImage(const wxString& filename, pmProject* project,
                                                 bool createImageCopy, const wxString& imageRelativePath)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    wxASSERT(clientData != NULL);
    if (!clientData)
        return NULL;

    pmDocument* rootDoc = clientData->m_rootBitmapsDocument;
    pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* parentDoc = NULL;
    if (selDoc->IsFolder() && selDoc->IsDescendant(rootDoc))
        parentDoc = selDoc;
    else
        parentDoc = rootDoc;

    wxString destFilename; // The full path
    wxString relativePath; // The relative path, to be appended to the project root
    if (createImageCopy)
    {
        if (!imageRelativePath.IsEmpty())
        {
            // Use a full relative path, don't just put the filename in the project root

            wxString folder = project->GetProjectFolder() + wxFILE_SEP_PATH + imageRelativePath;
            destFilename = folder + wxFILE_SEP_PATH + wxFileNameFromPath(filename);

            if (!wxDirExists(folder))
                AnthemionFileUtilities::MkDirRecursively(folder);

            relativePath = folder + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
        }
        else
        {
            destFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + wxFileNameFromPath(filename);
            relativePath = wxFileNameFromPath(destFilename) ;
        }

        // Don't make a new filename if the one you're importing _is_ in the project
        // directory
        wxString destFilenameLower(destFilename.Lower());
        wxString filenameLower(filename.Lower());
#ifdef __WXMSW__
        if (destFilenameLower != filenameLower)
#else
        if (destFilename != filename)
#endif
        {  
            int suffixCount = 1;
            // Rename to avoid filename clashes
            wxString path, name, ext;
            wxFileName::SplitPath(destFilename, & path, & name, & ext);
            wxString f = destFilename;
                
            while (wxFileExists(f))
            {
                wxString suffix;
                suffix.Printf(_T("%d"), suffixCount);
                
                f = path + wxFILE_SEP_PATH + name + suffix;
                if (!ext.IsEmpty())
                    f = f + _T(".") + ext;
                
                suffixCount ++;
            }
            destFilename = f;
            
            if (!wxCopyFile(filename, destFilename))
            {
                wxString msg;
                msg.Printf(_T("Could not copy %s to %s"), filename.c_str(), destFilename.c_str());
                wxLogError(msg);
                return NULL;
            }
        }
    }
    else
    {
        destFilename = filename;
        wxFileName fn(destFilename);

        // Try to make relative
        if (fn.MakeRelativeTo(project->GetProjectFolder() + wxFILE_SEP_PATH))
            relativePath = fn.GetFullPath();
        else
            // Didn't succeed, so make it absolute
            relativePath = destFilename;
    }
    
#ifdef __WXMSW__
    relativePath.Replace(wxT("\\"), wxT("/"));
#endif

    wxString name(wxFileNameFromPath(relativePath));
    // FileUtilities::StripExtension(name);

    pmImageNoteDocument* newDoc = new pmImageNoteDocument(name);

    newDoc->SetOwnsFile(createImageCopy);

    parentDoc->AddChild(newDoc);
    newDoc->SetProject(project);
    newDoc->SetFilename(relativePath);
    // newDoc->SetCreationDate(wxDateTime::Now());
    newDoc->SetModified(false);
    newDoc->SetUseFileNameAsTitle(false);
    
    project->SetModified(true);

    if (createImageCopy)
        project->AppendToAddList(destFilename);

    // In case we're reimporting a deleted image
    project->RemoveFromDeleteList(destFilename);
    
    pmGetProjectManager().AssociateDocument(newDoc, parentDoc);

    return newDoc;
}

/// Imports arbitrary file into the project (chooses which
/// to create)
pmDocument* wbDialogModule::ImportFile(const wxString& filename, pmProject* project)
{
    wxString actualFilename = filename;
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);
    ext.MakeLower();
    if (pmDetermineImageType(actualFilename) != -1)
    {
        bool copyImage = false;
        wxString msg;
        msg.Printf(wxT("Importing %s.\nTake a copy of this image (Yes), or link to it (No)?\nIf you link, the original file will be preserved\neven if you delete this document."), filename.c_str());
        int ans = wxMessageBox(msg, wxT("Image Import"), wxYES_NO|wxCANCEL|wxICON_QUESTION, wxTheApp->GetTopWindow());
        if (ans == wxYES)
            copyImage = true;
        else if (ans == wxNO)
            copyImage = false;
        else
            return NULL;
        
        return ImportImage(actualFilename, project, copyImage);
    }
    return NULL;
}

void wbDialogModule::OnProperties(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    wxWindow* parent = NULL;
    // TODO: find parent window
    if (doc && doc->GetView() && doc->GetView()->CanShowProperties())
    {
        doc->GetView()->ShowProperties(parent);
    }
}

void wbDialogModule::OnUpdateProperties(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable (doc && doc->GetView() && doc->GetView()->CanShowProperties() ) ;
}

void wbDialogModule::OnImportImages(wxCommandEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();

    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    wxASSERT(clientData != NULL);
    if (!clientData)
        return;

    pmDocument* rootDoc = clientData->m_rootBitmapsDocument;
    pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* parentDoc = NULL;
    if (selDoc->IsFolder() && selDoc->IsDescendant(rootDoc))
        parentDoc = selDoc;
    else
        parentDoc = rootDoc;

    ImportImages(parentDoc);
}

void wbDialogModule::OnUpdateImportImages(wxUpdateUIEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL);
}

void wbDialogModule::OnPasteNewImage(wxCommandEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();

    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    wxASSERT(clientData != NULL);
    if (!clientData)
        return;

    pmDocument* rootDoc = clientData->m_rootBitmapsDocument;
    pmDocument* selDoc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* parentDoc = NULL;
    if (selDoc->IsFolder() && selDoc->IsDescendant(rootDoc))
        parentDoc = selDoc;
    else
        parentDoc = rootDoc;

    pmDocumentTemplate* t = pmGetProjectManager().FindTemplateByInfo(CLASSINFO(pmImageNoteDocument));

    if (t && t->CanPasteNewFromClipboard())
    {
        pmDocument* doc = t->PasteNewFromClipboard();
        
        if (doc)
        {
            parentDoc->AddChild(doc);
            doc->SetProject(parentDoc->GetProject());           
            doc->CreateNewDocument();
            
            pmGetProjectManager().AssociateDocument(pmGetProjectManager().GetTreeCtrl(), doc, parentDoc);
            pmGetProjectManager().DisplayDocument(doc, true);
            
            parentDoc->GetProject()->SetModified(true);
            doc->Save();
        }
    }
}

void wbDialogModule::OnUpdatePasteNewImage(wxUpdateUIEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    pmDocumentTemplate* t = pmGetProjectManager().FindTemplateByInfo(CLASSINFO(pmImageNoteDocument));
    event.Enable(project != NULL && t != NULL && t->CanPasteNewFromClipboard());
}

void wbDialogModule::OnShowDialogEditor(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        wbDialogView* view = (wbDialogView*) doc->GetView();

        view->GetTopLevelNotebook()->SetSelection(0);
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
        ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(0);
#endif
    }
}

void wbDialogModule::OnShowCodeEditorH(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        wbDialogView* view = (wbDialogView*) doc->GetView();

        view->GetTopLevelNotebook()->SetSelection(1);
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
        ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(0);
#endif

        wbDialogDocument* currentDoc = view->GetCurrentDocumentWithSeparateFiles();
        
        wxASSERT (currentDoc != NULL);

        if (currentDoc && currentDoc->IsModified())
        {
            int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;
            view->SyncDocument(currentDoc, flags);
        }
    }
}

void wbDialogModule::OnShowCodeEditorCPP(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        wbDialogView* view = (wbDialogView*) doc->GetView();

        view->GetTopLevelNotebook()->SetSelection(2);
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
        ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(0);
#endif

        wbDialogDocument* currentDoc = view->GetCurrentDocumentWithSeparateFiles();
        
        wxASSERT (currentDoc != NULL);

        if (currentDoc && currentDoc->IsModified())
        {
            int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;
            view->SyncDocument(currentDoc, flags);
        }
    }
}

void wbDialogModule::OnShowCodeEditorXRC(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        wbDialogView* view = (wbDialogView*) doc->GetView();

        view->GetTopLevelNotebook()->SetSelection(3);
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
        ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(0);
#endif

        wbDialogDocument* currentDoc = view->GetCurrentDocumentWithSeparateFiles();
        
        wxASSERT (currentDoc != NULL);

        if (currentDoc && currentDoc->IsModified())
        {
            int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;
            view->SyncDocument(currentDoc, flags);
        }
    }
}

void wbDialogModule::OnUpdateIfDialogDocSelected(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable(doc != NULL && doc->GetView() != NULL);
}

void wbDialogModule::OnShowDescriptionWindow(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    wbDialogView::SetShowDescriptionWindow( !wbDialogView::GetShowDescriptionWindow());
    if (doc && doc->GetView())
    {
        wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);
        view->GetDialogContainerWindow()->GetPropertyEditor()->ShowDescriptionWindow(wbDialogView::GetShowDescriptionWindow());
    }
}

void wbDialogModule::OnUpdateShowDescriptionWindow(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable(doc != NULL && doc->GetView() != NULL);
    event.Check(wbDialogView::GetShowDescriptionWindow());
}

void wbDialogModule::OnShowProjectOutlineWindow(wxCommandEvent& event)
{
    bool showOutline = !pmGetProjectManager().GetWorkspaceWindow()->IsShown();
#if 0
    pmGetProjectManager().GetConfig()->Read(_T("General/ShowProjectOutline"), & showOutline);
    showOutline = !showOutline;
#endif
    ShowProjectOutlineWindow(showOutline);
}

void wbDialogModule::OnUpdateShowProjectOutlineWindow(wxUpdateUIEvent& event)
{
#if pmUSE_AUI
    event.Check(pmGetProjectManager().GetWorkspaceWindow()->IsShown());
#else
    wxSplitterWindow* splitterWindow = pmGetProjectManager().GetSplitterWindow();
    event.Check(splitterWindow->IsSplit());
#endif
}

void wbDialogModule::OnShowSizers(wxCommandEvent& event)
{
    bool showSizers = true;
    pmGetProjectManager().GetConfig()->Read(_T("General/ShowSizers"), & showSizers);
    showSizers = !showSizers;

    pmGetProjectManager().GetConfig()->Write(_T("General/ShowSizers"), showSizers);

    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        wbDialogView* view = wxDynamicCast(node->GetData(), wbDialogView);
        if (view && view->GetDialogScrolledWindow() && view->GetDialogScrolledWindow()->GetDialogPanel())
        {
            view->GetDialogScrolledWindow()->GetDialogPanel()->Refresh();
        }
        node = node->GetNext();
    }
}

void wbDialogModule::OnUpdateShowSizers(wxUpdateUIEvent& event)
{
    bool showSizers = true;
    pmGetProjectManager().GetConfig()->Read(_T("General/ShowSizers"), & showSizers);
    event.Check(showSizers);
}

void wbDialogModule::ShowProjectOutlineWindow(bool show)
{
#if pmUSE_AUI
    pmGetProjectManager().GetAuiManager().GetPane(wxT("Workspace")).Show(show);
    pmGetProjectManager().GetAuiManager().Update();
#else
    wxSplitterWindow* splitterWindow = pmGetProjectManager().GetSplitterWindow();
    if (show && !splitterWindow->IsSplit())
    {
        pmGetProjectManager().GetWorkspaceWindow()->Show(true);
        splitterWindow->SplitVertically(pmGetProjectManager().GetWorkspaceWindow(),
            splitterWindow->GetWindow1(), pmGetProjectManager().GetProjectWorkspaceSplitterSize());
    }
    else if (!show && splitterWindow->IsSplit())
    {
        pmGetProjectManager().SetProjectWorkspaceSplitterSize(pmGetProjectManager().GetSplitterWindow()->GetSashPosition());
        splitterWindow->GetWindow1()->Show(false);
        splitterWindow->Unsplit(splitterWindow->GetWindow1());
    }
#endif
    pmGetProjectManager().GetConfig()->Write(_T("General/ShowProjectOutline"), show);
}

void wbDialogModule::OnShowOutputWindow(wxCommandEvent& event)
{
    bool showOutput = !wxGetApp().GetOutputWindow()->IsShown();

    ShowOutputWindow(showOutput);
}

void wbDialogModule::OnUpdateShowOutputWindow(wxUpdateUIEvent& event)
{
#if pmUSE_AUI
    event.Check(wxGetApp().GetOutputWindow()->IsShown());
#else
    wxSplitterWindow* splitterWindow = pmGetProjectManager().GetTopLevelSplitterWindow();
    event.Check(splitterWindow && splitterWindow->IsSplit());
#endif
}

void wbDialogModule::ShowOutputWindow(bool show, wbOutputWindowType which)
{
#if pmUSE_AUI
    int bestHeight = 150;
    if (pmGetProjectManager().GetConfig() && pmGetProjectManager().GetConfig()->HasEntry(wxT("Misc/OutputWindowY")))
        pmGetProjectManager().GetConfigValue(wxT("Misc/OutputWindowY"), bestHeight);

    if (show)
    {
        wxGetApp().GetOutputWindow()->SetSize(wxGetApp().GetOutputWindow()->GetSize().x, bestHeight);
        pmGetProjectManager().GetAuiManager().GetPane(wxT("Output")).BestSize(wxGetApp().GetOutputWindow()->GetSize().x, bestHeight);
    }
    else
    {
        if (wxGetApp().GetOutputWindow()->IsShown())
        {
            bestHeight = wxGetApp().GetOutputWindow()->GetSize().y;
            pmGetProjectManager().SetConfigValue(wxT("Misc/OutputWindowY"), bestHeight);
        }
    }
    pmGetProjectManager().GetAuiManager().GetPane(wxT("Output")).Show(show);
    pmGetProjectManager().GetAuiManager().Update();
#else
    wxSplitterWindow* splitterWindow = pmGetProjectManager().GetTopLevelSplitterWindow();
    if (splitterWindow && show && !splitterWindow->IsSplit())
    {
        pmGetProjectManager().GetOutputWindow()->Show(true);
        splitterWindow->SplitHorizontally(splitterWindow->GetWindow1(),
            pmGetProjectManager().GetOutputWindow(), pmGetProjectManager().GetTopLevelSplitterSize());
    }
    else if (splitterWindow && !show && splitterWindow->IsSplit())
    {
        pmGetProjectManager().SetTopLevelSplitterSize(pmGetProjectManager().GetTopLevelSplitterWindow()->GetSashPosition());
        splitterWindow->GetWindow2()->Show(false);
        splitterWindow->Unsplit(splitterWindow->GetWindow2());
    }
#endif
    if (show)
    {
        if (which == wbOutputWindowLog)
            wxGetApp().GetOutputWindow()->ShowLogWindow();
        else if (which == wbOutputWindowErrors)
            wxGetApp().GetOutputWindow()->ShowErrorWindow();
        else if (which == wbOutputWindowDebug)
            wxGetApp().GetOutputWindow()->ShowDebugWindow();
        else if (which == wbOutputWindowAnalyze)
            wxGetApp().GetOutputWindow()->ShowAnalysisWindow();
    }

    pmGetProjectManager().GetConfig()->Write(_T("General/ShowOutputWindow"), show);
}

/// Finds the document with the given name under this document
pmDocument* wbDialogModule::FindDocument(pmProject* project, const wxString& name, pmDocument* doc)
{
    if (doc->GetName() == name)
        return doc;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmDocument* found = FindDocument(project, name, child);
        if (found)
            return found;
        node = node->GetNext();
    }
    return NULL;
}

/// Finds the document with the given relative filename under this document
pmDocument* wbDialogModule::FindDocumentByFilename(pmProject* project, const wxString& filename, pmDocument* doc)
{
    if (doc->GetFilename() == filename)
        return doc;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmDocument* found = FindDocumentByFilename(project, filename, child);
        if (found)
            return found;
        node = node->GetNext();
    }
    return NULL;
}


/// Finds the dialog document associated with Classname[/identifier]
wbDialogDocument* wbDialogModule::FindDialogDocument(pmProject* project, const wxString& className,
        const wxString& identifier, pmDocument* doc)
{
    if (!doc)
        doc = project->GetProjectRootNode();
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        wbProxy* proxy = dialogDoc->GetProxy()->FindWindowByClassName(className);
        if (proxy)
        {
            if (!identifier.IsEmpty())
            {
                wbProxy* proxy2 = proxy->FindWindowByIdName(identifier);
                if (proxy2)
                    return proxy2->GetDocument();
                else
                    return NULL;
            }
            else
                return proxy->GetDocument();
        }
        else
            return NULL;
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wbDialogDocument* d = FindDialogDocument(project, className, identifier, child);
        if (d)
            return d;
        node = node->GetNext();
    }
    return NULL;
}

/// Finds all top-level elements
void wbDialogModule::FindTopLevelDocuments(pmProject* project, wxList& docs, pmDocument* doc)
{
    if (!doc)
        doc = project->GetProjectRootNode();
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        if (dialogDoc->GetProxy()->IsIndependent() ||
            dialogDoc->GetProxy()->IsKindOf(CLASSINFO(wbAppProxy)))
        {
            if (!docs.Find(dialogDoc))
                docs.Append(dialogDoc);
        }
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        FindTopLevelDocuments(project, docs, child);
        node = node->GetNext();
    }
}

/// Find window id for all dialog documents in current project, 
wbProxy* wbDialogModule::FindWindowById(pmProject* project, int id, pmDocument* doc, wbProxy* exceptThis)
{
    if (!project)
        return NULL;
    if (!doc)
    {
        doc = project->GetProjectRootNode();
        if (!doc)
            return NULL;
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        wbProxy* proxy = dialogDoc->GetProxy()->FindWindowById(id, NULL, exceptThis);
        if (proxy)
            return proxy;
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wbProxy* proxy = FindWindowById(project, id, child, exceptThis);
        if (proxy)
            return proxy;
        node = node->GetNext();
    }
    return NULL;
}

/// Find window id name for all dialog documents in current project, 
wbProxy* wbDialogModule::FindWindowByIdName(pmProject* project, const wxString& name, pmDocument* doc)
{
    if (!project)
        return NULL;
    if (!doc)
    {
        doc = project->GetProjectRootNode();
        if (!doc)
        return NULL;
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        wbProxy* proxy = dialogDoc->GetProxy()->FindWindowByIdName(name);
        if (proxy)
            return proxy;
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wbProxy* proxy = FindWindowByIdName(project, name, child);
        if (proxy)
            return proxy;
        node = node->GetNext();
    }
    return NULL;
}

/// Find window by class name for all dialog documents in current project, 
wbProxy* wbDialogModule::FindWindowByClassName(pmProject* project, const wxString& name, pmDocument* doc)
{
    if (!project)
        return NULL;
    if (!doc)
    {
        doc = project->GetProjectRootNode();
        if (!doc)
        return NULL;
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        wbProxy* proxy = dialogDoc->GetProxy()->FindWindowByClassName(name);
        if (proxy)
            return proxy;
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wbProxy* proxy = FindWindowByClassName(project, name, child);
        if (proxy)
            return proxy;
        node = node->GetNext();
    }
    return NULL;
}

/// Populate hashmaps for identifier names and values
void wbDialogModule::FillIdentifierTables(pmProject* project, pmDocument* doc)
{
    if (!project)
        return ;
    if (!doc)
    {
        ClearIdentifierTables();

        doc = project->GetProjectRootNode();
        if (!doc)
            return ;
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        FillIdentifierTables(project, dialogDoc->GetProxy());
    }

    if (!dialogDoc) // we may have already recursed
    {
        wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
        while (node)
        {
            pmDocument* child = (pmDocument*) node->GetData();
            FillIdentifierTables(project, child);
            node = node->GetNext();
        }
    }
}

void wbDialogModule::FillIdentifierTables(pmProject* project, wbProxy* proxy)
{
    if (!project)
        return ;
    
    if (proxy && proxy->HasProperty(wxT("Id name")))
    {
        wxString name = proxy->GetPropertyString(wxT("Id name"));
        if (!name.IsEmpty())
        {
            wbProxyElementIdNameHashMap::iterator it1 = sm_elementIdNameHashMap.find(name);
            if (it1 == sm_elementIdNameHashMap.end())
            {
                sm_elementIdNameHashMap[name] = 1;
            }
            else
                sm_elementIdNameHashMap[name] = sm_elementIdNameHashMap[name] + 1;
        }
        
        if (proxy->HasProperty(wxT("Id value")))
        {
            long id = proxy->GetPropertyLong(wxT("Id value"));
            
            wxLongToLongHashMap::iterator it1 = sm_elementIdValueHashMap.find(id);
            if (it1 == sm_elementIdValueHashMap.end())
            {
                sm_elementIdValueHashMap[id] = 1;
            }
            else
                sm_elementIdValueHashMap[id] = sm_elementIdValueHashMap[id] + 1;
        }
    }
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        FillIdentifierTables(project, child);
        node = node->GetNext();
    }
}

/// Clear hashmaps for identifier names and values
void wbDialogModule::ClearIdentifierTables()
{
    sm_elementIdNameHashMap.clear();
    sm_elementIdValueHashMap.clear();
}

/// Check if this id name exists already
bool wbDialogModule::IsIdentifierNameTaken(const wxString& candidateIdName, const wxString& existingIdName)
{
    wbProxyElementIdNameHashMap::iterator it1 = sm_elementIdNameHashMap.find(candidateIdName);

    int count = 0;
    if (it1 != sm_elementIdNameHashMap.end())
    {
        count = sm_elementIdNameHashMap[candidateIdName] ;
    }

    // Don't find self
    if (candidateIdName == existingIdName)
        count --;

    return (count > 0);
}

/// Check if this id value exists already
bool wbDialogModule::IsIdentifierValueTaken(long candidateIdValue, long existingIdValue)
{
    wxLongToLongHashMap::iterator it1 = sm_elementIdValueHashMap.find(candidateIdValue);

    int count = 0;
    if (it1 != sm_elementIdValueHashMap.end())
    {
        count = sm_elementIdValueHashMap[candidateIdValue] ;
    }

    // Don't find self
    if (candidateIdValue == existingIdValue)
        count --;

    return (count > 0);
}

/// Get the number of times this value has been used
int wbDialogModule::GetIdentifierValueUsageCount(long idValue)
{
    wxLongToLongHashMap::iterator it1 = sm_elementIdValueHashMap.find(idValue);

    int count = 0;
    if (it1 != sm_elementIdValueHashMap.end())
    {
        count = sm_elementIdValueHashMap[idValue] ;
    }

    return count;
}

/// Add the identifier name
void wbDialogModule::AddIdentifierName(const wxString& idName)
{
    wbProxyElementIdNameHashMap::iterator it1 = sm_elementIdNameHashMap.find(idName);
    if (it1 == sm_elementIdNameHashMap.end())
    {
        sm_elementIdNameHashMap[idName] = 1;
    }
    else
        sm_elementIdNameHashMap[idName] = sm_elementIdNameHashMap[idName] + 1;
}

/// Add the identifier value
void wbDialogModule::AddIdentifierValue(long idValue)
{
    wxLongToLongHashMap::iterator it1 = sm_elementIdValueHashMap.find(idValue);
    if (it1 == sm_elementIdValueHashMap.end())
    {
        sm_elementIdValueHashMap[idValue] = 1;
    }
    else
        sm_elementIdValueHashMap[idValue] = sm_elementIdValueHashMap[idValue] + 1;
}

/// Get the number of times this name has been used
int wbDialogModule::GetIdentifierNameUsageCount(const wxString& idName)
{
    wbProxyElementIdNameHashMap::iterator it1 = sm_elementIdNameHashMap.find(idName);

    int count = 0;
    if (it1 != sm_elementIdNameHashMap.end())
    {
        count = sm_elementIdNameHashMap[idName] ;
    }

    return count;
}

/// Check if this filename was already taken, returning true if so
bool wbDialogModule::FilenameWasUsed(pmProject* project, const wxString& filename, wbProxy* ignoreThis, wxString& msg, pmDocument* doc)
{
    if (filename.IsEmpty())
        return false;

    if (!doc)
    {
        doc = project->GetProjectRootNode();

        // At this point, also look at other source files
        wxArrayString sourceFiles;
        GetExtraSourceFiles(project, sourceFiles, false /* fullPath */);

        if (sourceFiles.Index(filename) != wxNOT_FOUND)
        {
            msg.Printf(_("Sorry, filename \"%s\" was already used."), (const wxChar*) filename);
            return true;
        }
    }
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy() && dialogDoc->GetProxy() != ignoreThis && (!ignoreThis || (dialogDoc->GetProxy() != ignoreThis->GetPertinentProxy())))
    {
        if (filename == dialogDoc->GetProxy()->GetImplementationFilename(true) ||
            filename == dialogDoc->GetProxy()->GetHeaderFilename(true) ||
            filename == dialogDoc->GetProxy()->GetXRCFilename(true))
        {
            wxString proxyName(dialogDoc->GetProxy()->GetPropertyString(wxT("Id name")));
            if (proxyName.IsEmpty())
                proxyName = dialogDoc->GetProxy()->GetPropertyString(wxT("Class"));
            if (proxyName.IsEmpty())
                proxyName = _("another element");
            msg.Printf(_("Sorry, the filename \"%s\" was already used by %s."), (const wxChar*) filename, (const wxChar*) proxyName);
            return true;
        }
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        if (FilenameWasUsed(project, filename, ignoreThis, msg, child))
            return true;
        node = node->GetNext();
    }
    return false;
}

void wbDialogModule::OnChangePlatform(wxCommandEvent& event)
{
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (clientData)
    {
        clientData->SetPlatform(event.GetString());

        wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
        if (dialogDoc)
        {
            wbDialogView* dialogView = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
            if (dialogView && !dialogView->GetSettingPlatform())
                dialogView->RefreshElements();
        }
    }
}

void wbDialogModule::OnUpdateChangePlatform(wxUpdateUIEvent& event)
{
    wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable(dialogDoc != NULL);
}

#if wbUSE_CONFIGURATION
void wbDialogModule::OnChangeConfiguration(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData(currentProject);
    if (clientData)
    {
        clientData->m_configuration = event.GetString();
        currentProject->SetModified(true);
    }
}

void wbDialogModule::OnUpdateChangeConfiguration(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject != m_lastProjectForConfig)
    {
        UpdateConfigSelector();
        m_lastProjectForConfig = currentProject;
    }

    event.Enable(currentProject != NULL);
}

void wbDialogModule::OnShowConfigurations(wxCommandEvent& event)
{
    wxGetApp().ShowSettings(_("Configurations"));
}

void wbDialogModule::OnUpdateShowConfigurations(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL);
}

void wbDialogModule::SetConfiguration(pmProject* project, const wxString& configName)
{
    pmProject* currentProject = project ? project : pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbDialogModuleClientData* clientData = GetProjectClientData(currentProject);
        if (clientData)
            clientData->m_configuration = configName;

        pmFrame* frame = ((pmFrame*) wxGetApp().GetTopWindow());
        if (!frame->GetFrameToolBar())
            return;

        wbCONFIG_CONTROL_CLASS* comboBox = (wbCONFIG_CONTROL_CLASS*) frame->GetFrameToolBar()->FindWindow(wbID_CONFIG_SELECTOR);
        if (comboBox && comboBox->FindString(configName) != -1)
            comboBox->SetStringSelection(configName);            
    }
}

void wbDialogModule::UpdateConfigSelector(pmProject* project)
{
    pmProject* currentProject = project ? project : pmGetProjectManager().GetSelectedProject();
    wxToolBar* toolBar = ((pmFrame*) wxGetApp().GetTopWindow())->GetFrameToolBar();

    if (!toolBar)
       return;

    wbCONFIG_CONTROL_CLASS* comboBox = (wbCONFIG_CONTROL_CLASS*) toolBar->FindWindow(wbID_CONFIG_SELECTOR);
    if (comboBox)
    {
#ifdef __WXMSW__
        comboBox->Show(false);
#endif

        comboBox->Clear();
        comboBox->Append(wxT("<None>"));

        wxArrayString arrConfig;

        if (currentProject)
        {
            wxList configs;
            GetConfigurations(currentProject, configs);
            
            wxObjectList::compatibility_iterator node = configs.GetFirst();
            while (node)
            {
                wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
                wxString configName = doc->GetName();
                arrConfig.Add(configName);
                node = node->GetNext();            
            }

            arrConfig.Sort();
#if 1
            comboBox->Append(arrConfig);
#else
            size_t i;
            for (i = 0; i < arrConfig.GetCount(); i++)
            {
                comboBox->Append(arrConfig[i]);
            }
#endif
            wbDialogModuleClientData* clientData = GetProjectClientData(currentProject);
            if (clientData && !clientData->m_configuration.IsEmpty() && comboBox->FindString(clientData->m_configuration) != -1)
            {
                comboBox->SetStringSelection(clientData->m_configuration);
            }
            else if (comboBox->GetCount() > 0)
            {
                comboBox->SetSelection(0);
                if (clientData)
                    clientData->m_configuration = comboBox->GetString(0);
            }
        }

#ifdef __WXMSW__
        // For some reason, on wxMSW there is a display glitch under the
        // combobox. Something to do with the combobox getting resized when contents
        // changed.
        comboBox->Show(true);
#endif

#if 0 // def __WXMSW__
        // For some reason, on wxMSW there is a display glitch under the
        // combobox. Something to do with the combobox getting resized when contents
        // changed.
        wxRect rect(comboBox->GetRect());
        rect.height += 5;
        rect.SetPosition(toolBar->ClientToScreen(rect.GetPosition()));
        rect.SetPosition(wxGetApp().GetTopWindow()->ScreenToClient(rect.GetPosition()));
        wxGetApp().GetTopWindow()->RefreshRect(rect);
#endif
    }
}

/// Get current configuration for selected project
wbConfigDataDocument* wbDialogModule::GetSelectedConfiguration(pmProject* project)
{
    pmProject* currentProject = project ? project : pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbDialogModuleClientData* clientData = GetProjectClientData();
        if (clientData && !clientData->m_configuration.IsEmpty())
        {
            wbConfigDataDocument* doc = wxDynamicCast(FindConfiguration(currentProject, clientData->m_configuration),
                                            wbConfigDataDocument);
            return doc;
        }
    }
    return NULL;
}

/// Get current configuration name for selected project
wxString wbDialogModule::GetSelectedConfigurationName(pmProject* project)
{
    wbConfigDataDocument* doc = GetSelectedConfiguration(project);
    if (doc)
        return doc->GetName();
    else
        return wxEmptyString;
}

/// Check/prompt for compiler path for this compiler, returning false
/// if it didn't check out.
bool wbDialogModule::CheckCompilerPath(const wxString& compilerName, wbConfigDataDocument* doc)
{
    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(compilerName);
    if (!templ)
        return false;

    /// The name of the variable name used for this compiler's path
    /// is known by the template
    wxString pathVariableName = templ->GetCompilerPathVariableName(doc);

    // wxString path = wxGetApp().GetPaths().GetPath(pathVariableName);
    wxString path = templ->GetExpandedVariable(doc, wxT("Compiler location"));
    wxString errMsg;
    if (!templ->CheckCompilerPath(path, errMsg))
    {
        wbCompilerPathDialog dialog(templ, path, errMsg, NULL);
        if (dialog.ShowModal() == wxID_OK)
        {
            wxGetApp().GetPaths().SetPath(pathVariableName, dialog.GetCompilerPath());
            return true;
        }
        else
            return false;
    }
    else
        return true;
}

static void wbNoConfigurationWarning(const wxString& caption)
{
    wxString msg;
    msg.Printf(_("Sorry, a suitable configuration was not selected.\n\nPlease add configurations via the Settings dialog, and then select a configuration\nfrom the drop-down list on the toolbar."));
    wxMessageBox(msg, caption, wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
}

/// Generate the makefile for the selected project and configuration
bool wbDialogModule::GenerateMakefile()
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(_("Makefile Generation"));
            return false;
        }

        wxList configs;
        return GenerateMakefile(currentProject, doc, configs);
    }
    return false;
}

/// Generate all makefiles
bool wbDialogModule::GenerateAllMakefiles(pmProject* currentProject)
{
    if (currentProject)
    {
        wxList allConfigs;
        GetConfigurations(currentProject, allConfigs);
        
        while (allConfigs.GetCount() > 0)
        {
            wbConfigDataDocument* doc = wxDynamicCast(allConfigs.GetFirst()->GetData(), wbConfigDataDocument);

            wxList configs;
            GenerateMakefile(currentProject, doc, configs);

            if (!configs.Find(doc))
                configs.Append(doc);

            // Now remove all documents we used to generate the makefile from our list of
            // configurations. This should always remove at least the first configuration.

            wxObjectList::compatibility_iterator node = configs.GetFirst();
            while (node)
            {
                wbConfigDataDocument* doc2 = wxDynamicCast(node->GetData(), wbConfigDataDocument);

                allConfigs.DeleteObject(doc2);

                node = node->GetNext();
            }
        }
        
        return true;
    }
    return false;
}

/// Generate the makefile for the given project and configuration
bool wbDialogModule::GenerateMakefile(pmProject* currentProject, wbConfigDataDocument* doc, wxList& configs)
{
    // TODO: prompt if writing over existing file (at least if not a DB one)
    
    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
    {
        wxString msg;
        wxString templName(doc->GetTemplateName());
        msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
        wxMessageBox(msg, _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);        
    wxString filename = currentProject->GetFullPath(makefileName);
    
    // Find all the configurations in the same 'class' as this
    // (i.e. same compiler)
    if (!GetConfigurations(currentProject, configs, doc->GetTemplateName(), true /* only enabled configs */, filename, templ))
        return false;
    
    // If all configurations are disabled, don't generate.
    if (!templ->IsEnabled(configs))
        return false;
    
    if (templ->GenerateMakefile(currentProject, configs, filename))
    {
        wbDialogModuleClientData* clientData = GetProjectClientData(currentProject);
        if (clientData)
        {
            pmDocument* rootNode = clientData->GetSourcesRootNode();
            if (rootNode)
                AddSourceFile(currentProject, filename, rootNode, false /* don't display */, true);
            return true;
        }
    }
    return false;
}

/// Save project file if necessary (selected configuration is a project, not just a makefile)
bool wbDialogModule::SaveProjectFilesIfNecessary(pmProject* currentProject)
{
    if (currentProject)
    {
        wxList configs;
        if (!GetConfigurations(currentProject, configs, wxT("VC++ Project"), true /* only enabled */))
            return false;

        // Only generate if a config with a new makefile (so it's not part of the same set as
        // one already generated)
        wxArrayString makefiles;

        bool isDirty = false;

        wxObjectList::compatibility_iterator node;

        // If any VC++ Project config was dirty, then save all of them.
        for (node = configs.GetFirst(); node; node = node->GetNext())
        {
            wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
            if (doc->GetDirty())
            {
                isDirty = true;
                break;
            }
        }

        if (!isDirty)
            return true;

        for (node = configs.GetFirst(); node; node = node->GetNext())
        {
            wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
            wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
            if (templ)
            {
                wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);

                if (makefiles.Index(makefileName) == wxNOT_FOUND)
                {
                    makefiles.Add(makefileName);
                    SetMakefileDirty(currentProject, doc, false, true);

                    wxList dummy;
                    GenerateMakefile(currentProject, doc, dummy);                
                }
            }
        }
    }
    return true;
}

/// Build the project
bool wbDialogModule::BuildProject(bool cleanFirst)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(_("Build Project"));
            return false;
        }
        
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
        if (!templ)
        {
            wxString msg;
            wxString templName(doc->GetTemplateName());
            msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
            wxMessageBox(msg, _("Build Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Make sure the output window is shown
        bool showOutputWindowDuringBuild = true;
        pmGetProjectManager().GetConfigValue(wxT("General/ShowOutputWindowDuringBuild"), showOutputWindowDuringBuild);
        if (showOutputWindowDuringBuild)
            ShowOutputWindow(true, wbOutputWindowLog);
        
        wxString projectDir = currentProject->GetProjectFolder();
        wxString makeFileDir = templ->GetAbsoluteMakefilePath(currentProject, doc);
        wxString cwd = makeFileDir;
        wxSetWorkingDirectory(cwd);

        wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);        
        wxString filename = currentProject->GetFullPath(makefileName);

        if (!CheckCompilerPath(templ->GetDisplayName(), doc))
        {
            return false;
        }

        // Find all the configurations in the same 'class' as this
        // (i.e. same compiler)
        wxList configs;
        GetConfigurations(currentProject, configs, doc->GetTemplateName(), false, filename, templ);

        if (!templ->CheckBeforeBuild(currentProject, doc, configs))
            return false;

        // Save all files if necessary, regenerating code in the case of
        // wbDialogDocuments.
        SaveAllSourceFiles(currentProject);

#ifdef __WXMSW__
        {
            wbDialogModuleClientData* clientData = GetProjectClientData(currentProject);

            // Check config version matches actual wxWidgets version
            wbVersionChecker versionChecker(templ->GetVersionFilename(doc));

            if (versionChecker.Ok())
            {
                bool versionsMatched = true;
                if (!versionChecker.CheckVersion(templ, doc, clientData, versionsMatched))
                    return false;
            }
        }
#endif

        // Regenerate the makefile only after sources have been saved, so
        // dependencies will be accurate
        if (GetMakefileDirty(currentProject, doc))
        {
            // All configurations for this compiler will be made up-to-date
            SetMakefileDirty(currentProject, doc, false, true);
            GenerateMakefile();
        }

        wxArrayString oldEnvNames, oldEnvValues;
        templ->SetExtraEnvironmentVariables(configs, oldEnvNames, oldEnvValues);

        bool checkFramework = true;
        pmGetProjectManager().GetConfigValue(wxT("General/PromptToBuildFramework"), checkFramework);
        if (checkFramework)
        {
            wxString msg ;
            wxString diagnostics;
            bool frameworkBuilt = templ->CheckFrameworkBuilt(currentProject, doc, diagnostics);

            wxUnusedVar(frameworkBuilt);

            bool doBuildFramework = false;
            bool doCleanFramework = false;

#ifdef __WXMSW__
            // Check for inconsistent settings
            // Prompt for setting inconsistent settings if necessary
            bool savedSettings = false;
            if (!templ->CheckSettingsConsistent(currentProject, doc, savedSettings))
                return false;
            else
            {
                if (savedSettings)
                {
                    doBuildFramework = true;
                    doCleanFramework = true;
                    msg = _("setup.h was changed. Click Yes to build wxWidgets now, No to build the project anyway,\nand Cancel to not build anything.\n\nIf you choose Yes, you will need to build the project after the library has built.\n\nYou can switch off this prompt from the General Settings page.\n\nBuild wxWidgets?");
                }
            }
#endif
            
            // If it wasn't built at all, this message overrides the previous one.
            if (!templ->CheckFrameworkBuilt(currentProject, doc, diagnostics))
            {
                msg = _("wxWidgets does not appear to be built for this configuration.\n");
                if (!diagnostics.IsEmpty())
                {
                    msg += wxT("\n");
                    msg += diagnostics;
                    msg += wxT("\n\n");
                }
                msg += _("Click Yes to build wxWidgets first, No to build the project anyway,\nand Cancel to not build anything.\n\nYou can switch off this prompt from the General Settings page.\n\nBuild wxWidgets?");
                doBuildFramework = true;
            }

            if (doBuildFramework)
            {
                int ans = wxMessageBox(msg,
                    _("Build Project"), wxYES_NO|wxCANCEL|wxICON_QUESTION, wxTheApp->GetTopWindow());
                if (ans == wxCANCEL)
                    return false;
                else if (ans == wxYES)
                {
                    if (BuildFramework(true, doCleanFramework))
                    {
                        wbTask* task = new wbTask(wxT("Build project"), wbTASK_BUILD_PROJECT, currentProject);
                        wxGetApp().GetTasks().AddTask(task);
                        return true;
                    }
                    else
                        return false;
                }
            }
        }

        // Don't use the compiler path directly from the paths list: the template
        // may need to add e.g. /bin to it (and add other paths).
        //wxString compilerPath = templ->GetExpandedVariable(doc, wxT("Compiler bin path"), true);
        wxString binPath = templ->GetExpandedVariable(doc, wxT("PATH variable"), true);
        wxString oldPath;

        if (!binPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            binPath.Replace(wxT("$(PATH)"), oldPath);
            wxSetEnv(wxT("PATH"), binPath);
        }

        bool success = false;

        wxString cmd = templ->GetBuildCommand(currentProject, doc, cleanFirst);
        if (!cmd.IsEmpty())
        {
            wxGetApp().GetOutputWindow()->Clear();
            wxString confName = doc->GetName();

            wxString msg;
            msg.Printf(wxT("----------------------- Configuration: %s -----------------------"), (const wxChar*) confName);
            wxGetApp().GetOutputWindow()->AddLine(msg);
            if (!projectDir.IsEmpty())
            {
                msg.Printf(wxT("In directory: %s"), (const wxChar*) cwd);
                wxGetApp().GetOutputWindow()->AddLine(msg);
            }

            success = wxGetApp().Execute(cmd, wbID_BUILD_PROJECT, doc->GetName());
        }
        else
        {
            wxString msg;
            msg.Printf(_("Sorry, could not find the command for building using this configuration."));
            wxMessageBox(msg, _("Build Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            if (!oldPath.IsEmpty())
                wxSetEnv(wxT("PATH"), oldPath);
            success = false;
        }

        if (!oldPath.IsEmpty())
            wxSetEnv(wxT("PATH"), oldPath);
        templ->RestoreExtraEnvironmentVariables(oldEnvNames, oldEnvValues);

        return success;
    }
    return false;
}

/// Run the project
bool wbDialogModule::RunProject(bool buildFirst)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(_("Project build"));
            return false;
        }
        
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
        if (!templ)
        {
            wxString msg;
            wxString templName(doc->GetTemplateName());
            msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
            wxMessageBox(msg, _("Run Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        wxString projectDir = currentProject->GetProjectFolder();
        wxString workingDir = templ->GetExpandedVariable(doc, wxT("Working path"), true);
        if (!workingDir.IsEmpty())
            projectDir = workingDir;

        wxSetWorkingDirectory(projectDir);

        // Set the compiler path, since some system DLLs may be needed to
        // run the app (especially under MinGW)
        wxString binPath = templ->GetExpandedVariable(doc, wxT("PATH variable"), true);
        wxString oldPath;

        if (!binPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            binPath.Replace(wxT("$(PATH)"), oldPath);
            wxSetEnv(wxT("PATH"), binPath);
        }

        wxString cmd = templ->GetRunCommand(currentProject, doc);
        if (!cmd.IsEmpty())
        {
#if 0
            wxGetApp().GetOutputWindow()->Clear();
            bool success = wxGetApp().Execute(cmd);
            if (!success)
#else

            // TODO: may need to use a wxProcess, but not piped.
            // Or it may not be working with piped process because of
            // miscompilation (console mode?)
            long pid = wxExecute(cmd);

            if (!oldPath.IsEmpty())
                wxSetEnv(wxT("PATH"), oldPath);

            if (pid == 0)
#endif
            {
                wxString msg;
                msg.Printf(_("Sorry, could not run the command:\n%s"), (const wxChar*) cmd);
                wxMessageBox(msg, _("Run Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
            else
                return true;
        }
        else
        {
            if (!oldPath.IsEmpty())
                wxSetEnv(wxT("PATH"), oldPath);

            wxString msg;
            msg.Printf(_("Sorry, could not find the command for running the project using this configuration."));
            wxMessageBox(msg, _("Run Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }
    }

    return false;
}

/// Build and run the project
bool wbDialogModule::BuildAndRunProject()
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    
    if (BuildProject())
    {
        wbTask* task = new wbTask(wxT("Run project"), wbTASK_RUN_PROJECT, currentProject);
        wxGetApp().GetTasks().AddTask(task);
        return true;
    }
    else
        return false;
}

/// Build the project
bool wbDialogModule::DebugProject()
{
#if wbUSE_INTEGRATED_DEBUGGER
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(_("Debug Project"));
            return false;
        }
        
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
        if (!templ)
        {
            wxString msg;
            wxString templName(doc->GetTemplateName());
            msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
            wxMessageBox(msg, _("Debug Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Check it's a supported compiler
        wxString templName = templ->GetDisplayName();

        if (templName == wxT("VC++ Project"))
            return InvokeExternalDebugger(templ, doc);

        if (templName != wxT("MinGW") && templName != wxT("GCC") && templName != wxT("Cygwin"))
        {
            wxMessageBox(_("Sorry, only MinGW, GCC and Cygwin configurations support the internal debugger.\n\nPlease use the debugger supplied with your compiler."), _("Debug Project"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Make sure the output window is shown
        ShowOutputWindow(true, wbOutputWindowDebug);
        
        wxString projectDir = currentProject->GetProjectFolder();
        wxString workingDir = templ->GetExpandedVariable(doc, wxT("Working path"), true);
        wxString makeFileDir = templ->GetAbsoluteMakefilePath(currentProject, doc);
        if (workingDir.IsEmpty())
            workingDir = makeFileDir;
        wxSetWorkingDirectory(workingDir);

        if (!CheckCompilerPath(templ->GetDisplayName(), doc))
        {
            return false;
        }

        // Don't use the compiler path directly from the paths list: the template
        // may need to add e.g. /bin to it (and add other paths).
        wxString compilerPath = templ->GetExpandedVariable(doc, wxT("Compiler bin path"), true);
        wxString oldPath;

        if (!compilerPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            wxSetEnv(wxT("PATH"), compilerPath);
        }

        // TEST CODE
        wbDebuggerWindow* debugWindow = wxGetApp().GetOutputWindow()->GetDebuggerWindow();
        if (debugWindow->IsDebuggerRunning())
        {
            if (!debugWindow->KillDebugger())
            {
                wxMessageBox(_("Sorry, could not kill current debug process."), _("Debugger Problem"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
                return false;
            }
        }
        wxString programName = templ->GetExpandedVariable(doc, wxT("Executable name"), true) ;
        if (programName.IsEmpty())
            return false;

        wxGetApp().GetOutputWindow()->ShowDebugWindow();

        wxString outputPath = templ->GetExpandedVariable(doc, wxT("Output path"), true);
        wxString fullPath;
        if (wxIsAbsolutePath(outputPath))
            fullPath = outputPath;
        else
            fullPath = makeFileDir + wxFILE_SEP_PATH + outputPath;

        // TODO: put command to invoke debugger in template
#ifdef __WXMAC__
        fullPath = fullPath + wxFILE_SEP_PATH + programName + wxT(".app/Contents/MacOS/") + programName ;
#else
        fullPath = fullPath + wxFILE_SEP_PATH + programName ;
#endif

#ifdef __WXMSW__
        FileUtilities::StripExtension(fullPath);
        fullPath += wxT(".exe");
#endif
        if (!wxFileExists(fullPath))
        {
            wxString msg;
            msg.Printf(_("Sorry, the compiled executable was not found.\n\n%s"), (const wxChar*) fullPath);
            wxMessageBox(msg, _("Debug Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Find source paths
        wxArrayString sourcePaths;
        sourcePaths.Add(projectDir);

        // Not sure that this is necessary, and anyway, some setting still contain
        // e.g. $(WXWIN)
#if 0
        wbSplitPaths(templ->GetExpandedVariable(doc, wxT("Include path"), true), wxT(";, "), sourcePaths);
        wbSplitPaths(templ->GetExpandedVariable(doc, wxT("Compiler include path"), true), wxT(";, "), sourcePaths);

        wxString frameworkSource = templ->GetExpandedVariable(doc, wxT("wxWidgets location"), true);
        sourcePaths.Add(frameworkSource + wxT("/src/common"));
        sourcePaths.Add(frameworkSource + wxT("/src/unix"));
        sourcePaths.Add(frameworkSource + wxT("/src/generic"));
        sourcePaths.Add(frameworkSource + wxT("/src/html"));
        sourcePaths.Add(frameworkSource + wxT("/src/xrc"));
#ifdef __WXMSW__
        sourcePaths.Add(frameworkSource + wxT("/src/msw"));
#elif defined(__WXGTK__)
        sourcePaths.Add(frameworkSource + wxT("/src/gtk"));
#elif defined(__WXMAC__)
        sourcePaths.Add(frameworkSource + wxT("/src/mac/carbon"));
#endif
#endif

        return debugWindow->StartDebugger(fullPath, sourcePaths);
    }
    return false;
#else
    return false;
#endif
}

/// Invoke external debugger
bool wbDialogModule::InvokeExternalDebugger(wbConfigDataTemplate* templ, wbConfigDataDocument* doc)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        // Make sure the output window is shown
        bool showOutputWindowDuringBuild = true;
        pmGetProjectManager().GetConfigValue(wxT("General/ShowOutputWindowDuringBuild"), showOutputWindowDuringBuild);
        if (showOutputWindowDuringBuild)
            ShowOutputWindow(true, wbOutputWindowLog);
        
        wxString projectDir = currentProject->GetProjectFolder();
        wxString makeFileDir = templ->GetAbsoluteMakefilePath(currentProject, doc);
        wxSetWorkingDirectory(makeFileDir);
        
        if (!CheckCompilerPath(templ->GetDisplayName(), doc))
        {
            return false;
        }
        
        wxList configs;
        wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);        
        wxString filename = currentProject->GetFullPath(makefileName);
        GetConfigurations(currentProject, configs, doc->GetTemplateName(), false, filename, templ);

        wxArrayString oldEnvNames, oldEnvValues;
        templ->SetExtraEnvironmentVariables(configs, oldEnvNames, oldEnvValues);

        wxString binPath = templ->GetExpandedVariable(doc, wxT("PATH variable"), true);
        wxString oldPath;
        
        if (!binPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            binPath.Replace(wxT("$(PATH)"), oldPath);
            wxSetEnv(wxT("PATH"), binPath);
        }

        bool success = false;
        
        wxString cmd = templ->GetDebugCommand(currentProject, doc);
        if (!cmd.IsEmpty())
        {
            wxGetApp().GetOutputWindow()->Clear();
            wxString confName = doc->GetName();
            
            wxString msg;
            msg.Printf(wxT("----------------------- Configuration: %s -----------------------"), (const wxChar*) confName);
            wxGetApp().GetOutputWindow()->AddLine(msg);
            if (!projectDir.IsEmpty())
            {
                msg.Printf(wxT("In directory: %s"), (const wxChar*) projectDir);
                wxGetApp().GetOutputWindow()->AddLine(msg);
            }

            // Needs to be asynchronous
            if (true)
            {
                wxExecute(cmd, wxEXEC_ASYNC);
                wxGetApp().GetOutputWindow()->AddLine(wxT("Done."));
                success = true;
            }
            else
            {            
                success = wxGetApp().Execute(cmd, wbID_DEBUG_PROJECT, doc->GetName());
            }
        }
        else
        {
            wxString msg;
            msg.Printf(_("Sorry, could not find the command for debugging using this configuration."));
            wxMessageBox(msg, _("Debug Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            success = false;
        }
        
        if (!oldPath.IsEmpty())
            wxSetEnv(wxT("PATH"), oldPath);
        templ->RestoreExtraEnvironmentVariables(oldEnvNames, oldEnvValues);

        return success;
    }
    else
        return false;
}

/// Clean the project
bool wbDialogModule::CleanProject()
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(_("Clean Project"));
            return false;
        }
        
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
        if (!templ)
        {
            wxString msg;
            wxString templName(doc->GetTemplateName());
            msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
            wxMessageBox(msg, _("Clean Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Make sure the output window is shown
        bool showOutputWindowDuringBuild = true;
        pmGetProjectManager().GetConfigValue(wxT("General/ShowOutputWindowDuringBuild"), showOutputWindowDuringBuild);
        if (showOutputWindowDuringBuild)
            ShowOutputWindow(true, wbOutputWindowLog);
        
        wxString projectDir = currentProject->GetProjectFolder();
        wxString makeFileDir = templ->GetAbsoluteMakefilePath(currentProject, doc);
        wxSetWorkingDirectory(makeFileDir);

        wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);        
        wxString filename = currentProject->GetFullPath(makefileName);

        if (!CheckCompilerPath(templ->GetDisplayName(), doc))
        {
            return false;
        }

        wxList configs;
        GetConfigurations(currentProject, configs, doc->GetTemplateName(), false, filename, templ);

        if (!templ->CheckBeforeBuild(currentProject, doc, configs))
            return false;

        if (GetMakefileDirty(currentProject, doc))
        {
            // All configurations for this compiler will be made up-to-date
            SetMakefileDirty(currentProject, doc, false, true);
            GenerateMakefile();
        }

        wxArrayString oldEnvNames, oldEnvValues;
        templ->SetExtraEnvironmentVariables(configs, oldEnvNames, oldEnvValues);

        wxString binPath = templ->GetExpandedVariable(doc, wxT("PATH variable"), true);
        wxString oldPath;

        if (!binPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            binPath.Replace(wxT("$(PATH)"), oldPath);
            wxSetEnv(wxT("PATH"), binPath);
        }

        bool success = false;

        wxString cmd = templ->GetCleanCommand(currentProject, doc);
        if (!cmd.IsEmpty())
        {
            wxGetApp().GetOutputWindow()->Clear();
            wxString confName = doc->GetName();

            wxString msg;
            msg.Printf(wxT("----------------------- Configuration: %s -----------------------"), (const wxChar*) confName);
            wxGetApp().GetOutputWindow()->AddLine(msg);
            if (!projectDir.IsEmpty())
            {
                msg.Printf(wxT("In directory: %s"), (const wxChar*) projectDir);
                wxGetApp().GetOutputWindow()->AddLine(msg);
            }

            success = wxGetApp().Execute(cmd, wbID_CLEAN_PROJECT, doc->GetName());
        }
        else
        {
            wxString msg;
            msg.Printf(_("Sorry, could not find the command for cleaning using this configuration."));
            wxMessageBox(msg, _("Clean Project"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            success = false;
        }
        if (!oldPath.IsEmpty())
            wxSetEnv(wxT("PATH"), oldPath);
        templ->RestoreExtraEnvironmentVariables(oldEnvNames, oldEnvValues);
        return success;
    }
    return false;
}

/// Build the framework
bool wbDialogModule::BuildFramework(bool doBuild, bool doClean)
{
    int buildCmd = wbID_BUILD_FRAMEWORK;

    wxASSERT (doBuild || doClean);

    wxString buildMsg;
    if (doBuild && doClean)
    {
        buildMsg = _("Build and Clean wxWidgets");
        buildCmd = wbID_BUILD_FRAMEWORK;
    }
    else if (doBuild)
    {
        buildMsg = _("Build wxWidgets");
        buildCmd = wbID_BUILD_FRAMEWORK;
    }
    else if (doClean)
    {
        buildMsg = _("Clean wxWidgets");
        buildCmd = wbID_BUILD_FRAMEWORK;
    }
    else
    {
        buildMsg = _("Build wxWidgets");
        buildCmd = wbID_BUILD_FRAMEWORK;
    }

    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wbConfigDataDocument* doc = GetSelectedConfiguration();
        if (!doc)
        {
            wbNoConfigurationWarning(buildMsg);
            return false;
        }
        
        wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
        if (!templ)
        {
            wxString msg;
            wxString templName(doc->GetTemplateName());
            msg.Printf(_("Sorry, could not find template for %s."), (const wxChar*) templName);
            wxMessageBox(msg, buildMsg, wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        // Make sure the output window is shown
        bool showOutputWindowDuringBuild = true;
        pmGetProjectManager().GetConfigValue(wxT("General/ShowOutputWindowDuringBuild"), showOutputWindowDuringBuild);
        if (showOutputWindowDuringBuild)
            ShowOutputWindow(true, wbOutputWindowLog);
        
        if (!CheckCompilerPath(templ->GetDisplayName(), doc))
        {
            return false;
        }

        wxList configs;
        GetConfigurations(currentProject, configs, doc->GetTemplateName());

        if (!templ->CheckBeforeBuild(currentProject, doc, configs))
            return false;

#ifdef __WXMSW__
        if (doBuild)
        {
            // Prompt for setting inconsistent settings if necessary
            bool savedSettings = false;
            if (!templ->CheckSettingsConsistent(currentProject, doc, savedSettings))
                return false;
        }
#endif

        if (doClean)
        {
            wxString configName = doc->GetName();
            configName.Printf(_("Are you sure you want to clean wxWidgets for configuration %s?"), (const wxChar*) configName);
            if (wxCANCEL == wxMessageBox(configName, _("Clean wxWidgets"), wxOK|wxCANCEL|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                return false;
        }

        if (GetMakefileDirty(currentProject, doc))
        {
            // All configurations for this compiler will be made up-to-date
            SetMakefileDirty(currentProject, doc, false, true);
            GenerateMakefile();
        }

        // Problem: if we're deleting this very directory, we get an error.
        // So maybe we need to suppress the error in the command.
        // The command could remove everything _except_ the directory.
        // But must check very carefully that the path isn't empty, or could
        // delete lots of top-level files...
        wxString buildPath = templ->GetExpandedVariable(doc, wxT("wxWidgets build path"), true);

        // Also do environment substitutions
        buildPath = wxExpandEnvVars(buildPath);

        if (!buildPath.IsEmpty() && !wxDirExists(buildPath))
            wxMkdir(buildPath);

        wxSetWorkingDirectory(buildPath);

        wxString compilerPath = templ->GetExpandedVariable(doc, wxT("Compiler bin path"), true);
#ifdef __WXMSW__
        compilerPath.Replace(wxT(","), wxT(";"));
#else
        compilerPath.Replace(wxT(","), wxT(":"));
#endif

        wxString oldPath;

        if (!compilerPath.IsEmpty())
        {
            oldPath = wxGetenv(wxT("PATH"));
            wxSetEnv(wxT("PATH"), compilerPath);
        }

        wxArrayString oldEnvNames, oldEnvValues;
        templ->SetExtraEnvironmentVariables(configs, oldEnvNames, oldEnvValues);

        /// This needs to be set for some compilers, particularly for wxWidgets 2.4.
        wxString frameworkRoot = templ->GetExpandedVariable(doc, wxT("wxWidgets location"), true);
        if (!frameworkRoot.IsEmpty() && wxDirExists(frameworkRoot))
            wxSetEnv(wxT("WXWIN"), frameworkRoot);

        wxString includeDir = templ->GetExpandedVariable(doc, wxT("Compiler include path"), true);
        includeDir.Replace(wxT(","), wxT(";"));
        if (!includeDir.IsEmpty())
            wxSetEnv(wxT("INCLUDE"), includeDir);

        bool success = false;

        wxString cmd = templ->GetBuildFrameworkCommand(currentProject, doc, doBuild, doClean);
        if (!cmd.IsEmpty())
        {
#ifdef __WXMSW__
            // On MSW, get the setup file under the lib directory and delete it if it
            // exists. Otherwise changes in the main setup.h will not be reflected
            // in a new build.
            if (doClean)
            {
                wxString setupH = templ->GetSetupFilename(doc, true);
                if (!setupH.IsEmpty() && wxFileExists(setupH))
                    wxRemoveFile(setupH);
            }
#endif

            wxGetApp().GetOutputWindow()->Clear();
            wxString confName = doc->GetName();

            wxString msg;
            msg.Printf(wxT("----------------------- Configuration: %s -----------------------"), (const wxChar*) confName);
            wxGetApp().GetOutputWindow()->AddLine(msg);
            if (!buildPath.IsEmpty())
            {
                msg.Printf(wxT("In directory: %s"), (const wxChar*) buildPath);
                wxGetApp().GetOutputWindow()->AddLine(msg);
            }

            success = wxGetApp().Execute(cmd, buildCmd, doc->GetName());
        }
        else
        {
            wxString msg;
            msg.Printf(_("Sorry, could not find the command for building using this configuration."));
            wxMessageBox(msg, buildMsg, wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            success = false;
        }
        if (!oldPath.IsEmpty())
            wxSetEnv(wxT("PATH"), oldPath);
        templ->RestoreExtraEnvironmentVariables(oldEnvNames, oldEnvValues);
        return success;
    }
    return false;
}

/// Stop the current process
bool wbDialogModule::StopProcess()
{
    if (wxGetApp().IsProcessRunning())
        return wxGetApp().KillCurrentProcess();
    else
        return true;
}

void wbDialogModule::OnGenerateMakefile(wxCommandEvent& event)
{
    GenerateMakefile();
}

void wbDialogModule::OnUpdateGenerateMakefile(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL);
}

void wbDialogModule::OnBuildProject(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        if (!CheckForProjectProblems(currentProject))
            return;
        
        BuildProject();
    }
}

void wbDialogModule::OnUpdateBuildProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnRebuildProject(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        if (!CheckForProjectProblems(currentProject))
            return;
        
        BuildProject(true);
    }
}

void wbDialogModule::OnUpdateRebuildProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnRunProject(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        if (!CheckForProjectProblems(currentProject))
            return;
        
        RunProject();
    }
}

void wbDialogModule::OnUpdateRunProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnBuildAndRunProject(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        if (!CheckForProjectProblems(currentProject))
            return;
        
        BuildAndRunProject();
    }
}

void wbDialogModule::OnUpdateBuildAndRunProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}


void wbDialogModule::OnCleanProject(wxCommandEvent& event)
{
    CleanProject();
}

void wbDialogModule::OnUpdateCleanProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnBuildFramework(wxCommandEvent& event)
{
    BuildFramework(true, false);
}

void wbDialogModule::OnUpdateBuildFramework(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnCleanFramework(wxCommandEvent& event)
{
    BuildFramework(false, true);
}

void wbDialogModule::OnUpdateCleanFramework(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && !wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnDebugProject(wxCommandEvent& event)
{
    DebugProject();
}

void wbDialogModule::OnUpdateDebugProject(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();

    // TODO: further criteria
    event.Enable(currentProject != NULL);
}

void wbDialogModule::OnStopProcess(wxCommandEvent& event)
{
    StopProcess();
}

void wbDialogModule::OnUpdateStopProcess(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && wxGetApp().IsProcessRunning());
}

void wbDialogModule::OnShowSourceFile(wxCommandEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        if (wxGetApp().GetOutputWindow()->IsShown())
        {
            wxString config = wxGetApp().GetBuildConfiguration();

            // TODO: check p is valid
            pmProject *p = wxGetApp().GetBuildProject();

            if (!config.IsEmpty() && p && p == currentProject)
            {
                wxString line = wxGetApp().GetOutputWindow()->GetLineAtCaret();
                if (!line.IsEmpty())
                {
                    GotoSourceLine(line, p, config);
                }
            }
        }
    }

}

void wbDialogModule::OnUpdateShowSourceFile(wxUpdateUIEvent& event)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    event.Enable(currentProject != NULL && wxGetApp().GetBuildCommand() != 0 &&
                 pmGetProjectManager().GetOutputWindow()->IsShown());
}

/// Count errors and warnings
bool wbDialogModule::CountErrorsAndWarnings(const wxArrayString& lines, int& errors, int& warnings, pmProject* project, const wxString& buildConfig)
{
    wbConfigDataDocument* doc = wxDynamicCast(FindConfiguration(project, buildConfig), wbConfigDataDocument);
    if (!doc)
        return false;

    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
        return false;

    errors = 0;
    warnings = 0;

    size_t i;
    for (i = 0; i < lines.GetCount(); i++)
    {
        bool trueError = true;
        if (templ->RecogniseWarning(lines[i], trueError) && trueError)
            warnings ++;
        else if (templ->RecogniseError(lines[i], trueError) && trueError)
            errors ++;
    }

    return true;
}

/// Go to the source line indicated by the current error/warning
bool wbDialogModule::GotoSourceLine(const wxString& line, pmProject* project, const wxString& buildConfig)
{
    wbConfigDataDocument* doc = wxDynamicCast(FindConfiguration(project, buildConfig), wbConfigDataDocument);
    if (!doc)
        return false;

    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
        return false;

    int lineNo, column;
    wxString sourceFile;
    if (templ->ParseCompilerOutput(line, sourceFile, lineNo, column))
    {
        return ShowSourceFile(project, sourceFile, lineNo, column);
    }
    return false;
}

/// Finds all C++ files to include in project
bool wbDialogModule::GetCPPFiles(pmProject* project, wxList& cppDocuments, pmDocument* doc)
{
    if (!doc)
    {
        doc = project->GetProjectRootNode();
    }
        
    if (doc->IsKindOf(CLASSINFO(wbDialogDocument)))
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
        if (!cppDocuments.Find(doc) && dialogDoc->GetProxy() && !dialogDoc->GetProxy()->GetPropertyString(wxT("Implementation filename")).IsEmpty())
            cppDocuments.Append(doc);
    }
#if wbUSE_SOURCEEDITOR
    else if (doc->IsKindOf(CLASSINFO(wbSourceEditorDocument)))
    {
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        wxString filename = sourceDoc->GetFilename();
        wxString path, file, ext;
        wxFileName::SplitPath(filename, &path, &file, &ext);
        ext.MakeLower();
        ext = wxT("|") + ext + wxT("|");
        wxString matches(wxT("|cpp|cxx|c|"));

        if (!cppDocuments.Find(doc) && matches.Find(ext) != wxNOT_FOUND)
        {
            bool found = false;

            // Make sure this filename isn't already used
            wxObjectList::compatibility_iterator node = cppDocuments.GetFirst();
            while (node && !found)
            {
                wbDialogDocument* dialogDoc = wxDynamicCast(node->GetData(), wbDialogDocument);
                if (dialogDoc && dialogDoc->GetProxy())
                {
                    wxString headerFilename = dialogDoc->GetProxy()->GetHeaderFilename(true);
                    wxString sourceFilename = dialogDoc->GetProxy()->GetImplementationFilename(true);

                    if (headerFilename == filename || sourceFilename == filename)
                        found = true;
                }
                node = node->GetNext();
            }
            if (!found)
                cppDocuments.Append(doc);
        }
    }
#endif

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetCPPFiles(project, cppDocuments, child);
        node = node->GetNext();
    }
    return true;
}

/// Finds all C++ header files to include in project
bool wbDialogModule::GetHeaderFiles(pmProject* project, wxList& headerDocuments, pmDocument* doc)
{
    if (!doc)
    {
        doc = project->GetProjectRootNode();
    }

    if (doc->IsKindOf(CLASSINFO(wbDialogDocument)))
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
        if (dialogDoc->GetProxy() && !dialogDoc->GetProxy()->GetPropertyString(wxT("Header filename")).IsEmpty())
            headerDocuments.Append(doc);
    }
#if wbUSE_SOURCEEDITOR
    else if (doc->IsKindOf(CLASSINFO(wbSourceEditorDocument)))
    {
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        wxString filename = sourceDoc->GetFilename();
        wxString path, file, ext;
        wxFileName::SplitPath(filename, &path, &file, &ext);
        ext.MakeLower();
        ext = wxT("|") + ext + wxT("|");
        wxString matches(wxT("|h|hxx|hpp|"));
        if (matches.Find(ext) != wxNOT_FOUND)
            headerDocuments.Append(doc);
    }
#endif

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetHeaderFiles(project, headerDocuments, child);
        node = node->GetNext();
    }
    return true;
}

/// Gets the files that don't have a corresponding document object, such
/// as the resources file
bool wbDialogModule::GetExtraSourceFiles(pmProject* project, wxArrayString& sourceFiles, bool fullPath)
{
    wxString resourceFilenameAbsolute = GetResourceImplementationFilename(true);
    wxString resourceFilenameRelative = GetResourceImplementationFilename(false);
    if (!resourceFilenameRelative.IsEmpty() && wxFileExists(resourceFilenameAbsolute))
    {
        wxString f;
        if (fullPath)
            f = resourceFilenameAbsolute;
        else
            f = resourceFilenameRelative;
        if (sourceFiles.Index(f) == wxNOT_FOUND)
            sourceFiles.Add(f);
    }
    return true;
}

/// Show the given source file
bool wbDialogModule::ShowSourceFile(wbDialogDocument* doc, const wxString& filename, int lineNo, int col)
{
    wbDialogDocument* topLevelDoc = doc->GetTopLevelDialogDocument();

    wxString cppFilename = doc->GetProxy()->GetPropertyString(wxT("Implementation filename"));
    wxString hFilename = doc->GetProxy()->GetPropertyString(wxT("Header filename"));
    
    if (wxFileNameFromPath(cppFilename) == filename)
    {
        if (topLevelDoc != doc)
            pmGetProjectManager().ShowDocument(topLevelDoc, true, doc);
        else
            pmGetProjectManager().ShowDocument(doc, true, NULL);
#if 0
        // DisplayDocument doesn't correctly show the child - DisplayDocument might need
        // to call view->DisplayChildDocument, but then remove from ShowDocument
        if (topLevelDoc != doc)
            pmGetProjectManager().DisplayDocument(topLevelDoc, true, doc);
        else
            pmGetProjectManager().DisplayDocument(doc, true);
#endif
        if (topLevelDoc->GetView())
        {
            wbDialogView* v = (wbDialogView*) topLevelDoc->GetView();
            
            // Start from zero
            lineNo --;
            v->ShowSourceFile(true, lineNo);
        }
        
        return true;
    }
    else if (wxFileNameFromPath(hFilename) == filename)
    {
        if (topLevelDoc != doc)
            pmGetProjectManager().DisplayDocument(topLevelDoc, true, doc);
        else
            pmGetProjectManager().DisplayDocument(doc, true);

        if (topLevelDoc->GetView())
        {
            wbDialogView* v = (wbDialogView*) topLevelDoc->GetView();
            
            // Start from zero
            lineNo --;
            v->ShowSourceFile(false, lineNo);
        }
        
        return true;
    }
    return false;
}

/// Show the given source file
bool wbDialogModule::ShowSourceFile(pmProject* project, const wxString& sourceFile, int lineNo, int col)
{
    // For now, assume in project, rather than in an external file. Also assume
    // filename is unique.

    wxString filename = wxFileNameFromPath(sourceFile);

    wxList files;
    GetCPPFiles(project, files);    

    wxObjectList::compatibility_iterator node = files.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
        if (dialogDoc)
        {
            if (ShowSourceFile(dialogDoc, filename, lineNo, col))
                return true;
        }

#if wbUSE_SOURCEEDITOR
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        if (sourceDoc)
        {
            if (wxFileNameFromPath(sourceDoc->GetFilename()) == filename)
            {
                pmGetProjectManager().DisplayDocument(sourceDoc, true);

                if (sourceDoc->GetView())
                {
                    wbSourceEditorView* sourceView = (wbSourceEditorView*) sourceDoc->GetView();
                    wbCodeEditorCtrl* textCtrl = sourceView->GetCodeWindow()->GetCodeCtrl();

                    // Line numbers start from zero in wxSTC
                    lineNo --;

                    if (lineNo >= 0)
                    {                    
                        textCtrl->GotoLine(lineNo);
                        
                        // Now adjust so that the line in question
                        // is the line at the top of the window.
                        int firstVisibleLine = textCtrl->GetFirstVisibleLine();
                        if (firstVisibleLine < lineNo)
                        {
                            textCtrl->LineScroll(0, lineNo - firstVisibleLine);
                        }
                    }
                    textCtrl->SetFocus();
                    textCtrl->SetSelection(textCtrl->PositionFromLine(lineNo), textCtrl->GetLineEndPosition(lineNo));
                    
                    return true;
                }
            }
        }
#endif

        node = node->GetNext();
    }

    // Try resources etc, but last, in case they have been added to
    // the Sources folder.

    wxArrayString extraSourceFiles;
    GetExtraSourceFiles(project, extraSourceFiles, false);
    size_t i;
    for (i = 0; i < extraSourceFiles.GetCount(); i++)
    {
        if (filename == extraSourceFiles[i])
        {
            // TODO: Hmm, do what: show in external editor?
            return true;
        }
    }

    return false;
}

/// Save this document and its children
bool wbDialogModule::SaveDocumentSourceFiles(pmDocument* doc)
{
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy() && dialogDoc->GetProxy()->IsIndependent())
        dialogDoc->Save();

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = wxDynamicCast(node->GetData(), pmDocument);
        SaveDocumentSourceFiles(childDoc);
        node = node->GetNext();
    }
    return true;
}

/// Save all unsaved files in the project
bool wbDialogModule::SaveAllSourceFiles(pmProject* project)
{
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        pmDocument* d = view->GetDocument();
        if (d->GetProject() == project)
        {
            wbDialogDocument* doc = wxDynamicCast(d, wbDialogDocument);
            if (doc)
                SaveDocumentSourceFiles(doc);
            
#if wbUSE_SOURCEEDITOR
            wbSourceEditorDocument* sourceDoc = wxDynamicCast(d, wbSourceEditorDocument);
            if (sourceDoc && sourceDoc->IsModified())
                sourceDoc->Save();
#endif
        }
        node = node->GetNext();
    }

    // Export XRC if necessary
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
    {
        wxString fullPath = clientData->m_xrcFilename;
        if (!fullPath.IsEmpty())
            ExportXRC(project, false);
    }

    // Rebuild zip file if necessary
    CreateZipResourceArchive(project);
    
    // Create a C++ file from the XRC files, if necessary
    CreateCPPFileContainingXRC(project);

    return true;
}

#endif


/// Instantiate a template and return the result
wxString wbDialogModule::InstantiateTemplate(int templateType, wbProxy* proxy, pmProject* project, const wxString& body)
{
    wxString sourceFilename, headerFilename, symbolsFilename;
    if (proxy)
    {
        headerFilename = wxFileNameFromPath(proxy->GetHeaderFilename());
        sourceFilename = wxFileNameFromPath(proxy->GetImplementationFilename());
        symbolsFilename = wxFileNameFromPath(proxy->GetSymbolFilename());
    }
    return InstantiateTemplate(templateType, headerFilename, sourceFilename, symbolsFilename, project, body);
}

/// Generate suitable additional comment when not registered
wxString wbDialogModule::GenerateIntrusiveCodeComment(int type)
{
    wxString str;
    if (wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().GetRegistrationLevel() >= wbREGISTRATION_STANDARD)
        return str;

    wxString whichEdition;
    if (!wxGetApp().GetShareware().IsRegistered())
        whichEdition = wxT(" (unregistered)");
    else if (wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL)
        whichEdition = wxT(" (Personal Edition)");

    wxString date(wxDateTime::Now().Format());
    date.Replace(wxT("  "), wxT(" "));
    if (type == wbDIALOGBLOCKS_COMMENT_HEADER)
    {
        str << wxT("// Generated by DialogBlocks") << whichEdition << wxT(", ") << date << wxT("\n\n");
    }
    else
    {
        str << wxT("\t// Generated by DialogBlocks, ") << date << whichEdition << wxT("\n\n");
    }
    return str;
}

/// Instantiate a template and return the result
wxString wbDialogModule::InstantiateTemplate(int templateType, const wxString& headerFilename, const wxString& sourceFilename,
                                             const wxString& symbolsFilename, pmProject* project, const wxString& body)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
    {
        wxString templ;

        if (templateType == wbTEMPLATE_CPP_HEADER_COMMENT)
            templ = clientData->m_cppHeaderComment;
        else if (templateType == wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT)
            templ = clientData->m_cppImplementationComment;
        else if (templateType == wbTEMPLATE_CPP_SYMBOLS_FILE_COMMENT)
            templ = clientData->m_cppSymbolsFileComment;
        else if (templateType == wbTEMPLATE_CPP_HEADER_PREAMBLE)
            templ = clientData->m_cppHeaderPreamble;
        else if (templateType == wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE)
            templ = clientData->m_cppImplementationPreamble;
        else if (templateType == wbTEMPLATE_CPP_FUNCTION_DECLARATION_COMMENT)
            templ = clientData->m_cppFunctionDeclarationComment;
        else if (templateType == wbTEMPLATE_CPP_FUNCTION_IMPLEMENTATION_COMMENT)
            templ = clientData->m_cppFunctionImplementationComment;

        templ.Replace(wxT("%COPYRIGHT%"), clientData->m_copyright);

        templ.Replace(wxT("%HEADER-FILENAME%"), headerFilename);
        templ.Replace(wxT("%SOURCE-FILENAME%"), sourceFilename);
        templ.Replace(wxT("%SYMBOLS-FILENAME%"), symbolsFilename);

        wxString date = wxDateTime::Now().Format();
        templ.Replace(wxT("%DATE%"), date);

        templ.Replace(wxT("%AUTHOR%"), clientData->m_userName);
        templ.Replace(wxT("%BODY%"), body);

        // wbReplaceTabs(templ, this);
        return templ;
    }
    return wxEmptyString;
}

wbDialogModuleClientData::wbDialogModuleClientData()
{
    m_rootDialogsDocument = NULL;
    m_rootBitmapsDocument = NULL;
#if wbUSE_SOURCEEDITOR
    m_rootSourcesDocument = NULL;
#endif
#if wbUSE_RESOURCES_FOLDER
    m_rootResourcesDocument = NULL;
#endif

//    m_fileFormat = wxT("xml");
    // m_convertImagesToXPM = false;
    m_imageMode = wbIMAGE_MODE_LOAD_IMAGE_AT_RUNTIME;
    m_inlineImages = false;
    m_generateCPPForXRC = false;
    m_workingMode = wbWORKING_MODE_CPP;
    m_useHelpForTooltips = true;
    m_translateStrings = true;
    m_makeUnicodeStrings = true;
    m_useDialogUnits = false;
    m_extractStrings = false;
    m_useTwoStepConstruction = false;
    m_useEnums = false;
    m_sizerPixelCompatibility = false;
    m_generateForXRCEd = false;
    m_generateVirtualEventHandlers = false;
    m_platform = wxT("<All platforms>");
    m_targetVersion = wbDEFAULT_WX_VERSION_SETTINGS;
    m_appKind = wbStandardAppKind;

    m_cppHeaderComment = wxT("/////////////////////////////////////////////////////////////////////////////\n\
// Name:        %HEADER-FILENAME%\n\
// Purpose:     \n\
// Author:      %AUTHOR%\n\
// Modified by: \n\
// Created:     %DATE%\n\
// RCS-ID:      \n\
// Copyright:   %COPYRIGHT%\n\
// Licence:     \n\
/////////////////////////////////////////////////////////////////////////////\n\n");

    m_cppImplementationComment = wxT("/////////////////////////////////////////////////////////////////////////////\n\
// Name:        %SOURCE-FILENAME%\n\
// Purpose:     \n\
// Author:      %AUTHOR%\n\
// Modified by: \n\
// Created:     %DATE%\n\
// RCS-ID:      \n\
// Copyright:   %COPYRIGHT%\n\
// Licence:     \n\
/////////////////////////////////////////////////////////////////////////////\n\n");

    m_cppSymbolsFileComment = wxT("/////////////////////////////////////////////////////////////////////////////\n\
// Name:        %SYMBOLS-FILENAME%\n\
// Purpose:     Symbols file\n\
// Author:      %AUTHOR%\n\
// Modified by: \n\
// Created:     %DATE%\n\
// RCS-ID:      \n\
// Copyright:   %COPYRIGHT%\n\
// Licence:     \n\
/////////////////////////////////////////////////////////////////////////////\n\n");

    m_cppFunctionDeclarationComment = wxT("\t/// %BODY%\n");
    m_cppFunctionImplementationComment = wxT("\n/*\n * %BODY%\n */\n\n");

#if 0
    m_cppHeaderPreamble = wxT("#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)\n\
#pragma interface \"%HEADER-FILENAME%\"\n\
#endif\n\n");

    m_cppImplementationPreamble = wxT("#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)\n\
#pragma implementation \"%HEADER-FILENAME%\"\n\
#endif\n\n\
// For compilers that support precompilation, includes \"wx/wx.h\".\n\
#include \"wx/wxprec.h\"\n\n\
#ifdef __BORLANDC__\n\
#pragma hdrstop\n\
#endif\n\n\
#ifndef WX_PRECOMP\n\
#include \"wx/wx.h\"\n\
#endif\n\n");

#endif

    m_cppHeaderPreamble = wxT("");

    m_cppImplementationPreamble = wxT("// For compilers that support precompilation, includes \"wx/wx.h\".\n\
#include \"wx/wxprec.h\"\n\n\
#ifdef __BORLANDC__\n\
#pragma hdrstop\n\
#endif\n\n\
#ifndef WX_PRECOMP\n\
#include \"wx/wx.h\"\n\
#endif\n\n");


    m_resourceHeader = wxT("app_resources.h");
    m_resourceImplementation = wxT("app_resources.cpp");
    m_resourceClassName = wxT("AppResources");

    // Application class
    m_generateAppClass = false;
    m_appClassName = wxT("Application");
    m_appClassHeader = wxT("app.h");
    m_appClassImplementation = wxT("app.cpp");

    // Source and project encodings
    m_sourceEncoding = wxT("iso-8859-1");
#if wxUSE_UNICODE
    m_projectEncoding = wxT("utf-8");
    m_xrcEncoding = wxT("utf-8");
#else
    m_projectEncoding = wxT("iso-8859-1");
    m_xrcEncoding = wxT("iso-8859-1");
#endif

    // Text file type
    m_textFileType = (int) wbTextFileType_Native;

    // Whether to use tabs
    m_useTabs = false;

    // Spaces per indent
    m_indentSize = 4;

    // The whitespace right after the function return type
    m_whiteSpaceAfterReturnType = wxT(" ");

    // Archive for zip resources 
    m_resourceArchive = wxEmptyString;
    m_useResourceArchive = false;

    // Filename for generated C++ file of XRC resources
    m_useResourceCPP = false;

    // Currently not user-adjustable, but we'll assume
    // we always do archive XRC and image files
    m_archiveXrcFiles = true;
    m_archiveImageFiles = true;
    m_archiveAllImageFiles = false;
    m_xrcRetainRelativePaths = true;
    m_xrcGenerateIdTags = false;
    m_xrcUseNameProperty = false;
    m_alwaysGenerateXRC = true;
    m_useIdNameForName = false;

    m_autoSaving = false;

}

// This function needs to generate the template if not found.
// For the CPP, it only needs to generate the template; the functions
// will be added by each individual resource. Need to make sure that
// multiple resources contributing to the same file don't overwrite
// each other.
// Hm. But where do all XPMs get inserted, for example? Does this
// traverse all resources in the project?
wxString wbDialogModule::GenerateResourceCPP(wbProxy* proxy)
{
    pmProject* project = proxy->GetDocument()->GetProject();

    wbProxy::sm_extractedStringNames.Clear();
    wbProxy::sm_extractedStringValues.Clear();
    wbProxy::sm_extractedStringSymbolCount = 0;

    // bool convertToXPM = true;
    bool inlineImages = false;
    int imageMode = 0;
    int codeStyle = 0;
    wxString userName;
    wxString copyrightMessage;

    wbDialogModuleClientData* clientData = proxy->GetClientData();
    if (clientData)
    {
        // convertToXPM = clientData->m_convertImagesToXPM;
        inlineImages = clientData->m_inlineImages;
        userName = clientData->m_userName;
        imageMode = clientData->m_imageMode;

        copyrightMessage = clientData->m_copyright;
        if (proxy->GetUseXRC())
            codeStyle = wbCODE_XRC;
        else
            codeStyle = wbCODE_CPP;
    }

    wxString resourceClassName = clientData->m_resourceClassName;
    wxString str;

    // Find the .cpp filename. Assume just the top-level dialog
    // has a filename for now.
    wxString headerFilename = GetResourceHeaderFilename();
    wxString sourceFilename = GetResourceImplementationFilename();

    wxList resources;
    FindAllResources(resources);

    int id = 1;
    wxObjectList::compatibility_iterator node = resources.GetFirst();
    while (node)
    {
        wbProxy* resource = (wbProxy*) node->GetData();
        if (resource->AllocateIdentifiers(id, false))
            project->SetModified(true);
        
        node = node->GetNext();
    }

    if (sourceFilename.IsEmpty() || !wxFileExists(sourceFilename))
    {

        // Generate the entire .cpp file

        // Generate the initial comment block
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT, proxy, project);
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE, proxy, project);
        str << commentBlock;
        str << preambleBlock;

        str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");

        // No longer put them here, put them in header so
        // any event objects are declared.
        // GenerateIncludes(str);
        if (wbProxy::sm_useXRC)
        {
            str << wxT("#include \"wx/xrc/xmlres.h\"\n");
        }

        str << wbEND_SPECIAL_COMMENT << wxT(" includes\n\n");

        if (!headerFilename.IsEmpty())
            str << wxT("#include \"") << wxFileNameFromPath(headerFilename) << wxT("\"\n\n");
        
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" XPM images\n\n");

        if (/* convertToXPM && */ !wbProxy::sm_useXRC)
        {
            wxArrayString imageFilenames;
            wxObjectList::compatibility_iterator node1 = resources.GetFirst();
            while (node1)
            {
                wbProxy* resource = (wbProxy*) node1->GetData();
                
                /// Finds all image filenames that are referenced by elements.
                resource->FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON, false /* (convertToXPM != true) */ /* xpms only */);
                
                node1 = node1->GetNext();
            }
            /// Generate the XPMs from the list of image documents
            proxy->GenerateXPMs(imageFilenames, str, inlineImages, imageMode);
                
        }

        str << wbEND_SPECIAL_COMMENT << wxT(" XPM images\n\n");

        str << wxT("/*!\n * Resource functions\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" resource functions\n");
        
        wxObjectList::compatibility_iterator node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            str << resource->GenerateResourceFunctionImplementation(codeStyle);            
            
            node1 = node1->GetNext();
        }
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" resource functions\n");

        // Generate a function for loading bitmaps.
        str << wxT("\n/*!\n * Get bitmap resources\n */\n\n");
        str << wxT("wxBitmap ") << resourceClassName << wxT("::GetBitmapResource( const wxString& name )\n");
        str << wxT("{\n");
        str << wxT("\t// Bitmap retrieval\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" bitmap retrieval\n");
        wxString targetVersion = clientData->GetTargetVersion();
        bool writeUnused = true;
        
        if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>"))
            writeUnused = wbVersionGe(targetVersion, wxT("2.5.0"));
        
        if (writeUnused)
            str << wxT("\twxUnusedVar(name);\n");

        wxArrayString bitmapsDone;
        node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            resource->GenerateBitmapRetrieval(str, true, & bitmapsDone); // bitmaps
            
            node1 = node1->GetNext();
        }
        str << wxT("\treturn wxNullBitmap;\n");
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" bitmap retrieval\n");    
        str << wxT("}\n");
        
        // Generate a function for loading icons.
        str << wxT("\n/*!\n * Get icon resources\n */\n\n");
        str << wxT("wxIcon ") << resourceClassName << wxT("::GetIconResource( const wxString& name )\n");
        str << wxT("{\n");
        
        if (writeUnused)
            str << wxT("\twxUnusedVar(name);\n");
        str << wxT("\t// Icon retrieval\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" icon retrieval\n");
        if (writeUnused)
            str << wxT("\twxUnusedVar(name);\n");

        wxArrayString iconsDone;
        node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            resource->GenerateBitmapRetrieval(str, false, & iconsDone); // icons
            
            node1 = node1->GetNext();
        }
        str << wxT("\treturn wxNullIcon;\n");
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" icon retrieval\n");    
        str << wxT("}\n");

        wbReplaceTabs(str, project);

        if (!sourceFilename.IsEmpty() && !wxFileExists(sourceFilename))
        {
            if (!wbWriteText(sourceFilename, str, project, clientData->m_sourceEncoding, true /* check equality */))
                return wxEmptyString;
            proxy->SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
        }
    }
    else
    {
        // Read in the file, and replace what needs to be replaced
        wbSourceFile sourceFile(project, sourceFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);

        if (!sourceFile.Read())
            return wxEmptyString;

        // Apply any pending code changes.
        proxy->ApplyCodeChanges(sourceFile, proxy);

        // Generate 'includes' section listing all relevant
        // include files
        wxString strIncludes;
        // No longer put them here, put them in header so
        // any event objects are declared.
        // GenerateIncludes(str);
        if (wbProxy::sm_useXRC)
        {
            strIncludes << wxT("#include \"wx/xrc/xmlres.h\"\n");
        }
        sourceFile.InsertSection(wxT("includes"), strIncludes);

        if (/* convertToXPM && */ !wbProxy::sm_useXRC)
        {
            wxArrayString imageFilenames;
            wxString strImages;
            wxObjectList::compatibility_iterator node1 = resources.GetFirst();
            while (node1)
            {
                wbProxy* resource = (wbProxy*) node1->GetData();
                
                /// Finds all image filenames that are referenced by elements.
                resource->FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON);
                
                node1 = node1->GetNext();
            }

            /// Generate the XPMs from the list of image documents
            proxy->GenerateXPMs(imageFilenames, strImages, inlineImages, imageMode);
            
            sourceFile.InsertSection(wxT("XPM images"), strImages);
        }
        else
        {
            sourceFile.InsertSection(wxT("XPM images"), wxT(""));
        }

        wxString resourceFunctions;
        wxObjectList::compatibility_iterator node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();
            
            resourceFunctions << resource->GenerateResourceFunctionImplementation(codeStyle);

            node1 = node1->GetNext();
        }
        sourceFile.InsertSection(resourceClassName + wxT(" resource functions"), resourceFunctions);

        wxString bitmapResourceFunctionSignature = wxT("wxBitmap ") + resourceClassName + wxT("::GetBitmapResource(");
        // Do we have this function in the .cpp file? If not, let's
        // insert it.
        int line = 0;
        if (!sourceFile.FindTextInSource(bitmapResourceFunctionSignature, line))
        {
            wxString bitmapResourceStr;
            
            // Generate a function for loading bitmaps.
            bitmapResourceStr << wxT("\n/*!\n * Get bitmap resources\n */\n\n");
            bitmapResourceStr << wxT("wxBitmap ") << resourceClassName << wxT("::GetBitmapResource( const wxString& name )\n");
            bitmapResourceStr << wxT("{\n");
            bitmapResourceStr << wxT("\t// Bitmap retrieval\n");
            bitmapResourceStr << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" bitmap retrieval\n");
            bitmapResourceStr << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" bitmap retrieval\n");
            
            bitmapResourceStr << wxT("}\n");

            sourceFile.AppendAsLines(bitmapResourceStr);
        }

        // Bitmap resources
        node1 = resources.GetFirst();
        wxString bitmapResources;
        wxString targetVersion = clientData->GetTargetVersion();
        bool writeUnused = true;
        
        if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>"))
            writeUnused = wbVersionGe(targetVersion, wxT("2.5.0"));
        
        if (writeUnused)
            bitmapResources << wxT("\twxUnusedVar(name);\n");

        wxArrayString bitmapsDone;
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            resource->GenerateBitmapRetrieval(bitmapResources, true, & bitmapsDone); // bitmaps
            
            node1 = node1->GetNext();
        }
        bitmapResources << wxT("\treturn wxNullBitmap;\n");

        sourceFile.InsertSection(resourceClassName + wxT(" bitmap retrieval"), bitmapResources);

        wxString iconResourceFunctionSignature = wxT("wxIcon ") + resourceClassName + wxT("::GetIconResource(");
        // Do we have this function in the .cpp file? If not, let's
        // insert it.
        line = 0;
        if (!sourceFile.FindTextInSource(iconResourceFunctionSignature, line))
        {
            wxString bitmapResourceStr;
            
            // Generate a function for loading icons.
            bitmapResourceStr << wxT("\n/*!\n * Get icon resources\n */\n\n");
            bitmapResourceStr << wxT("wxIcon ") << resourceClassName << wxT("::GetIconResource( const wxString& name )\n");
            bitmapResourceStr << wxT("{\n");
            bitmapResourceStr << wxT("\t// Icon retrieval\n");
            bitmapResourceStr << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" icon retrieval\n");
            bitmapResourceStr << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" icon retrieval\n");
            
            bitmapResourceStr << wxT("}\n");

            sourceFile.AppendAsLines(bitmapResourceStr);
        }

        // Icon resources
        node1 = resources.GetFirst();
        wxArrayString iconsDone;
        wxString iconResources;
        if (writeUnused)
            iconResources << wxT("\twxUnusedVar(name);\n");
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            resource->GenerateBitmapRetrieval(iconResources, false, & iconsDone); // icons
            
            node1 = node1->GetNext();
        }
        iconResources << wxT("\treturn wxNullIcon;\n");

        sourceFile.InsertSection(resourceClassName + wxT(" icon retrieval"), iconResources);

        {
            wxLogNull logNull;
            while (!sourceFile.Write(project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) sourceFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                    return wxEmptyString;
            }
        }

        // Now read the whole thing into memory to return
        // to the calling app.
        wbReadText(sourceFilename, str, clientData->m_sourceEncoding);

        wxLogNull logNull;
        // TODO: should be project global
        proxy->SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
    }

    // If we're generating for XRC, we won't have looked at all
    // the symbols, so have to recurse
    if (clientData && clientData->m_extractStrings && proxy->GetUseXRC())
    {
        wxObjectList::compatibility_iterator node = resources.GetFirst();
        while (node)
        {
            wbProxy* resource = (wbProxy*) node->GetData();
            // Call GenerateQuotedString for all appropriate
            // strings, in case string extraction is required
            resource->AddTranslatableSymbolsRecursively() ;
            
            node = node->GetNext();
        }        
    }

    GenerateSymbolFile(project);

    return str;
}

/// Generate the symbol include file for resources,
/// if any (if Extract Strings is on)
void wbDialogModule::GenerateSymbolFile(pmProject* project)
{
    //    bool inlineImages = false;
    wxString userName;
    wxString copyrightMessage;
    wxString date = wxDateTime::Now().Format();
    
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
    {
        wbProxy::sm_translateStrings = clientData->m_translateStrings;
        wbProxy::sm_extractStrings = clientData->m_extractStrings;
        wbProxy::sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        wbProxy::sm_useXRC = (clientData->m_workingMode == wbWORKING_MODE_CPP_FOR_XRC) || (clientData->m_workingMode == wbWORKING_MODE_XRC);
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
    }

    wxString resourceSymbolFilename = GetResourceHeaderFilename();
    if (resourceSymbolFilename.IsEmpty())
        return;

    FileUtilities::StripExtension(resourceSymbolFilename);
    resourceSymbolFilename += wxT("_symbols.h");

    wxString resourceSymbolFilenameOnly = wxFileNameFromPath(resourceSymbolFilename);
    
    if (wbProxy::sm_extractStrings)
    {
        wxString str;

        // Generate the initial comment block
        wxString commentBlock = InstantiateTemplate(wbTEMPLATE_CPP_SYMBOLS_FILE_COMMENT, wxEmptyString, wxEmptyString, resourceSymbolFilenameOnly, project);
        str << commentBlock;

        size_t i;
        for (i = 0; i < wbProxy::sm_extractedStringNames.GetCount(); i ++)
        {
            wxString symbolName(wbProxy::sm_extractedStringNames[i]);
            wxString value(wbProxy::sm_extractedStringValues[i]);

            str << wxT("#define ") << symbolName << wxT(" ");
            if (value.IsEmpty())
                str << wxT("wxT(\"\")");
            else if (value.GetChar(0) == wxT('_'))
            {
                // The user is providing a macro.
                str << value;
            }
            else
            {
                if (wbProxy::sm_translateStrings)
                    str << wxT("_(\"") << value << wxT("\")");
                else
                    str << wxT("_T(\"") << value << wxT("\")");
            }
            str << wxT("\n");
        }
            
        wbWriteText(resourceSymbolFilename, str, project, clientData->m_sourceEncoding, true /* check equality */);
    }
}

/// Create a zip resource archive if the project settings warrant it
bool wbDialogModule::CreateZipResourceArchive(pmProject* project, bool force)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData || !clientData->m_useResourceArchive || clientData->m_resourceArchive.IsEmpty())
        return false;

    bool includeXrcFiles = clientData->m_archiveXrcFiles && (clientData->m_workingMode == wbWORKING_MODE_CPP_FOR_XRC || clientData->m_workingMode == wbWORKING_MODE_XRC);
    bool includeImageFiles = clientData->m_archiveImageFiles;
    bool includeAllImageFiles = clientData->m_archiveAllImageFiles;
    wxString resourceArchive = GetZipArchiveFilename(project);

    if (!includeXrcFiles && !includeImageFiles)
        return false;

    wxArrayString filenames, archiveNames;
    GetZipArchiveFilenames(project, filenames, archiveNames);

    if (includeImageFiles && includeAllImageFiles)
        GetZipArchiveAllImageFilenames(project, filenames, archiveNames, clientData);

#if wbUSE_RESOURCES_FOLDER

#ifndef __WXDEBUG__
    if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_RESOURCE_FOLDER))
#endif
    {
        GetResourceFolderFilenames(project, filenames, archiveNames, clientData);
    }
#endif

    if (filenames.GetCount() == 0)
        return false;

    wxASSERT( filenames.GetCount() == archiveNames.GetCount() );

    // Determine whether the archive needs to be created.
    if (!force)
    {
        if (wxFileExists(resourceArchive))
        {
            // Are all of the files of an earlier date than the resource archive?
            // in which case, don't need to rebuild, and we can return
            // immediately.

            wxDateTime archiveLastModified = wxFileName(resourceArchive).GetModificationTime();
            if (archiveLastModified.IsValid())
            {
                // Assume initially that the archive has been made later than the contents.
                // If any of them are later than the archive, then we must rebuild it.
                // TODO: of course, this doesn't cater for simply adding or subtracting contents,
                // but deal with that later, by looking at the zip index.
                bool allUpToDate = true;
                size_t i;
                for (i = 0; i < filenames.GetCount(); i++)
                {
                    wxString filename = filenames[i];
                    if (wxFileExists(filename))
                    {
                        wxDateTime filenameLastModified = wxFileName(filename).GetModificationTime();
                        
                        if (!filenameLastModified.IsValid() || filenameLastModified > archiveLastModified)
                        {
                            allUpToDate = false;
                            break;
                        }
                    }
                }
                if (allUpToDate)
                    return true;
            }
        }
    }

    // Now copy the files into the archive
    if (wxFileExists(resourceArchive))
        wxRemoveFile(resourceArchive);

    wxFFileOutputStream outputStr(resourceArchive);
    if (!outputStr.Ok())
        return false;

    wxZipOutputStream zipStream(outputStr);

    bool success = true;

    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxString filename = filenames[i];
        wxString archiveName = archiveNames[i];
        
        if (wxFileExists(filename))
        {
            zipStream.PutNextEntry(archiveName);
            if (!heCopyFileToStream(zipStream, filename))
            {
                success = false;
                wxLogError(_("Could not add %s to archive."), (const wxChar*) filename);
            }
        }
    }

    zipStream.Close();

    return true;
}

/// Create a C++ file containing XRC resources if the project settings warrant it.
/// If force is true, then don't try to guess whether it should be rebuilt.
bool wbDialogModule::CreateCPPFileContainingXRC(pmProject* project, bool force)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData || !clientData->m_useResourceCPP || clientData->m_resourceCPP.IsEmpty())
        return false;

    wbWXRC wxrc;

    wxArrayString xrcFilenames, extraResourceFiles;
    GetXRCFiles(project, xrcFilenames);
    if (xrcFilenames.GetCount() > 0)
    {
        wxString outputFilename = GetGlobalXRCGeneratedCPPFilename(project, true /* absolute */);

        if (!wxIsAbsolutePath(outputFilename))
        {
            outputFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + outputFilename;
        }

        wxString tempFilename = outputFilename + wxT(".tmp");

        wxrc.CompileXRCToCPP(xrcFilenames, tempFilename, wxT("InitXmlResource"), project->GetProjectFolder(), extraResourceFiles);

        if (wxFileExists(tempFilename))
        {
            if (!AnthemionFileUtilities::FilesEqual(tempFilename, outputFilename))
            {
                if (!wbTryToMakeWriteable(outputFilename))
                {
                    wxRemoveFile(tempFilename);
                    return false;
                }

                AnthemionFileUtilities::RenameOrCopyFile(tempFilename, outputFilename);
            }
            else
            {
                // Don't replace the file: it was identical, so remove the temporary file
                wxRemoveFile(tempFilename);
            }
        }
        else
            return false;
    }

    return true;
}

/// Get all the files that should be in the project, and their archive names
bool wbDialogModule::GetZipArchiveFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, pmDocument* doc)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return false;

    bool includeXrcFiles = clientData->m_archiveXrcFiles && (clientData->m_workingMode == wbWORKING_MODE_CPP_FOR_XRC || clientData->m_workingMode == wbWORKING_MODE_XRC);
    bool includeImageFiles = clientData->m_archiveImageFiles;
    bool includeAllImageFiles = clientData->m_archiveAllImageFiles;

    if (!doc)
    {
        doc = project->GetProjectRootNode();

        // Add global resources at this point
        if (includeXrcFiles && !clientData->m_xrcFilename.IsEmpty())
        {
            filenames.Add(GetGlobalXRCFilename(project));

            wxString archiveName = clientData->m_xrcFilename;

            if (wxIsAbsolutePath(clientData->m_xrcFilename) || !clientData->m_xrcRetainRelativePaths)
                archiveName = wxFileNameFromPath(archiveName);

            archiveName.Replace(wxT("\\"), wxT("/"));
            archiveNames.Add(archiveName);
        }
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);

    if (dialogDoc)
    {
        wbProxy* proxy = dialogDoc->GetProxy();
        if (proxy)
        {
            if (includeImageFiles && !includeAllImageFiles)
            {
                wxArrayString proxyFilenames;
                proxy->EnumerateImageFilenames(proxyFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON);
                size_t i;
                for (i = 0; i < proxyFilenames.GetCount(); i++)
                {
                    wxString f(proxyFilenames[i]);
                    
                    wxString artId, artClient;
                    if (!wbParseArtIds(f, artId, artClient))
                    {
                        // We only include XPMs if we're dealing with XRC files
                        if (includeXrcFiles || heDetermineImageType(f) != wxBITMAP_TYPE_XPM)
                        {
                            wxString archiveName = f;
                            
                            if (wxIsAbsolutePath(clientData->m_xrcFilename) || !clientData->m_xrcRetainRelativePaths)
                                archiveName = wxFileNameFromPath(archiveName);                            
                            
                            if (!wxIsAbsolutePath(f))
                                f = project->GetProjectFolder() + wxFILE_SEP_PATH + f;

                            if (filenames.Index(f) == wxNOT_FOUND)
                            {
                                filenames.Add(f);

                                archiveName.Replace(wxT("\\"), wxT("/"));
                                archiveNames.Add(archiveName);
                            }
                        }
                    }
                }
            }
            
            if (includeXrcFiles)
            {
                wxString xrcFilenameAbsolute = proxy->GetXRCFilename(false);
                wxString xrcFilenameRelative = proxy->GetXRCFilename(true);
                
                if (!xrcFilenameAbsolute.IsEmpty())
                {
                    wxString archiveName = xrcFilenameRelative;
                    
                    if (wxIsAbsolutePath(xrcFilenameRelative) || !clientData->m_xrcRetainRelativePaths)
                        archiveName = wxFileNameFromPath(archiveName);

                    filenames.Add(xrcFilenameAbsolute);

                    archiveName.Replace(wxT("\\"), wxT("/"));
                    archiveNames.Add(archiveName);
                }
            }
        }
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetZipArchiveFilenames(project, filenames, archiveNames, child);
        node = node->GetNext();
    }

    return true;
}

bool wbDialogModule::GetZipArchiveAllImageFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, wbDialogModuleClientData* clientData, pmDocument* doc)
{
    if (!clientData)
        return false;

    // bool includeXrcFiles = clientData->m_archiveXrcFiles && (clientData->m_workingMode == wbWORKING_MODE_CPP_FOR_XRC || clientData->m_workingMode == wbWORKING_MODE_XRC);
    // bool includeImageFiles = clientData->m_archiveImageFiles;
    // bool includeAllImageFiles = clientData->m_archiveAllImageFiles;

    if (!doc)
    {
        doc = project->GetProjectRootNode();
    }

    pmImageNoteDocument* imageDoc = wxDynamicCast(doc, pmImageNoteDocument);

    if (imageDoc)
    {
        wxString filename = imageDoc->GetFilename();
        
        wxString archiveName = filename;
        
        if (!clientData->m_xrcRetainRelativePaths)
            archiveName = wxFileNameFromPath(archiveName);                            
        
        if (!wxIsAbsolutePath(filename))
            filename = project->GetProjectFolder() + wxFILE_SEP_PATH + filename;
        
        if (filenames.Index(filename) == wxNOT_FOUND)
        {
            filenames.Add(filename);
            
            archiveName.Replace(wxT("\\"), wxT("/"));
            archiveNames.Add(archiveName);
        }
    }
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetZipArchiveAllImageFilenames(project, filenames, archiveNames, clientData, child);
        node = node->GetNext();
    }

    return true;
}

/// Get all the XRC files in the project, for input to generation of C++ files
bool wbDialogModule::GetXRCFiles(pmProject* project, wxArrayString& filenames, pmDocument* doc)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return false;

    if (!doc)
    {
        doc = project->GetProjectRootNode();

        // Add global resources at this point
        if (!clientData->m_xrcFilename.IsEmpty())
        {
            if (wxFileExists(GetGlobalXRCFilename(project)))
                filenames.Add(GetGlobalXRCFilename(project));
        }
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);

    if (dialogDoc)
    {
        wbProxy* proxy = dialogDoc->GetProxy();
        if (proxy)
        {
            wxString xrcFilename = proxy->GetXRCFilename();
            
            if (!xrcFilename.IsEmpty() && wxFileExists(xrcFilename))
            {
                filenames.Add(xrcFilename);
            }
        }
    }
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetXRCFiles(project, filenames, child);
        node = node->GetNext();
    }

    return true;
}


wxString wbDialogModule::GenerateResourceClassDeclaration(const wxString& resourceClassName)
{
    wxString str;
    str << wxT("class ") << resourceClassName << wxT("\n{\npublic:\n");
    str << wxT("\t") << resourceClassName << wxT("() {}\n\n");
    
    str << wxT("/*!\n * Resource functions\n */\n\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" resource functions\n");
    str << wbEND_SPECIAL_COMMENT << wxT(" resource functions\n");
    
    str << wxT("\n};\n");
    
    return str;
}

wxString wbDialogModule::GenerateResourceH(wbProxy* proxy)
{
    wbProxy::sm_emittedEventHandlers.Clear();
    wbProxy::sm_emittedEventHandlersPlatform.Clear();

    wxString userName;
    wxString copyrightMessage;
    wxString date = wxDateTime::Now().Format();

    int codeStyle = 0;

    // Cache the translate-strings option.
    wbDialogModuleClientData* clientData = proxy->GetClientData();
    if (clientData)
    {
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
        if (proxy->GetUseXRC())
            codeStyle = wbCODE_XRC;
        else
            codeStyle = wbCODE_CPP;
    }

    wxList resources;
    FindAllResources(resources);

    wxString headerFilename = GetResourceHeaderFilename();
    wxString sourceFilename = GetResourceImplementationFilename();

    wxString resourceClassName = clientData->m_resourceClassName;

    wxString str;

    if (headerFilename.IsEmpty() || !wxFileExists(headerFilename))
    {
        // Generate the entire .h file

        // Generate the initial comment block
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_COMMENT, proxy, proxy->GetDocument()->GetProject());
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_PREAMBLE, proxy, proxy->GetDocument()->GetProject());
        str << commentBlock;

        wxString exclusionSymbol ;
        // Do the exclusion code
        if (!headerFilename.IsEmpty())
        {
            exclusionSymbol = wxFileNameFromPath(headerFilename);
            FileUtilities::StripExtension(exclusionSymbol);
            exclusionSymbol.MakeUpper();
            exclusionSymbol = wxT("_") + exclusionSymbol + wxT("_H_");
            exclusionSymbol.Replace(wxT("."), wxT(""));
            exclusionSymbol.Replace(wxT(" "), wxT(""));

            str << wxT("#ifndef ") << exclusionSymbol << wxT("\n");
            str << wxT("#define ") << exclusionSymbol << wxT("\n\n");
        }

        // Don't put these inside the includes block, to allow
        // the user to change them.
        str << preambleBlock;
        
        str << wxT("/*!\n * Control identifiers\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" control identifiers\n");
        if (codeStyle & wbCODE_CPP)
        {
            wxObjectList::compatibility_iterator node1 = resources.GetFirst();
            while (node1)
            {
                wbProxy* resource = (wbProxy*) node1->GetData();
                
                str << resource->GenerateCPPDefines( false, clientData->m_useEnums ) ;
                str << resource->GenerateSymbolDefines( false ) ;
                
                node1 = node1->GetNext();
            }
        }
        str << wbEND_SPECIAL_COMMENT << wxT(" control identifiers\n");
        str << wxT("\n");

        str << wxT("class ") << resourceClassName << wxT("\n{\npublic:\n");
        str << wxT("\t") << resourceClassName << wxT("() {}\n\n");

        str << wxT("/*!\n * Resource functions\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" resource functions\n");
        
        wxObjectList::compatibility_iterator node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();

            str << resource->GenerateResourceFunctionDeclaration(codeStyle);
            
            node1 = node1->GetNext();
        }

        // Generate a function for retrieving bitmaps.
        str << wxT("\t/// Retrieves bitmap resources\n");
        str << wxT("\tstatic wxBitmap GetBitmapResource( const wxString& name );\n");
        
        // Generate a function for retrieving icons.
        str << wxT("\n    /// Retrieves icon resources\n");
        str << wxT("\tstatic wxIcon GetIconResource( const wxString& name );\n");
        
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << resourceClassName << wxT(" resource functions\n");

        str << wxT("\n};\n\n");
        
        // Do the end for the exclusion code
        if (!exclusionSymbol.IsEmpty())
        {
            str << wxT("#endif\n");
            str << wxT("\t// ") << exclusionSymbol << wxT("\n");
        }

        wbReplaceTabs(str, proxy->GetDocument()->GetProject());

        if (!headerFilename.IsEmpty() && !wxFileExists(headerFilename))
        {
            if (!wbWriteText(headerFilename, str, proxy->GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */))
                return wxEmptyString;
            proxy->SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
        }
    }
    else
    {
        // Read in the file, and replace what needs to be replaced
        wbSourceFile sourceFile(proxy->GetDocument()->GetProject(), headerFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);

        if (!sourceFile.Read())
            return wxEmptyString;

        // Apply any pending code changes.
        proxy->ApplyCodeChanges(sourceFile, proxy);

        // Insert defines
        wxString identifiers;
        
        if (codeStyle & wbCODE_CPP)
        {
            wxObjectList::compatibility_iterator node1 = resources.GetFirst();
            while (node1)
            {
                wbProxy* resource = (wbProxy*) node1->GetData();
                
                identifiers << resource->GenerateCPPDefines( false, clientData->m_useEnums ) ;
                identifiers << resource->GenerateSymbolDefines( false ) ;
                
                node1 = node1->GetNext();
            }
        }
        
        sourceFile.InsertSection(wxT("control identifiers"), identifiers);
        
        wxString classSignature = wxT("class ") + resourceClassName ;
        
        // Do we have this class in the .h file? If not, let's
        // insert it. We might have added a wizard page, for example.
        int line = 0;
        if (!sourceFile.FindTextInSource(classSignature, line))
        {
            // Try to find the last #endif, not any other #endif
            int fromLine = sourceFile.GetLineCount() - 4;
            
            // Has to be done as 2 lines or VC++ seems to generate the
            // wrong code, and fromLine can end up negative
            fromLine = wxMax(0, fromLine);
            
            if (!sourceFile.FindTextInSource(wxT("#endif"), line, fromLine))
                line = sourceFile.GetLineCount() - 1;
            
            wxString classDeclaration = GenerateResourceClassDeclaration(resourceClassName);
            sourceFile.AppendAsLines(classDeclaration, line);
        }
        
        wxString memberFunctions;
        wxObjectList::compatibility_iterator node1 = resources.GetFirst();
        while (node1)
        {
            wbProxy* resource = (wbProxy*) node1->GetData();
            
            memberFunctions << resource->GenerateResourceFunctionDeclaration(codeStyle);

            node1 = node1->GetNext();
        }
        // Generate a function for retrieving bitmaps.
        memberFunctions << wxT("\t/// Retrieves bitmap resources\n");
        memberFunctions << wxT("\tstatic wxBitmap GetBitmapResource( const wxString& name );\n");
        
        // Generate a function for retrieving icons.
        memberFunctions << wxT("\n    /// Retrieves icon resources\n");
        memberFunctions << wxT("\tstatic wxIcon GetIconResource( const wxString& name );\n");
        
        sourceFile.InsertSection(resourceClassName + wxT(" resource functions"), memberFunctions);

        {
            wxLogNull logNull;
            while (!sourceFile.Write(proxy->GetDocument() ? proxy->GetDocument()->GetProject() : (pmProject*) NULL,
                                     wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) headerFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                    return wxEmptyString;
            }
        }

        // Now read the whole thing into memory to return
        // to the calling app.
        wbReadText(headerFilename, str, clientData->m_sourceEncoding);

        wxLogNull logNull;
        // TODO: make global
        proxy->SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
    }

    return str;
}

/// Find all the wbProxy resources (non-window elements) in this project
void wbDialogModule::FindAllResources(wxList& list)
{
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (!clientData)
        return;
    pmDocument* projectRoot = clientData->m_rootDialogsDocument;
    FindAllResources(list, projectRoot);
}

void wbDialogModule::FindAllResources(wxList& list, pmDocument* parent)
{
    wxObjectList::compatibility_iterator node = parent->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = wxDynamicCast(node->GetData(), pmDocument);
        wbDialogDocument* doc = wxDynamicCast(node->GetData(), wbDialogDocument);
        if (doc && doc->GetProxy() && doc->GetProxy()->IsResource())
        {
            list.Append(doc->GetProxy());
        }

        FindAllResources(list, child);
        node = node->GetNext();
    }

}

/// Get the (full) resource header filename
wxString wbDialogModule::GetResourceHeaderFilename(bool makeAbsolute) 
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (!clientData)
        return wxEmptyString;
    wxString headerFilename = clientData->m_resourceHeader;

    if (!headerFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(headerFilename) && makeAbsolute)
            headerFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + headerFilename;

        wxString ext, name, path;
        wxFileName::SplitPath(headerFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(headerFilename);
            headerFilename += wxT(".h");
        }
    }
    return headerFilename;
}

/// Get the (full) resource cpp filename
wxString wbDialogModule::GetResourceImplementationFilename(bool makeAbsolute)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData();
    if (!clientData)
        return wxEmptyString;
    wxString cppFilename = clientData->m_resourceImplementation;

    if (!cppFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(cppFilename) && makeAbsolute)
            cppFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + cppFilename;
        wxString ext, name, path;
        wxFileName::SplitPath(cppFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(cppFilename);
            cppFilename += wxT(".cpp");
        }
    }
    return cppFilename;
}

#if wbUSE_RESOURCES_FOLDER
bool wbDialogModule::GetResourceFolderFilenames(pmProject* project, wxArrayString& filenames, wxArrayString& archiveNames, wbDialogModuleClientData* clientData, pmDocument* doc)
{
    if (!clientData)
        return false;

    if (!doc)
    {
        doc = clientData->GetResourcesRootNode();
        if (!doc)
            return false;
    }

    wxString filename = doc->GetFilename();
    if (!filename.IsEmpty())
    {
        wxString archiveName = filename;
        
        if (!clientData->m_xrcRetainRelativePaths)
            archiveName = wxFileNameFromPath(archiveName);                            
        
        if (!wxIsAbsolutePath(filename))
            filename = project->GetProjectFolder() + wxFILE_SEP_PATH + filename;
        
        if (filenames.Index(filename) == wxNOT_FOUND)
        {
            filenames.Add(filename);
            
            archiveName.Replace(wxT("\\"), wxT("/"));
            archiveNames.Add(archiveName);
        }
    }
    
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        GetResourceFolderFilenames(project, filenames, archiveNames, clientData, child);
        node = node->GetNext();
    }

    return true;
}
#endif

/// Get the (full) archive filename, or a relative path if arg is false
wxString wbDialogModule::GetZipArchiveFilename(pmProject* project, bool makeAbsolute)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return wxEmptyString;
    wxString zipFilename = clientData->m_resourceArchive;

    if (!zipFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(zipFilename) && makeAbsolute)
            zipFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + zipFilename;
        wxString ext, name, path;
        wxFileName::SplitPath(zipFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(zipFilename);
            zipFilename += wxT(".zip");
        }
    }
    return zipFilename;
}

/// Get the (full) XRC filename, or a relative path if arg is false
wxString wbDialogModule::GetGlobalXRCFilename(pmProject* project, bool makeAbsolute)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return wxEmptyString;
    wxString xrcFilename = clientData->m_xrcFilename;

    if (!xrcFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(xrcFilename) && makeAbsolute)
            xrcFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + xrcFilename;
        wxString ext, name, path;
        wxFileName::SplitPath(xrcFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(xrcFilename);
            xrcFilename += wxT(".xrc");
        }
    }
    return xrcFilename;
}

/// Get the (full) C++ filename containing XRC resources, or a relative path if arg is false
wxString wbDialogModule::GetGlobalXRCGeneratedCPPFilename(pmProject* project, bool makeAbsolute)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return wxEmptyString;
    wxString cppFilename = clientData->m_resourceCPP;

    if (!cppFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(cppFilename) && makeAbsolute)
            cppFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + cppFilename;
        wxString ext, name, path;
        wxFileName::SplitPath(cppFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(cppFilename);
            cppFilename += wxT(".cpp");
        }
    }
    return cppFilename;
}

/// Make relative to the project
wxString wbDialogModule::MakeRelativeTo(pmProject* project, const wxString& filename) const
{
    wxString filename2 = filename;
    if (wxIsAbsolutePath(filename2))
    {
        wxFileName f(filename2);
        if (f.MakeRelativeTo(project->GetProjectFolder()))
            filename2 = f.GetFullPath();
    }
    return filename2;
}

#if 0
/// Get the (full) app header filename
wxString wbDialogModule::GetAppHeaderFilename() 
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData();
    wxString headerFilename = clientData->m_appClassHeader;

    if (!headerFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(headerFilename))
            headerFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + headerFilename;

        wxString ext, name, path;
        wxFileName::SplitPath(headerFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(headerFilename);
            headerFilename += wxT(".h");
        }
    }
    return headerFilename;
}

/// Get the (full) app cpp filename
wxString wbDialogModule::GetAppImplementationFilename()
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    wbDialogModuleClientData* clientData = GetProjectClientData();
    wxString cppFilename = clientData->m_appClassImplementation;

    if (!cppFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(cppFilename))
            cppFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + cppFilename;
        wxString ext, name, path;
        wxFileName::SplitPath(cppFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(cppFilename);
            cppFilename += wxT(".cpp");
        }
    }
    return cppFilename;
}
#endif

// Construct a filename given a class name    
wxString wbDialogModule::GetFilenameForClassName(const wxString& className, const wxString& extension)
{
    if (className.IsEmpty())
        return wxEmptyString;
    wxString fileName(AnthemionFileUtilities::MakeValidFilename(className));

    if (!pmGetProjectManager().GetConfigValueBool(wxT("General/PreserveFilenameCase")))
        fileName.MakeLower();

    fileName << wxT(".") << extension;
    return fileName;
}

/// Suggest some names for the application class
void wbDialogModule::GetSuggestedAppObjectNames(const wxString& projectName, wxString& appClassName, wxString& appCPPName, wxString& appHName)
{
    wxString projectName1(AnthemionFileUtilities::MakeValidFilename(projectName));

    appClassName = projectName1 + wxT("App");

    // Make the first letter upper case
    appClassName = appClassName.Mid(0,1).Upper() + appClassName.Mid(1);

    appCPPName = appClassName + wxT(".cpp");
    appHName = appClassName + wxT(".h");

    if (!pmGetProjectManager().GetConfigValueBool(wxT("General/PreserveFilenameCase")))
    {
        appCPPName.LowerCase();
        appHName.LowerCase();
    }
}


/// Read external symbols in so we don't redefine existing symbols
void wbDialogModule::ReadExternalSymbols(pmProject* project)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData && !clientData->m_externalSymbolFilenames.IsEmpty())
    {
        wbProxy::InitialiseStandardIdentifiers();       
        
        wxStringTokenizer tkz(clientData->m_externalSymbolFilenames, wxT(",;|"));
        while (tkz.HasMoreTokens())
        {
            wxString symbolFilename = tkz.GetNextToken();

            // Eliminate spurious spaces
            symbolFilename.Trim(true);
            symbolFilename.Trim(false);
            
            if (!wxIsAbsolutePath(symbolFilename))
                symbolFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + symbolFilename;
            
            if (wxFileExists(symbolFilename))
            {
                wxString enc = clientData->m_sourceEncoding;
                wxMBConv* conv = & wxConvUTF8;
                bool deleteConv = false;
                
                if (enc.IsEmpty() || enc == wxT("<System>"))
                {
                    // noop
                }
                else
                {
                    conv = new wxCSConv(enc);
                    deleteConv = true;
                }

                wxTextFile textFile(symbolFilename);
                if (textFile.Open(* conv))
                {
                    size_t count = textFile.GetLineCount();
                    size_t i;
                    for (i = 0 ; i < count; i++)
                    {
                        wxString line = textFile[i];
                        if (line.Find(wxT("#define")) > -1)
                        {
                            line.Trim(true);
                            line.Trim(false);
                            
                            wxStringTokenizer tokenizer(line, wxT(" "));
                            // wxString token = tokenizer.GetNextToken();
                            
                            wxString dummy = tokenizer.GetNextToken();
                            wxString name = tokenizer.GetNextToken();
                            wxString id = tokenizer.GetNextToken();
                            if (!name.IsEmpty())
                            {
                                long num = -1;
                                if (id.IsNumber())
                                    id.ToLong(& num);
                                wbProxy::AddIdentifier(name, num);
                            }
                        }
                    }                    
                }
                else
                {
                    wxString msg;
                    msg.Printf(_("Could not open %s\nPlease check the source encoding in your Project settings."), symbolFilename.c_str());
                    wxLogError(msg);
                }
                if (deleteConv)
                    delete conv;
            }
        }
    }
}


// Find the app proxy for this project, if it exists
wbAppProxy* wbDialogModule::FindAppProxy(pmProject* project)
{
    if (!project)
        project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return NULL;

    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (!clientData)
        return NULL;

    pmDocument* root = clientData->GetDialogsRootNode();
    if (root)
    {
        wxObjectList::compatibility_iterator node = root->GetChildren().GetFirst();
        while (node)
        {
            wbDialogDocument* child = wxDynamicCast(node->GetData(), wbDialogDocument);
            if (child && child->GetProxy() && child->GetProxy()->IsKindOf(CLASSINFO(wbAppProxy)))
            {
                return (wbAppProxy*) child->GetProxy();
            }
            
            node = node->GetNext();
        }
    }
    return NULL;
}

/// Find the main window by looking at the app proxy
wbWindowProxy* wbDialogModule::FindMainWindow(pmProject* project)
{
    wbAppProxy* appProxy = FindAppProxy(project);
    if (!appProxy)
        return NULL;

    wxString mainWindowIdName = appProxy->GetPropertyString(wxT("Main window"));
    if (mainWindowIdName.IsEmpty())
        return NULL;

    wbWindowProxy* proxy = wxDynamicCast(FindWindowByIdName(project, mainWindowIdName), wbWindowProxy);
    return proxy;
}

/// Find all the unique identifier names in all elements
void wbDialogModule::FindAllIdentifiers(wxArrayString& identifiers, wbProxy* proxy, bool topLevelWindowsOnly)
{
    pmProject* project = NULL;
    if (proxy)
        project = proxy->GetDocument()->GetProject();
    else
        project = pmGetProjectManager().GetSelectedProject();

    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
    {
        pmDocument* root = clientData->GetDialogsRootNode();
        if (root)
        {
            wxObjectList::compatibility_iterator node = root->GetChildren().GetFirst();
            while (node)
            {
                wbDialogDocument* child = wxDynamicCast(node->GetData(), wbDialogDocument);
                if (child && child->GetProxy())
                {
                    child->GetProxy()->FindAllIdentifiers(identifiers, topLevelWindowsOnly);
                }
                
                node = node->GetNext();
            }
        }
    }
}

/// Invoke the appropriate framework help for the currently edited element
bool wbDialogModule::InvokeClassHelp()
{
#if wbUSE_BUILT_IN_HELP
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wxGetApp().InitReference();
        wxHtmlHelpController* helpController = wxGetApp().GetReferenceHelpController() ;

#if wbUSE_NON_TABBED_HELP
        pmGetProjectManager().GetAuiManager().GetPane(wxT("Bookshelf")).Show();
        pmGetProjectManager().GetAuiManager().Update();
#else
        if (helpController)
        {
            ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(1);
        }
#endif

        // First, try selected text in editor
        wxString helpTopic = GetSelectedCodeEditorText();
        if (helpTopic.IsEmpty())
            helpTopic = doc->GetProxy()->GetClassHelpFile();

        if (helpController)
            helpController->Display(helpTopic);
    }
#endif

    return true;
}

/// Get the currently selected wxSTC window, if any
wbCodeEditorCtrl* wbDialogModule::GetSelectedCodeEditorCtrl()
{
    // If we're looking at the docs, no wxSTC control selected
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
    if (((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->GetSelection() == 1)
        return NULL;

#endif
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        wbDialogView* view = (wbDialogView*) doc->GetView();

        int sel = view->GetTopLevelNotebook()->GetSelection();
        if (sel == 1)
            return view->GetHeaderCodeWindow()->GetCodeCtrl();
        else if (sel == 2)
            return view->GetCPPCodeWindow()->GetCodeCtrl();
        else if (sel == 3)
            return view->GetXRCCodeWindow()->GetCodeCtrl();
    }
    return NULL;
}

/// Get the selected text in the currently selected wxSTC window, if any
wxString wbDialogModule::GetSelectedCodeEditorText()
{
    wbCodeEditorCtrl* ctrl = GetSelectedCodeEditorCtrl();
    if (ctrl)
    {
        wxString sel = ctrl->GetSelectedText();
        if (sel.Length() < 40 && sel.Find(wxT(" ")) == wxNOT_FOUND && sel.Find(wxT("\n")) == wxNOT_FOUND)
            return sel;
    }
    return wxEmptyString;
}

// Compiler configuration functionality

#if wbUSE_CONFIGURATION
/// Find the root configuration document, if any
pmDocument* wbDialogModule::FindRootConfigurationDocument(pmProject* project)
{
    if (project->GetDataRootNode())
    {
        wxObjectList::compatibility_iterator node = project->GetDataRootNode()->GetChildren().GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc)
                return doc;
            node = node->GetNext();
        }
    }
    return NULL;
}

/// Add initial configurations if there are no existing configurations
void wbDialogModule::AddInitialConfigurations(pmProject* project)
{
    if (!FindRootConfigurationDocument(project))
    {
        if (project->GetDataRootNode())
        {
            wbConfigDataDocument* doc = new wbConfigDataDocument(wxT("Configurations"));
            doc->SetProject(project);
            project->GetDataRootNode()->AddChild(doc);
#if 0
            // Add one for gcc: for now, just the generic one
            wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(wxT("MinGW"));
            if (templ)
            {
                wbConfigDataDocument* child = (wbConfigDataDocument*) templ->CreateDocument();
                if (child)
                {
                    templ->PopulateProperties(child, wbCONFIG_PROPERTIES_DEBUG);
                    child->SetProject(project);
                    child->SetName(wxT("MinGW Debug"));
                    doc->AddChild(child);
                }
                child = (wbConfigDataDocument*) templ->CreateDocument();
                if (child)
                {
                    templ->PopulateProperties(child, wbCONFIG_PROPERTIES_RELEASE);
                    child->SetProject(project);
                    child->SetName(wxT("MinGW Release"));
                    doc->AddChild(child);
                }
            }
#endif
        }
    }
}

/// Find configuration for name
pmDocument* wbDialogModule::FindConfiguration(pmProject* project, const wxString& name)
{
    pmDocument* rootConfig = FindRootConfigurationDocument(project);
    if (rootConfig)
    {
        wxObjectList::compatibility_iterator node = rootConfig->GetChildren().GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc && doc->GetName() == name)
                return doc;
            node = node->GetNext();
        }
    }
    return NULL;
}

/// Get list of all configurations
bool wbDialogModule::GetConfigurations(pmProject* project, wxList& configs)
{
    if (!project)
        return false;

    pmDocument* rootConfig = FindRootConfigurationDocument(project);
    if (rootConfig)
    {
        wxObjectList::compatibility_iterator node = rootConfig->GetChildren().GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc)
                configs.Append(doc);
            node = node->GetNext();
        }
    }
    return configs.GetCount() > 0;
}

/// Get list of all configurations for the given compiler
bool wbDialogModule::GetConfigurations(pmProject* project, wxList& configs, const wxString& compilerName, bool enabledOnly, const wxString& makefile, wbConfigDataTemplate* templ)
{
    pmDocument* rootConfig = FindRootConfigurationDocument(project);
    if (rootConfig)
    {
        wxObjectList::compatibility_iterator node = rootConfig->GetChildren().GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            if (doc && doc->GetTemplateName() == compilerName && (!enabledOnly || doc->IsEnabled()))
            {
                bool addDoc = true;
                if (templ && !makefile.IsEmpty())
                {
                    wxString makefileName = templ->GetExpandedVariable(doc, wxT("Project makefile"), true);
                    wxString filename = project->GetFullPath(makefileName);
                    if (makefile != filename)
                        addDoc = false;
                }

                if (addDoc)
                    configs.Append(doc);
            }
            node = node->GetNext();
        }
    }
    return configs.GetCount() > 0;
}

/// Get list of all supported compilers
bool wbDialogModule::GetCompilers(wxArrayString& compilers)
{
    wxObjectList::compatibility_iterator node = wbConfigDataTemplate::GetConfigTemplates().GetFirst();
    while (node)
    {
        wbConfigDataTemplate* templ = (wbConfigDataTemplate*) node->GetData();
        wxString name = templ->GetDisplayName();
        if (!name.IsEmpty())
            compilers.Add(name);

        node = node->GetNext();
    }
    return true;
}

#endif

/// Check for miscellaneous project problems such as no main window,
/// prompting user. If returns false, cancel the current operation.
bool wbDialogModule::CheckForProjectProblems(pmProject* project)
{
    bool doChecking = false;
    pmGetProjectManager().GetConfig()->Read(wxT("General/PromptForProjectProblems"), & doChecking);

    if (!doChecking)
        return true;

    wxString suppressMsg = wxT("\n\n");
    suppressMsg += _("To turn off this warning, uncheck 'Warn about project problems'\nin General Settings.");
    wxString caption = _("DialogBlocks Project Warning");

    /// Find the app proxy for this project, if it exists
    wbAppProxy* appProxy = FindAppProxy(project);
    if (appProxy)
    {
        wxString consoleBaseClass = appProxy->GetPropertyString(wxT("Base class"));
        wxString mainWindowIdName = appProxy->GetPropertyString(wxT("Main window"));
        if (mainWindowIdName.IsEmpty() && consoleBaseClass != wxT("wxAppConsole"))
        {
            wxString msg = _("No main window is selected in your application object.\nNo window will appear when the application is run, and you\nmay then need to terminate the process manually.\n\nTo solve the problem, please select a window id in the application's\n'Main window' property.\n\nContinue anyway?");
            msg += suppressMsg;
            if (wxNO == wxMessageBox(msg, caption, wxYES_NO, wxTheApp->GetTopWindow()))
                return false;
        }

        if (!mainWindowIdName.IsEmpty())
        {
            wbWindowProxy* mainWindow = FindMainWindow(project);

            // Check that the main window id is valid
            if (!mainWindow)
            {
                wxString msg = _("The window identifier does not correspond to an existing window.\n\nTo solve the problem, please select a valid window id in the application's\n'Main window' property.\n\nContinue anyway?");
                msg += suppressMsg;
                if (wxNO == wxMessageBox(msg, caption, wxYES_NO, wxTheApp->GetTopWindow()))
                    return false;
            }
            else
            {
                // Check that if a dialog, is modal
                wbDialogProxy* mainDialog = wxDynamicCast(mainWindow, wbDialogProxy);
                if (mainDialog && mainDialog->GetClassInfo() == CLASSINFO(wbDialogProxy) && !mainDialog->GetPropertyBool(wxT("wxDIALOG_MODAL")))
                {
                    wxString msg = _("The dialog selected for the main window is not modal.\nThe application will therefore not terminate properly.\n\nTo solve the problem, please check the wxDIALOG_MODAL modal property for your dialog.\n\nContinue anyway?");
                    msg += suppressMsg;
                    if (wxNO == wxMessageBox(msg, caption, wxYES_NO, wxTheApp->GetTopWindow()))
                        return false;
                }
            }
        }        
    }

    // Check for empty or duplicate filenames
    wxList topLevelDocs;
    FindTopLevelDocuments(project, topLevelDocs);
    int missingFilenameCount = 0;
    wxString missingFilenames(_T("The following elements have missing \"Implementation filename\" or \"Header filename\"\nproperties and so there will be compilation problems. Continue?\n\n"));
    for (wxObjectList::compatibility_iterator node = topLevelDocs.GetFirst(); node; node = node->GetNext())
    {
        wbDialogDocument* doc = (wbDialogDocument*) node->GetData();
        if (doc->GetProxy()->HasOwnFiles() &&
            ((doc->GetProxy()->HasProperty(wxT("Implementation filename")) && doc->GetProxy()->GetPropertyString(wxT("Implementation filename")).IsEmpty()) ||
             (doc->GetProxy()->HasProperty(wxT("Header filename")) && doc->GetProxy()->GetPropertyString(wxT("Header filename")).IsEmpty())))
        {
            missingFilenameCount ++;
            missingFilenames += doc->GetProxy()->GetTreeTitle();
            missingFilenames += wxT("\n");
        }
    }
    if (missingFilenameCount > 0)
    {
        if (wxNO == wxMessageBox(missingFilenames, caption, wxYES_NO, wxTheApp->GetTopWindow()))
            return false;
    }

    return true;
}

/// Check if the project loaded successfully, e.g. contains proxy objects for all elements.
bool wbDialogModule::CheckProjectIntegrity(pmProject* project, pmDocument* doc)
{
    if (!doc)
        doc = project->GetProjectRootNode();

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && !dialogDoc->GetProxy())
        return false;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        bool success = CheckProjectIntegrity(project, child);
        if (!success)
            return false;
        node = node->GetNext();
    }

    return true;
}

/// Delete elements that are inconsistent
bool wbDialogModule::DeleteInconsistentElements(pmProject* project, pmDocument* doc)
{
   if (!doc)
        doc = project->GetProjectRootNode();

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && !dialogDoc->GetProxy())
    {
        dialogDoc->DeleteDocument(pmDELETE_DOC_FORCE);
        return true;
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        DeleteInconsistentElements(project, child);

        node = next;
    }

    return true;
}


/// Mark the application object dirty if the given proxy is the main
/// main window and therefore affects the app.
bool wbDialogModule::MakeAppDirtyIfNecessary(pmProject* project, wbProxy* windowProxy)
{
    wbAppProxy* appProxy = FindAppProxy(project);
    if (!appProxy)
        return true;

    wbWindowProxy* mainWindow = FindMainWindow(project);
    if (mainWindow && mainWindow == windowProxy)
    {
        appProxy->Modify(false);
    }

    return true;
}

/// Check if source files need reloading
bool wbDialogModule::CheckFilesUpdated(pmDocument* exceptThis, const wxString& filename, bool suppressPromptForThisFile)
{
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        pmDocument* d = view->GetDocument();
        wbDialogDocument* doc = wxDynamicCast(d, wbDialogDocument);

        // Check against the currently shown document, which may be a sub-panel
        if (doc)
        {
            wbDialogView* dialogView = wxDynamicCast(view, wbDialogView);
            d = dialogView->GetCurrentDocumentWithSeparateFiles();
        }

        if (d != exceptThis)
        {
            if (doc && doc->GetProxy())
                doc->GetProxy()->CheckFilesUpdated(false, filename, suppressPromptForThisFile);
            
#if wbUSE_SOURCEEDITOR
            wbSourceEditorDocument* sourceDoc = wxDynamicCast(d, wbSourceEditorDocument);
            if (sourceDoc)
                sourceDoc->CheckFileUpdated(filename, suppressPromptForThisFile);
#endif
        }
        
        node = node->GetNext();
    }

    return true;
}

/// Returns the file type for the given project (raw, unresolved)
wbTextFileType wbDialogModule::GetTextFileType(pmProject* project)
{
    wbDialogModuleClientData* clientData = GetProjectClientData(project);
    if (clientData)
        return (wbTextFileType) clientData->m_textFileType;
    else
        return wbTextFileType_Native;
}

void wbDialogModule::OnSetupWizard(wxCommandEvent& WXUNUSED(event))
{
    RunSetupWizard(pmGetProjectManager().GetCurrentFrame());
}

void wbDialogModule::RunSetupWizard(wxWindow* parent)
{
#if wbUSE_GETTINGSTARTED_WIZARD
    wbGettingStartedWizard dialog(parent);

    bool setVersion = false;

    if (dialog.Run())
    {
        setVersion = true;
    }
    else
    {
        long lastVer = pmGetProjectManager().GetConfigValueLong(_T("General/SetupWizardRunLastVersion"));
        if (lastVer == 0)
        {
            int ans = wxMessageBox(_("Do you want to run the Setup Wizard next time DialogBlocks starts?"), _("DialogBlocks Setup Wizard"), wxICON_QUESTION|wxYES_NO, parent);
            if (wxNO == ans)
            {
                setVersion = true;
            }
        }
    }
    if (setVersion)
    {
        pmGetProjectManager().SetConfigValue(_T("General/SetupWizardRunLastVersion"), dbVERSION_NUMBER_MAJOR * 100L + dbVERSION_NUMBER_MINOR);
    }
#endif
}

void wbDialogModule::OnRestoreDefaultPerspective(wxCommandEvent& event)
{
#if pmUSE_AUI
    wxString defaultPerspective = wxGetApp().GetDefaultPerspective();
    if (!defaultPerspective.IsEmpty())
    {
        pmGetProjectManager().GetAuiManager().LoadPerspective(defaultPerspective, true);
        // pmFrame* frame = (pmFrame*) wxGetApp().GetTopWindow();
        // frame->ResizeToolBar();
    }
#endif
}

void wbDialogModule::OnCheckForUpdates(wxCommandEvent& WXUNUSED(event))
{
    wxDistribution distribution;

    if (dbInstallation::CheckForUpdatesDB(distribution, wxTheApp->GetTopWindow()))
    {
        if (dbInstallation::InstallDistribution(distribution, wxTheApp->GetTopWindow()))
        {
            wxGetApp().SetSetupToRunOnExit(distribution.m_archiveLocation);

            wxGetApp().GetTopWindow()->Close();
        }
    }
}

void wbDialogModule::OnSupport(wxCommandEvent& WXUNUSED(event))
{
    heViewHTMLFile(wbSYMBOL_WEBSITE_SUPPORT);
}

wbDialogModuleClientData* wbDialogModule::GetClientData(pmProject* project)
{
    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    return clientData;
}

/// Invoke the data exchange setup wizard
void wbDialogModule::OnDataExchangeTask(wxCommandEvent& event)
{
#if wbUSE_DATA_EXCHANGE && wbUSE_TASKS
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
        return;

    wbProxy* proxy = doc->GetProxy();
    if (!proxy || !proxy->IsIndependent())
        return;

    DoDataExchangeTask(proxy, wxEmptyString, true /* update property editor */);
#endif
}

void wbDialogModule::OnUpdateDataExchangeTask(wxUpdateUIEvent& event)
{
#if wbUSE_DATA_EXCHANGE && wbUSE_TASKS
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (!doc)
    {
        event.Enable(false);
        return;
    }

    wbProxy* proxy = doc->GetProxy();
    if (!proxy || !proxy->IsIndependent())
    {
        event.Enable(false);
        return;
    }

    event.Enable(true);
#endif
}

wxString wbDialogModule::DoDataExchangeTask(wbProxy* proxy, const wxString dataClassName, bool updateProperties)
{
    wxString newDataClassName = dataClassName;
    if (newDataClassName.IsEmpty())
        newDataClassName = proxy->GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME);

    wxString thisWindowClass = proxy->GetPropertyString(wxT("Class"));
    wxString headerFilename = proxy->GetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME);
    wxString implFilename = proxy->GetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME);
    wxString baseClassName = wxT("wxObject");
    wxString windowClass = proxy->GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
    wxString dataSource = proxy->GetPropertyString(wbDATA_EXCHANGE_DATA_SOURCE);

    wxString oldDataClassName = proxy->GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME);
    
    wbDataExchangeWizard wizard(pmGetProjectManager().GetCurrentFrame());
    wizard.SetProxy(proxy);
    wizard.m_classPage->m_className = newDataClassName;
    wizard.m_classPage->m_baseClassName = wxT("wxObject");
    wizard.m_filenamePage->m_headerFilename = headerFilename;
    wizard.m_filenamePage->m_implementationFilename = implFilename;
    wizard.m_classLocationPage->m_windowClass = windowClass;
    wizard.m_dataSourcePage->m_dataSource = dataSource;

    if (proxy->GetDocument()->IsModified())
        proxy->GetDocument()->Save();
    
    if (wizard.Run())
    {
        headerFilename = wizard.m_filenamePage->m_headerFilename;
        implFilename = wizard.m_filenamePage->m_implementationFilename;
        dataSource = wizard.m_dataSourcePage->m_dataSource;
        windowClass = wizard.m_classLocationPage->m_windowClass;
        newDataClassName = wizard.m_classPage->m_className;
        // prop->GetVariant() = newDataClassName;
        
        proxy->SetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME, headerFilename, false);
        proxy->SetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME, implFilename, false);
        proxy->SetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW, windowClass, false);
        proxy->SetPropertyString(wbDATA_EXCHANGE_DATA_SOURCE, dataSource, false);
        proxy->SetPropertyString(wbDATA_EXCHANGE_CLASS_NAME, newDataClassName, false);
        
        baseClassName = wizard.m_classPage->m_baseClassName;
        
        if (windowClass.IsEmpty() || windowClass == wxT("<This>") || windowClass == thisWindowClass)
        {
            wbDataExchangeClassManager classManager(proxy);
            classManager.SetClassName(newDataClassName);
            classManager.SetBaseClassName(baseClassName);
            
            classManager.RegenerateHeaderFile();
            classManager.RegenerateImplementationFile();
            classManager.CheckAddToSources();

            if (!oldDataClassName.IsEmpty() && !oldDataClassName.IsEmpty() && (oldDataClassName != newDataClassName))
                classManager.RenameClass(oldDataClassName, oldDataClassName);

            // Add TransferDataTo/FromWindow functions to header and implementation filename, if not present
            classManager.InsertTransferDataFunctions();

            /// Synchronize the files on disk with the editor, also regenerating
            /// since we may have changed things

            int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_LOAD_TEXT /* |wbSYNC_STYLE_MINIMUM_GENERATION */;
            proxy->SyncDocuments(flags);
        }

        if (updateProperties)
        {
            wbDialogDocument* topLevelDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
            wbDialogView* view = wxDynamicCast(topLevelDoc->GetView(), wbDialogView);
            if (view)
            {
                view->GetDialogContainerWindow()->GetPropertyEditor()->UpdateProxy();
            }
        }
        
        return newDataClassName;
    }
    else
    {
        return wxEmptyString;
    }
    
    return wxEmptyString;
}

void wbDialogModule::OnAnalyze(wxCommandEvent& event)
{
    if (pmGetProjectManager().GetSelectedProject())
    {
        ShowOutputWindow(true, wbOutputWindowAnalyze);
        wxGetApp().GetOutputWindow()->Update();
        wxGetApp().GetIntegrityChecker().Check();
    }
}

void wbDialogModule::OnUpdateAnalyze(wxUpdateUIEvent& event)
{
    event.Enable(pmGetProjectManager().GetSelectedProject() != NULL);
}

void wbDialogModule::OnInsertFunction(wxCommandEvent& event)
{
#if wbUSE_FUNCTION_INSERTION
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->IsIndependent())
    {
        wbFunctionInfos infos;
        doc->GetProxy()->EnumerateFunctions(& infos);
        wbAddFunctionDialog dialog(doc->GetProxy(), & infos, pmGetProjectManager().GetCurrentFrame());
        if (dialog.ShowModal() == wxID_OK)
        {
            if (doc->IsModified())
                doc->Save();
            
            wbElementClassManager classManager(doc->GetProxy());
            classManager.InsertFunction(dialog.GetFunctionInfo());

            /// Synchronize the files on disk with the editor, also regenerating
            /// since we may have changed things

            int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_LOAD_TEXT /* |wbSYNC_STYLE_MINIMUM_GENERATION */;
            doc->GetProxy()->SyncDocuments(flags);
        }
    }
#endif
}

void wbDialogModule::OnUpdateInsertFunction(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy() && doc->GetProxy()->IsIndependent())
        event.Enable(true);
    else
        event.Enable(false);
}

// #include "bitmaps/project16x16.xpm"

/*

TODO: we need to find the current pane to set the current pane.

Ideally, we would always know the _previous_ pane selected (by whatever method)
but this is probably too trick for us, unless we can do it in OnIdle perhaps.

Method of finding the selected pane:

Build a list of the windows associated panes, and their names.
Add the deepest windows first, so we find those first.
We then find the current focus, and find the first window whose ancestor
matches the current position in the list. Then find the name.

If this doesn't work, check selected windows that don't have children,
e.g. if the support tab is selected, it can only be this.

If this doesn't work, just set the selection to zero.

We could also do this in idle time and when the name changes, set
the current and previous window name.








  */

void wbDialogModule::OnShowSwitcher(wxCommandEvent& event)
{
#if wbUSE_SWITCHER_DIALOG
    wxSwitcherItems items;
    items.SetRowCount(10);

    items.AddGroup(_("Main Windows"), wxT("maintabs"));

    items.AddItem(_("Projects"), wxT("projects"), 0 /*, wxBitmap(project16x16_xpm) */).SetDescription(wxT("An outline of the elements in your project."));
    items.AddItem(_("Elements"), wxT("elements")).SetDescription(wxT("A catalogue of elements for you to insert into your dialogs."));
#if !wbUSE_NON_TABBED_HELP
    items.AddItem(_("Documents"), wxT("documents")).SetDescription(wxT("The windows showing your dialogs, images etc."));
    items.AddItem(_("Reference"), wxT("reference")).SetDescription(wxT("Online help and wxWidgets reference."));
    items.AddItem(_("Support"), wxT("support")).SetDescription(wxT("Links to DialogBlocks support pages."));
#endif
    items.AddItem(_("Output"), wxT("output")).SetDescription(wxT("Shows compiler output."));
    items.AddItem(_("Errors"), wxT("errors")).SetDescription(wxT("Lists compiler errors and warnings."));
    items.AddItem(_("Debugger"), wxT("debugger")).SetDescription(wxT("The GNU debugger."));
    items.AddItem(_("Analysis"), wxT("analysis")).SetDescription(wxT("Shows possible problems with your project."));

    // Only show these when we're on a dialog document

    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc)
    {
        items.AddGroup(_("Editor Windows"), wxT("editors")).BreakColumn();
        
        items.AddItem(_("Properties"), wxT("properties")).SetDescription(wxT("The element property editor."));
        items.AddItem(_("Header File"), wxT("header")).SetDescription(wxT("The current C++ header file."));
        items.AddItem(_("Implementation File"), wxT("implementation")).SetDescription(wxT("The current C++ implementation file."));
        items.AddItem(_("XRC File"), wxT("xrc")).SetDescription(wxT("The current XRC file."));
        items.AddItem(_("Variables"), wxT("variables")).SetDescription(wxT("The variable editor."));
        items.AddItem(_("Event Handlers"), wxT("events")).SetDescription(wxT("The event handler editor."));
    }

    wxString currentPane = GetCurrentPaneName();
    if (!currentPane.IsEmpty())
    {
        items.SetSelection(currentPane);
    }

#ifdef __WXMAC__
    items.SetBackgroundColour(*wxWHITE);
#endif
    
    wxSwitcherDialog dlg(items, wxGetApp().GetTopWindow());
#ifdef __WXGTK__
    dlg.SetExtraNavigationKey(wxT('/'));
#endif
#ifdef __WXMAC__
    dlg.SetBackgroundColour(*wxWHITE);
    dlg.SetModifierKey(WXK_ALT);
#endif

    int ans = dlg.ShowModal();

    if (ans == wxID_OK && dlg.GetSelection() != -1)
    {
#if !wbUSE_NON_TABBED_HELP
        wxAuiNotebook* nb = ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook();
#endif
        wxAuiNotebook* outputPane = wxGetApp().GetOutputWindow();
        wbDialogView* dialogView = NULL;
        wbGenericNotebook* editorNotebook = NULL;
        if (doc && doc->GetView())
        {
            dialogView = ((wbDialogView*) doc->GetView());
            editorNotebook = dialogView->GetTopLevelNotebook();
        }

        wxString name = items.GetItem(dlg.GetSelection()).GetName();
        if (name == wxT("projects"))
        {
            ShowProjectOutlineWindow(true);
            pmGetProjectManager().GetWorkspaceWindow()->SetSelection(0);
        }
        else if (name == wxT("elements"))
        {
            ShowProjectOutlineWindow(true);
            pmGetProjectManager().GetWorkspaceWindow()->SetSelection(1);
        }
#if !wbUSE_NON_TABBED_HELP
        else if (name == wxT("documents"))
        {
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
        }
        else if (name == wxT("reference"))
        {
            if (nb->GetSelection() != 1)
                nb->SetSelection(1);
        }
        else if (name == wxT("support"))
        {
            if (nb->GetSelection() != 2)
                nb->SetSelection(2);
        }
#endif
        else if (name == wxT("output"))
        {
            ShowOutputWindow(true);
            if (outputPane->GetSelection() != 0)
                outputPane->SetSelection(0);
        }
        else if (name == wxT("errors"))
        {
            ShowOutputWindow(true);
            if (outputPane->GetSelection() != 1)
                outputPane->SetSelection(1);
        }
        else if (name == wxT("debugger"))
        {
            ShowOutputWindow(true);
            if (outputPane->GetSelection() != 2)
                outputPane->SetSelection(2);
        }
        else if (name == wxT("analysis"))
        {
            ShowOutputWindow(true);
            if (outputPane->GetSelection() != 3)
                outputPane->SetSelection(3);
        }
        else if (name == wxT("properties"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif

            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 0)
                    editorNotebook->SetSelection(0);

                dialogView->GetDialogContainerWindow()->GetPropertyEditor()->SetEditorFocus();
            }
        }
        else if (name == wxT("header"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif

            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 1)
                    editorNotebook->SetSelection(1);
            }
        }
        else if (name == wxT("implementation"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif

            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 2)
                    editorNotebook->SetSelection(2);
            }
        }
        else if (name == wxT("xrc"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif

            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 3)
                    editorNotebook->SetSelection(3);
            }
        }
        else if (name == wxT("variables"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif

            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 4)
                    editorNotebook->SetSelection(4);
            }
        }
        else if (name == wxT("events"))
        {
#if !wbUSE_NON_TABBED_HELP
            if (nb->GetSelection() != 0)
                nb->SetSelection(0);
#endif
            if (editorNotebook)
            {
                if (editorNotebook->GetSelection() != 5)
                    editorNotebook->SetSelection(5);
            }
        }
    }
#endif
}

#define wbADD_PANE(name, win) paneNames.Add(name); panes.Append(win);

/// Returns the 'current' pane's name as used in wxSwitcherDialog
wxString wbDialogModule::GetCurrentPaneName()
{
    wxWindow* focusWindow = wxWindow::FindFocus();
    if (!focusWindow)
        return wxEmptyString;

#if !wbUSE_NON_TABBED_HELP
    wxAuiNotebook* nb = ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook();
#endif

    wxAuiNotebook* outputPane = wxGetApp().GetOutputWindow();
    wbDialogView* dialogView = NULL;
    wbGenericNotebook* editorNotebook = NULL;
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (doc && doc->GetView())
    {
        dialogView = ((wbDialogView*) doc->GetView());
        editorNotebook = dialogView->GetTopLevelNotebook();
    }

    wxList panes;
    wxArrayString paneNames;

    if (dialogView)
    {
        wbADD_PANE(wxT("properties"),       editorNotebook->GetPage(0));
        wbADD_PANE(wxT("header"),           editorNotebook->GetPage(1));
        wbADD_PANE(wxT("implementation"),   editorNotebook->GetPage(2));
        wbADD_PANE(wxT("xrc"),              editorNotebook->GetPage(3));
        wbADD_PANE(wxT("variables"),        editorNotebook->GetPage(4));
        wbADD_PANE(wxT("events"),           editorNotebook->GetPage(5));
    }

    wbADD_PANE(wxT("projects"), pmGetProjectManager().GetWorkspaceWindow()->GetPage(0));
    wbADD_PANE(wxT("elements"), pmGetProjectManager().GetWorkspaceWindow()->GetPage(1));
#if !wbUSE_NON_TABBED_HELP
    wbADD_PANE(wxT("documents"), nb->GetPage(0));
    wbADD_PANE(wxT("reference"), nb->GetPage(1));
    wbADD_PANE(wxT("support"), nb->GetPage(2));
#endif
    wbADD_PANE(wxT("output"), outputPane->GetPage(0));
    wbADD_PANE(wxT("errors"), outputPane->GetPage(1));
    wbADD_PANE(wxT("debugger"), outputPane->GetPage(2));
    wbADD_PANE(wxT("analysis"), outputPane->GetPage(3));

    size_t i;
    for (i = 0; i < paneNames.GetCount(); i++)
    {
        wxWindow* win = (wxWindow*) panes.Item(i)->GetData();
        if (wxFindFocusDescendant(win))
            return paneNames[i];
    }

    return wxEmptyString;
}

