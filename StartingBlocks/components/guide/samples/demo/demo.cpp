/////////////////////////////////////////////////////////////////////////////
// Name:        demo.cpp
// Purpose:     Project management demo application class
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: demo.cpp,v 1.1 2005/12/01 06:50:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include <wx/wx.h>

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/config.h>
#include <wx/laywin.h>
#include <wx/image.h>
#include <wx/menuitem.h>
#include <wx/tooltip.h>
#include <wx/cshelp.h>
#include <wx/notebook.h>

#include <wx/html/htmprint.h>

#include "guide/pmsplitwin.h"
#include "guide/pmwelcome.h"
#include "guide/pmtreectrl.h"
#include "guide/pmutils.h"
#include "guide/pmcontain.h"
#include "guide/pmsearch.h"
#include "guide/pmreportctrl.h"
#include "guide/pmframe.h"
#include "guide/pmsettings.h"

// Tool views
#include "guide/pmroot.h"
#include "guide/pmtextnote.h"
#include "guide/pmfolder.h"

#include "demo.h"

#include "bitmaps/helpbook.xpm"
#include "bitmaps/helppage.xpm"
#include "bitmaps/book.xpm"
#include "bitmaps/magnify.xpm"

#include "bitmaps/copy.xpm"
#include "bitmaps/cut.xpm"
#include "bitmaps/paste.xpm"
#include "bitmaps/open.xpm"
#include "bitmaps/save.xpm"
#include "bitmaps/print.xpm"
#include "bitmaps/new.xpm"
#include "bitmaps/help.xpm"
#include "bitmaps/undo.xpm"
#include "bitmaps/redo.xpm"
#include "bitmaps/switch.xpm"
#include "bitmaps/up.xpm"
#include "bitmaps/down.xpm"
#include "bitmaps/helpcs.xpm"
#include "bitmaps/easel_tool.xpm"
#include "bitmaps/hyperlink_tool.xpm"
#include "bitmaps/find.xpm"
#include "bitmaps/delete.xpm"


IMPLEMENT_APP(DemoApp)

BEGIN_EVENT_TABLE(DemoApp, wxApp)
END_EVENT_TABLE()

DemoApp::DemoApp()
{
    m_projectManager = new DemoProjectManager;
}

DemoApp::~DemoApp()
{
}

bool DemoApp::OnInit(void)
{
    wxLog::SetTimestamp(NULL);
    
    wxHelpProvider::Set(new wxSimpleHelpProvider);

#if wxUSE_LIBPNG
    wxImage::AddHandler( new wxPNGHandler );
#endif
    
#if wxUSE_LIBJPEG
    wxImage::AddHandler( new wxJPEGHandler );
#endif
    
#if wxUSE_GIF
    wxImage::AddHandler( new wxGIFHandler );
#endif

    wxString currentDir = wxGetCwd();

    // Use argv to get current app directory
    m_appDir = pmFindAppPath(argv[0], currentDir, wxT("CAFENOTESDIR"));

#ifdef __WXMSW__
    // If the development version, go up a directory.
    if ((m_appDir.Right(5).CmpNoCase("DEBUG") == 0) ||
        (m_appDir.Right(11).CmpNoCase("DEBUGSTABLE") == 0) ||
        (m_appDir.Right(7).CmpNoCase("RELEASE") == 0) ||
        (m_appDir.Right(13).CmpNoCase("RELEASESTABLE") == 0) ||
        (m_appDir.Right(10).CmpNoCase("RELEASEDEV") == 0) ||
        (m_appDir.Right(8).CmpNoCase("DEBUGDEV") == 0)
        )
        m_appDir = wxPathOnly(m_appDir);
#endif

    // Set up the project internal data
    pmGetProjectManager().Initialize();

    // Add project manager resources (icons, bitmaps)
    AddResources();

    // Add the document templates relevant to this application
    AddTemplates();
    
    pmFrame* frame = new pmFrame(NULL, -1, "Guide Demo", wxDefaultPosition, wxSize(600, 400),
        wxDEFAULT_FRAME_STYLE);
#ifdef __WXMSW__
    frame->SetIcon(wxIcon("demo"));
#endif

    SetTopWindow(frame);

    // Create major windows: tree view, search window etc.
    m_projectManager->CreateMainFrameElements(frame);

    // Load the file history. This has to be done AFTER the
    // main frame has been created, so that the items
    // will get appended to the file menu.
    {
        wxConfig config("Guide Demo", "Anthemion Software");
        pmGetProjectManager().GetFileHistory().Load(config);
    }

    m_projectManager->InitializeRoot();
    m_projectManager->DisplayDocument(m_projectManager->GetRootNode());

    if (argc > 1)
    {
        // Concatenate strings since it could have spaces (and quotes)
        wxString arg;
        int i;
        for (i = 1; i < argc; i++)
        {
            arg += argv[i];
            if (i < (argc - 1))
                arg += wxString(wxT(" "));
        }
        if (arg[0] == '"')
            arg = arg.Mid(1);
        if (arg.Last() == '"')
            arg = arg.Mid(0, arg.Len() - 1);
        GetProjectManager().Open(arg);
    }
    else
    {
        {
            // Load the files that were last loaded
            GetProjectManager().LoadProjects();
        }
    }
    
    GetTopWindow()->Show(TRUE);
    
    return TRUE;
}

int DemoApp::OnExit(void)
{
    GetProjectManager().DeleteTemporaryFiles();
    
    // Save the file history
    wxConfig config("Guide Demo", "Anthemion Software");
    pmGetProjectManager().GetFileHistory().Save(config);

    m_projectManager->Cleanup();
    
    delete m_projectManager;
    m_projectManager = NULL;

    return 0;
}

// Add the document templates for this application
void DemoApp::AddTemplates()
{
    // Text note
    pmGetProjectManager().AddTemplate(new pmTextNoteTemplate(
        CLASSINFO(pmTextNoteDocument),
        CLASSINFO(pmTextNoteView),
        "Text note",
        "text-document",
        "txt"));

    // Folder note
    pmGetProjectManager().AddTemplate(new pmDocumentTemplate(
        CLASSINFO(pmFolderDocument),
        CLASSINFO(pmFolderView),
        "Folder",
        "folder-document",
        "txt"));

    // pmRootDocument can't be explicitly created by the user
    pmGetProjectManager().AddTemplate(new pmDocumentTemplate(
        CLASSINFO(pmRootDocument),
        CLASSINFO(pmRootView),
        "Root node",
        "root-document",
        "",
        FALSE));

    // pmProjectRootNode can't be explicitly created by the user
    pmGetProjectManager().AddTemplate(new pmDocumentTemplate(
        CLASSINFO(pmProjectRootNode),
        CLASSINFO(pmRootView),
        "Project Root node",
        "project-root-document",
        "",
        FALSE));

}

// Prepend the current program directory to the name
wxString DemoApp::GetFullAppPath(const wxString& filename) const
{
    wxString path(m_appDir);
    if (path.Last() != wxFILE_SEP_PATH && filename[0] != wxFILE_SEP_PATH)
        path += wxFILE_SEP_PATH;
    path += filename;
    
    return path;
}

// Add image resources for this application
void DemoApp::AddResources()
{
    pmGetProjectManager().SetAppTitle("Guide Demo");
    pmGetProjectManager().SetProjectExtension("pjd");
    pmGetProjectManager().SetAppURL("http://www.anthemion.co.uk");
    pmGetProjectManager().SetAppIcon(wxIcon(book_xpm));

    pmGetProjectManager().AddIcon("project", wxIcon(book_xpm));
    pmGetProjectManager().AddIcon("folder", wxIcon(helpbook_xpm));
    pmGetProjectManager().AddIcon("text",   wxIcon(helppage_xpm));
    pmGetProjectManager().AddIcon("toplevel",wxIcon(book_xpm));
    pmGetProjectManager().AddIcon("searchtab", wxIcon(magnify_xpm));
    pmGetProjectManager().AddIcon("projecttab", wxIcon(book_xpm));
}

IMPLEMENT_DYNAMIC_CLASS(AppModule, pmModule)

BEGIN_EVENT_TABLE(AppModule, pmModule)
    EVT_MENU(wxID_ABOUT, AppModule::OnAbout)
    EVT_MENU(wxID_OPEN, AppModule::OnOpen)
    EVT_MENU(pmID_DOC_NEW, AppModule::OnNewDocument)
    EVT_MENU(pmID_DOC_NEW_NOTE_TEXT, AppModule::OnNewTextNote)
    EVT_MENU(pmID_DOC_NEW_NOTE_FOLDER, AppModule::OnNewFolder)
    EVT_MENU(pmID_DOC_PASTE_NEW_NOTE, AppModule::OnPasteNewNote)
    EVT_MENU(pmID_SETTINGS, AppModule::OnSettings)

    EVT_UPDATE_UI(pmID_DOC_NEW_NOTE_TEXT, AppModule::OnUpdateNewTextNote)
    EVT_UPDATE_UI(pmID_DOC_NEW_NOTE_FOLDER, AppModule::OnUpdateNewFolder)
    EVT_UPDATE_UI(pmID_SETTINGS, AppModule::OnUpdateSettings)
END_EVENT_TABLE()

/// Constructor.
AppModule::AppModule()
{
	SetPriority(pmHIGHEST_PRIORITY);
}

bool AppModule::OnInit()
{
	return TRUE;
}

bool AppModule::OnInitUI()
{
    return TRUE;
}

void AppModule::OnExit()
{
}

/// Called to add permanent (document-independent) menu items to
/// the menubar for the main window or undocked window.
bool AppModule::AddPermanentMenuItems(wxMenuBar* menuBar, bool undockedFrame)
{
    // Make a menubar
    wxMenu *fileMenu = new wxMenu;
    
    if (!undockedFrame)
        pmGetProjectManager().GetFileHistory().UseMenu(fileMenu);
    
    if (!undockedFrame)
    {
        wxMenu* newNoteMenu = new wxMenu;
        newNoteMenu->Append(pmID_DOC_NEW_NOTE_TEXT, "&Text Note");
        newNoteMenu->Append(pmID_DOC_NEW_NOTE_FOLDER, "&Folder");
        
        fileMenu->Append(wxID_NEW, "&New Project...");
        fileMenu->Append(pmID_DOC_NEW_NOTE_MENU, "Ne&w", newNoteMenu);
        
        fileMenu->AppendSeparator();
        
        fileMenu->Append(wxID_OPEN, "&Open Project...\tCtrl+O");
        fileMenu->Append(pmID_DOC_ADD_PROJECT, "&Add Project...\tCtrl+U");
        
        fileMenu->AppendSeparator();
        
        fileMenu->Append(wxID_CLOSE, "&Close Project");
        fileMenu->Append(pmID_DOC_CLOSE_ALL, "Close A&ll");
        
        fileMenu->AppendSeparator();
        
        fileMenu->Append(wxID_SAVE, "&Save Project\tCtrl+S");
        fileMenu->AppendSeparator();
    }
    
    fileMenu->Append(wxID_PRINT, "&Print...\tCtrl+P");
    fileMenu->Append(wxID_PRINT_SETUP, "Page Set&up...");
    fileMenu->Append(wxID_PREVIEW, "Print Pre&view");
    fileMenu->AppendSeparator();
    
    if (undockedFrame)
        fileMenu->Append(wxID_EXIT, "Close\tAlt+X");
    else
        fileMenu->Append(wxID_EXIT, "E&xit\tAlt+X");
    
    wxMenu *editMenu = new wxMenu;
    editMenu->Append(wxID_UNDO, "&Undo\tCtrl+Z");
    editMenu->Append(wxID_REDO, "&Redo\tCtrl+Y");
    editMenu->AppendSeparator();
    editMenu->Append(pmID_DOC_DEL, "&Delete Note\tAlt+Del");
    editMenu->Append(pmID_DOC_EDIT_TITLE, "Edit &Title\tCtrl+T");
    editMenu->AppendSeparator();
    editMenu->Append(wxID_COPY, "&Copy\tCtrl+C");
    editMenu->Append(wxID_CUT, "Cu&t\tCtrl+X");
    editMenu->Append(wxID_PASTE, "&Paste\tCtrl+V");
    
    editMenu->AppendSeparator();
    editMenu->Append(pmID_DOC_PASTE_NEW_NOTE, "Paste &New Note\tAlt+V");
    
    editMenu->AppendSeparator();
    editMenu->Append(pmID_IMPORT, "&Import File...\tAlt+I");
    
    wxMenu* findMenu = (wxMenu*) NULL;
    
    if (!undockedFrame)
    {
        findMenu = new wxMenu;
        findMenu->Append(pmID_DOC_FIND, "&Find\tCtrl+F");
        findMenu->AppendSeparator();
        findMenu->Append(pmID_SEARCH_PREVIOUS, "Find &Previous");
        findMenu->Append(pmID_SEARCH_NEXT, "Find &Next");
        findMenu->AppendSeparator();
        findMenu->Append(pmID_SEARCH_FIRST, "Find F&irst");
        findMenu->Append(pmID_SEARCH_LAST, "Find &Last");
        findMenu->AppendSeparator();
        findMenu->Append(pmID_SEARCH_OPTIONS, "Search Options...");
    }
    
    wxMenu *viewMenu = new wxMenu;
    
    viewMenu->Append(pmID_CLOSE_DOCUMENT, "&Close Document");
    viewMenu->AppendSeparator();
    viewMenu->Append(pmID_DOC_LEFT, "&Previous Note\tAlt+Up");
    viewMenu->Append(pmID_DOC_RIGHT, "&Next Note\tAlt+Down");
    
    if (undockedFrame)
        viewMenu->Append(pmID_DOC_TOGGLE_DOCKED, "&Dock Window");
    else
    {
        viewMenu->Append(pmID_DOC_TOGGLE_DOCKED, "&Undock Window");
        viewMenu->AppendSeparator();
        viewMenu->AppendCheckItem(pmID_TOGGLE_MULTIDOCUMENT_MODE, "&Toggle Multi-Document Mode");
    }
    viewMenu->AppendSeparator();
    viewMenu->Append(pmID_SETTINGS, "&Settings...");
    
    wxMenu *helpMenu = new wxMenu;
    helpMenu->Append(wxID_ABOUT, "&About...");
    
    menuBar->Append(fileMenu, "&File");
    menuBar->Append(editMenu, "&Edit");
    if (!undockedFrame)
        menuBar->Append(findMenu, "&Fi&nd");
    menuBar->Append(viewMenu, "&View");
    menuBar->Append(helpMenu, "&Help");
    
	return TRUE;
}

/// Called to add permanent (document-independent) tools to
/// the main toolbar for the main window or undocked window.
bool AppModule::AddPermanentToolBarItems(wxToolBar* toolBar, bool undocked)
{
    wxBitmap toolBarBitmaps[30];

    toolBarBitmaps[0] = wxBitmap(new_xpm);
    toolBarBitmaps[1] = wxBitmap(open_xpm);
    toolBarBitmaps[2] = wxBitmap(save_xpm);
    toolBarBitmaps[3] = wxBitmap(copy_xpm);
    toolBarBitmaps[4] = wxBitmap(cut_xpm);
    toolBarBitmaps[5] = wxBitmap(paste_xpm);
    toolBarBitmaps[6] = wxBitmap(print_xpm);
    toolBarBitmaps[7] = wxBitmap(help_xpm);
    toolBarBitmaps[10] = wxBitmap(undo_xpm);
    toolBarBitmaps[11] = wxBitmap(redo_xpm);
    toolBarBitmaps[12] = wxBitmap(switch_xpm);
    toolBarBitmaps[15] = wxBitmap(up_xpm);
    toolBarBitmaps[16] = wxBitmap(down_xpm);
    toolBarBitmaps[17] = wxBitmap(helpcs_xpm);
    toolBarBitmaps[20] = wxBitmap(easel_tool_xpm);
    toolBarBitmaps[21] = wxBitmap(hyperlink_tool_xpm);
    toolBarBitmaps[22] = wxBitmap(find_xpm);
    toolBarBitmaps[23] = wxBitmap(delete_xpm);

    toolBar->AddTool(wxID_NEW, toolBarBitmaps[0], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, wxT("New project"));
    toolBar->AddTool(wxID_OPEN, toolBarBitmaps[1], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, wxT("Open project"));
    toolBar->AddTool(wxID_SAVE, toolBarBitmaps[2], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, wxT("Save project"));
    toolBar->AddSeparator();
    toolBar->AddTool(wxID_UNDO, toolBarBitmaps[10], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Undo");
    toolBar->AddTool(wxID_REDO, toolBarBitmaps[11], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Redo");

    toolBar->AddSeparator();
    toolBar->AddTool(wxID_COPY, toolBarBitmaps[3], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Copy");
    toolBar->AddTool(wxID_CUT, toolBarBitmaps[4], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Cut");
    toolBar->AddTool(wxID_PASTE, toolBarBitmaps[5], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Paste");
    
    toolBar->AddSeparator();
    toolBar->AddTool(pmID_DOC_DEL, toolBarBitmaps[23], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Delete the selected document");
    toolBar->AddSeparator();
    toolBar->AddTool(pmID_DOC_LEFT, toolBarBitmaps[15], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Previous document");
    toolBar->AddTool(pmID_DOC_RIGHT, toolBarBitmaps[16], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Next document");
//    toolBar->AddTool(heID_FIND, toolBarBitmaps[22], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Find text in documents");
    toolBar->AddSeparator();
    toolBar->AddTool(pmID_SETTINGS, toolBarBitmaps[12], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "Settings");
    toolBar->AddSeparator();
    toolBar->AddTool(wxID_CONTEXT_HELP, toolBarBitmaps[17], wxNullBitmap, FALSE, -1, -1, (wxObject *) NULL, "What's this?");

	return TRUE;
}

/// Called to add zero or more pages to the settings dialog.
/// TODO: some way of specifying applying changes to views.
bool AppModule::AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent)
{
    wxString topLevelDescr;
    wxString backgroundColour = wxString(wxT("#")) + pmColourToHexString(wxSystemSettings::GetSystemColour(wxSYS_COLOUR_3DFACE));
    topLevelDescr << wxT("<HTML><BODY BGCOLOR=\"") << backgroundColour << wxT("\">\n");
    topLevelDescr << wxT("<B>Demo Settings</B><HR><BR>");
    topLevelDescr << wxT("This is the GuIDE demonstration settings dialog. Enjoy!\n");
    topLevelDescr << wxT("</BODY></HTML>");

    dialog->AddNodeDescription(wxT("/"), topLevelDescr);
    dialog->AddPanel(wxT("General"), new GeneralSettingsPage(panelParent));

    return TRUE;
}

void AppModule::OnAbout(wxCommandEvent& event)
{
    wxMessageBox(wxT("Guide Library Demo (c) Julian Smart, 2002"), wxT("About Guide Demo"), wxID_OK);
}

void AppModule::OnNewDocument(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(wxGetActiveWindow(), containerWindow);
}

void AppModule::OnNewTextNote(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(CLASSINFO(pmTextNoteDocument), containerWindow);
}

void AppModule::OnNewFolder(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        wxGetApp().GetProjectManager().NewDocument(CLASSINFO(pmFolderDocument), containerWindow);
}

void AppModule::OnUpdatePasteNewNote(wxUpdateUIEvent& event)
{
    event.Enable( wxGetApp().GetProjectManager().CanPasteNewNote(NULL) );
}

void AppModule::OnUpdateNewTextNote(wxUpdateUIEvent& event)
{
    event.Enable( wxGetApp().GetProjectManager().CanCreateNewDocument() );
}

void AppModule::OnUpdateNewFolder(wxUpdateUIEvent& event)
{
    event.Enable( wxGetApp().GetProjectManager().CanCreateNewDocument() );
}

void AppModule::OnOpen(wxCommandEvent& event)
{
    pmGetProjectManager().Open();
}

void AppModule::OnPasteNewNote(wxCommandEvent& event)
{
    pmMultiDocumentContainerWindow* containerWindow = wxGetApp().GetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
        pmGetProjectManager().PasteNewNote(containerWindow);
}

void AppModule::OnSettings(wxCommandEvent& event)
{
    pmSettingsDialog dialog(pmGetProjectManager().GetCurrentFrame(), -1, wxT("Settings"),
        wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER);
    dialog.ShowModal();
}

void AppModule::OnUpdateSettings(wxUpdateUIEvent& event)
{
}

// General settings page.

IMPLEMENT_CLASS(GeneralSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(GeneralSettingsPage, pmSettingsPage)
END_EVENT_TABLE()
    
GeneralSettingsPage::GeneralSettingsPage(wxWindow *parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
        long style):
        pmSettingsPage(parent, id, pos, size, style)
{
    CreateControls();
}

void GeneralSettingsPage::CreateControls()
{
    wxWindow* parent = this;

//////// BEGIN GENERATED CODE

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item3 = new wxStaticBox( parent, -1, _("General options") );
    wxStaticBoxSizer *item2 = new wxStaticBoxSizer( item3, wxVERTICAL );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    wxBoxSizer *item5 = new wxBoxSizer( wxVERTICAL );

    wxCheckBox *item6 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT, _("&Load last projects on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item6, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item7 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS, _("&View multiple projects"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item8 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG, _("Show &Welcome dialog on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item4->Add( item5, 1, wxALIGN_CENTER_HORIZONTAL, 5 );

    item4->Add( 20, 20, 0, wxALIGN_CENTRE, 5 );

    wxBoxSizer *item9 = new wxBoxSizer( wxVERTICAL );

    wxCheckBox *item10 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_SHOW_TOOLTIPS, _("Show &tooltips"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item11 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_SHOW_AFTER_GENERATING, _("Show help file after &generating"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->Add( item11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item4->Add( item9, 1, wxALIGN_CENTER_HORIZONTAL, 5 );

    item2->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( 10, 10, 0, wxALIGN_CENTRE, 5 );

    wxStaticBox *item13 = new wxStaticBox( parent, -1, _("Search options") );
    wxStaticBoxSizer *item12 = new wxStaticBoxSizer( item13, wxHORIZONTAL );

    wxCheckBox *item14 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_IGNORE_CASE, _("&Ignore case"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item14, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxCheckBox *item15 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_TITLES_ONLY, _("Search &titles only"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item15, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxCheckBox *item16 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_UNDER_SELECTION, _("Search under se&lection"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 );

    item1->Add( item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//////// END GENERATED CODE

#if 0
    // Set validators
    FindWindow( ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_loadLastDocument));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG)->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_showWelcomeDialog));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_TOOLTIPS )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_useToolTips));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_AFTER_GENERATING )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_viewHelpAfterGenerating));
    FindWindow( ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_viewMultipleProjects));
    FindWindow( ID_SEARCH_SETTINGS_IGNORE_CASE )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_searchIgnoreCase));
    FindWindow( ID_SEARCH_SETTINGS_TITLES_ONLY )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_searchTitlesOnly));
    FindWindow( ID_SEARCH_SETTINGS_UNDER_SELECTION )->SetValidator(wxGenericValidator(& wxGetApp().GetSettings().m_searchUnderSelection));

    FindWindow( ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT )->SetHelpText(_("If checked, the last saved project will be loaded on startup."));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG)->SetHelpText(_("If checked, the Welcome dialog will be shown on startup."));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_TOOLTIPS )->SetHelpText(_("If checked, shows short help messages when you hover over a control."));
    FindWindow( ID_GENERAL_SETTINGS_SHOW_AFTER_GENERATING )->SetHelpText(_("If checked, shows the appropriate help file after it has been generated."));
    FindWindow( ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS )->SetHelpText(_("If checked, you can open multiple projects simultaneously."));

    FindWindow( ID_SEARCH_SETTINGS_IGNORE_CASE )->SetHelpText(_("If checked, ignores case when searching."));
    FindWindow( ID_SEARCH_SETTINGS_TITLES_ONLY )->SetHelpText(_("If checked, searches titles only."));
    FindWindow( ID_SEARCH_SETTINGS_UNDER_SELECTION )->SetHelpText(_("If checked, searches under the current selection."));
#endif

    SetHelpText(_("The general settings dialog allows you to adjust a variety of settings."));

    SetSizer(item0);
    SetAutoLayout( TRUE );
    item0->Fit(this);
}

// Convert a colour to a 6-digit hex hering
wxString pmColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}


