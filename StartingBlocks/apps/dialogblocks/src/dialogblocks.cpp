/////////////////////////////////////////////////////////////////////////////
// Name:        dialogblocks.cpp
// Purpose:     DialogBlocks main app class
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-20
// RCS-ID:      $Id: dialogblocks.cpp,v 1.95 2008/01/25 14:25:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/confbase.h>
#include <wx/fileconf.h>
#include <wx/laywin.h>
#include <wx/image.h>
#include <wx/dir.h>
#include <wx/menuitem.h>
#include <wx/tooltip.h>
#include <wx/cshelp.h>
#include <wx/notebook.h>
#include <wx/html/htmprint.h>
#include <wx/xrc/xmlres.h>
#include <wx/cmdline.h>
#include <wx/fs_mem.h>
#include <wx/fs_zip.h>
#include <wx/dnd.h>
#include <wx/tokenzr.h>
#include <wx/sysopt.h>
#include <wx/artprov.h>
#include <wx/listctrl.h>
#include <wx/wfstream.h>
#include <wx/clipbrd.h>
#include <wx/progdlg.h>
#include <wx/spinctrl.h>
#include <wx/snglinst.h>
#if wxUSE_LIBTIFF
#include <wx/imagtiff.h>
#endif
#include "wx/tokenzr.h"

#if wxUSE_DISPLAY
#include "wx/display.h"
#endif

#if wbUSE_EVENT_LOOP
#include "wx/evtloop.h"
#endif

#ifdef __WXMSW__
#include "wx/msw/helpchm.h"
#include "wx/msw/private.h"
#include "wx/msw/registry.h"
#else
#include "wx/html/helpctrl.h"
#endif

#include "uiutils/helpwindowenh.h"

#include "symbols.h"

#include "imageutils/imagxbm.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"
#include "uiutils/extraids.h"

#if wbUSE_CONFIGURATION
#include <wx/txtstrm.h>
#include <wx/process.h>
#endif

#if wbUSE_BUILT_IN_HELP || wbUSE_MODAL_HELP
//#include "helpwinex.h"
//#include "helpctrlex.h"
#endif

#include "guide/pmsplitwin.h"
#include "guide/pmwelcome.h"
#include "guide/pmtreectrl.h"
#include "guide/pmutils.h"
#include "guide/pmcontain.h"
#include "guide/pmsearch.h"
#include "guide/pmreportctrl.h"
#include "guide/pmframe.h"
#include "guide/pmsettings.h"
#include "guide/pmproject.h"

// Tool views
#include "guide/pmroot.h"
#include "guide/pmtextnote.h"
#include "guide/pmfolder.h"
#include "guide/pmtextfolder.h"
#include "guide/pmimage.h"
#include "guide/pmhtmldoc.h"
#include "guide/pmshortcut.h"

// Config validation
#include "guide/valconfig.h"

#include "anthemionutils.h"

#include "wbdocview.h"
#include "wbmodule.h"
#include "wbutils.h"
// #include "wbnewproject.h"
#include "wbnewprojectwizard.h"
#include "wbpropeditor.h"
#include "wbproxyframe.h"
#include "wbproxyapp.h"
#include "wbxrcexporter.h"
#include "wbgeneralsettingspage.h"

#include "dialogblocks.h"
#include "welcomedlg.h"
#include "regdialog.h"
#include "uiutils/htmlaboutdlg.h"
#include "toolbarcust/toolbarcustdlg.h"

#if wbUSE_SOURCEEDITOR
#include "wbsourceeditor.h"
#endif

#if wbUSE_CONFIGURATION
#include "wbconfig.h"
#endif

#if wbUSE_SUPPORT_WINDOW
#include "wbsupportbrowser.h"
#endif

#if wbUSE_INTEGRATED_DEBUGGER
#include "wbdebugger.h"
#endif

#if wbUSE_ELEMENT_CHOOSER_PANEL
#include "wbelementselectionpanel.h"
#endif

#if wbUSE_INTEGRITY_CHECKER
#include "wbintegritycheckerpanel.h"
#endif

#if wbUSE_DEBUGREPORT
#include "debugging/debugreport.h"

#if defined(__WXMSW__)
#include "internet/smapi.h"
#endif

#endif

#include "bitmaps/dialogblocks16x16.xpm"
#include "bitmaps/dialogblocks32x32.xpm"
#include "bitmaps/project16x16.xpm"
//#include "bitmaps/bluediamond.xpm"
#include "bitmaps/dialog.xpm"
#include "bitmaps/wizarddialog.xpm"
#include "bitmaps/button.xpm"
#include "bitmaps/sizer.xpm"

#include "bitmaps/helpbook.xpm"
#include "bitmaps/helppage.xpm"
#include "bitmaps/book.xpm"
#include "bitmaps/magnify.xpm"

#include "bitmaps/generatexrc.xpm"
#include "bitmaps/easel.xpm"
#include "bitmaps/shortcut_icon.xpm"
#include "bitmaps/folder_icon.xpm"
#include "bitmaps/menu.xpm"
#include "bitmaps/menubar.xpm"
#include "bitmaps/menuitem.xpm"
#include "bitmaps/frame.xpm"
#include "bitmaps/panel.xpm"
#include "bitmaps/scrolledwindow.xpm"
#include "bitmaps/splitter.xpm"
#include "bitmaps/toolbar.xpm"
#include "bitmaps/auitoolbar.xpm"
#include "bitmaps/statusbar.xpm"

#include "bitmaps/bitmapbutton.xpm"
#include "bitmaps/calendar.xpm"
#include "bitmaps/checkbox.xpm"
#include "bitmaps/choice.xpm"
#include "bitmaps/combobox.xpm"
#include "bitmaps/contexthelpbutton.xpm"
#include "bitmaps/foreign.xpm"
#include "bitmaps/gauge.xpm"
#include "bitmaps/grid.xpm"
#include "bitmaps/htmlwindow.xpm"
#include "bitmaps/listbox.xpm"
#include "bitmaps/listctrl.xpm"
#include "bitmaps/notebook.xpm"
#include "bitmaps/radiobox.xpm"
#include "bitmaps/radiobtn.xpm"
#include "bitmaps/scrolbar.xpm"
#include "bitmaps/slider.xpm"
#include "bitmaps/spacer.xpm"
#include "bitmaps/spinctrl.xpm"
#include "bitmaps/staticbitmap.xpm"
#include "bitmaps/staticbox.xpm"
#include "bitmaps/staticline.xpm"
#include "bitmaps/statictext.xpm"
#include "bitmaps/textctrl.xpm"
#include "bitmaps/togglebutton.xpm"
#include "bitmaps/treectrl.xpm"
#include "bitmaps/app.xpm"

#if wbUSE_LARGE_TOOLBAR_BUTTONS
#include "bitmaps/copy_large.xpm"
#include "bitmaps/cut_large.xpm"
#include "bitmaps/paste_large.xpm"
#include "bitmaps/open_large.xpm"
#include "bitmaps/save_large.xpm"
#include "bitmaps/new_large.xpm"
#include "bitmaps/help_large.xpm"
#include "bitmaps/undo_large.xpm"
#include "bitmaps/redo_large.xpm"
#include "bitmaps/spanner_large.xpm"
#include "bitmaps/up_large.xpm"
#include "bitmaps/down_large.xpm"
#include "bitmaps/cshelp_large.xpm"
#include "bitmaps/delete_large.xpm"
#include "bitmaps/closebutton_large.xpm"
#include "bitmaps/newelement_large.xpm"
#include "bitmaps/play_large.xpm"
#endif

IMPLEMENT_CLASS(wbPipedProcessBase, wxProcess)

//------------------------------------------------------------------------
//   X11 error handling
//------------------------------------------------------------------------

#if defined(__WXGTK__) && !defined(__FreeBSD__)
#include <X11/Xlib.h>

typedef int (*XErrorHandlerFunc)(Display *, XErrorEvent *);

XErrorHandlerFunc gs_pfnXErrorHandler = 0;

int wxXErrorHandler(Display *display, XErrorEvent *error)
{
    if (error->error_code)
    {
      char buf[64];

      XGetErrorText (display, error->error_code, buf, 63);

      printf ("** X11 error in wxWidgets for GTK+: %s\n  serial %ld error_code %d request_code %d minor_code %d\n",
           buf,
           error->serial,
           error->error_code,
           error->request_code,
                   error->minor_code);
    }

  return 0;
#if 0
    // just forward to the default handler for now
    if (gs_pfnXErrorHandler)
        return gs_pfnXErrorHandler(display, error);
    else
        return 0;
#endif
}
#endif
  // __WXGTK__

// ----------------------------------------------------------------------------
// stArtProvider
// ----------------------------------------------------------------------------

class wbArtProvider : public wxArtProvider
{
protected:
    virtual wxBitmap CreateBitmap(const wxArtID& id, const wxArtClient& client,
                                  const wxSize& size);
};

#if wxCHECK_VERSION(2,9,0)
#define zT(a) a
#define wxEmptyTimestamp wxEmptyString
#else
#define zT(a) wxT(a)
#define wxEmptyTimestamp NULL
#endif

static const wxCmdLineEntryDesc g_cmdLineDesc[] =
{
    { wxCMD_LINE_SWITCH, zT("h"), zT("help"),    _("displays help on the command line parameters") },
    { wxCMD_LINE_SWITCH, zT("v"), zT("version"), _("print version") },
    { wxCMD_LINE_SWITCH, zT("g"), zT("generate"), _("regenerate code and XRC for all dialogs, then exit") },
    { wxCMD_LINE_SWITCH, zT("r"), zT("resource"), _("regenerate a single XRC file per project, then exit") },
    { wxCMD_LINE_SWITCH, zT("m"), zT("makefiles"), _("regenerate makefiles, then exit") },
    { wxCMD_LINE_SWITCH, zT("o"), zT("overwrite"), _("when using --generate, overwrite code instead of merging") },
    { wxCMD_LINE_SWITCH, zT("i"), zT("ignore-readonly"), _("overwrite read-only files silently") },
    { wxCMD_LINE_SWITCH, zT("l"), zT("local-settings"), _("store application settings in the DialogBlocks installation directory") },
    { wxCMD_LINE_OPTION, zT("w"), zT("write"), _("write log information to the specified file") },
    { wxCMD_LINE_OPTION, zT("c"), zT("custom-controls"), _("use the specified custom control file") },
    { wxCMD_LINE_PARAM,  NULL, NULL, zT("input file"), wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_OPTIONAL },

    { wxCMD_LINE_NONE }
};

/*
 * Drop target so we can drop files on the tree.
 */

class wbTreeCtrlTarget: public wxFileDropTarget
{
public:
    wbTreeCtrlTarget(pmTreeCtrl* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pmTreeCtrl *m_pOwner;
};


IMPLEMENT_APP(wbApp)

BEGIN_EVENT_TABLE(wbApp, wxApp)
#if wbUSE_CONFIGURATION
    EVT_TIMER(wxID_ANY, wbApp::OnTimer)
#endif
END_EVENT_TABLE()

wbApp::wbApp()
{
    m_helpController = NULL;
#if wbUSE_IPC
    m_server = NULL;
#endif
#if wbUSE_BUILT_IN_HELP
    m_embeddedHelpWindow = NULL;
    m_embeddedHelpController = NULL;
#endif
#if wbUSE_CONFIGURATION
    m_process = NULL;
    m_pid = 0;
    m_aborting = false;
    m_buildCmd = 0;
    m_buildProject = NULL;
    m_errorCountLastTask = 0;
#endif
#if wbUSE_SUPPORT_WINDOW
    m_supportHtmlWindow = NULL;
#if wbUSE_SUPPORT_BROWSER
    m_supportBrowserWindow = NULL;
#endif
#endif
#if wbUSE_ELEMENT_CHOOSER_PANEL
    m_elementSelectorPanel = NULL;
#endif
#if wbUSE_EVENT_LOOP
    m_customEventLoop = NULL;
    m_customEventLoopTimeout = 0;
    m_customEventLoopStart = 0;
#endif
    m_translateHelp = false;
    m_singleInstanceChecker = NULL;
    m_localSettingsMode = false;
    m_nonInteractive = false;
    m_runningOnExternalDrive = false;

#ifdef __WXGTK__
    // Avoid buggy overlay scrollbars. Important to set it here, and not in OnInit().
    wxSetEnv(wxT("LIBOVERLAY_SCROLLBAR"), wxT("0"));

    // Disable global menu since it causes menus to be active in modal dialogs in Ubuntu.
    // May be able to bring back old-style UI events using menu open.
    wxSetEnv(wxT("UBUNTU_MENUPROXY"), wxT("0"));
#endif
}

wbApp::~wbApp()
{
}

FILE* gs_logFile = NULL;

bool wbApp::OnInit(void)
{
    //wxString s = wbToolDetector::GetVCVersionedFolder(wxT("c:\\Program Files (x86)\\Microsoft Visual Studio\\2017\\Community"));
    //wxMessageBox(s);

#if wbUSE_DEBUGREPORT
    // call this to tell the library to call our OnFatalException()
    wxHandleFatalExceptions();
#endif

    // Don't try to use MIME types within wxFileSystem, it probably messes up HTML file loading on some systems.
    // Fixes display of raw HTML display in manual.
    wxSystemOptions::SetOption(wxT("filesys.no-mimetypesmanager"), 1);

#ifdef __WXMAC__
    wxSystemOptions::SetOption(wxT("osx.toolbar.expanded"), 1);
    // Mostly using XPMs which don't work properly when converted to disabled form,
    // so have to tell AUI toolbar to use normal bitmap for disabled bitmap.
    // See also besttoolbar.cpp.
    // No longer necessary - fixed in wxOSX.
    //wxSystemOptions::SetOption(wxT("osx.auitoolbar.nodisabled"), 1);
#endif

    {
        wxLogNull log;
        m_singleInstanceChecker = new wxSingleInstanceChecker(wxT("DialogBlocks"));
    }

    m_projectManager = new wbProjectManager;
#if defined(__WXGTK__) && !defined(__FreeBSD__)
    // install the X error handler
    gs_pfnXErrorHandler = XSetErrorHandler( wxXErrorHandler );
#endif // __WXDEBUG__

    wxLog::SetTimestamp(wxEmptyTimestamp);

    SetAppName(wxT("DialogBlocks"));

    // Note: a wrapper shell script MUST use "$@" syntax to pass
    // command line to dialogblocks.
#if 0
    wxPrintf(wxT("Arg count: %d\n"), argc);
    int i;
    for (i = 0; i < argc; i++)
    {
        wxPrintf(wxT("Arg %d: %s\n"), i, argv[i]);
    }
#endif

    // Parse command line
    wxString cmdFilename;
    wxCmdLineParser cmdParser(g_cmdLineDesc, argc, argv);
    int res;
    {
        wxLogNull log;
        res = cmdParser.Parse(false);
    }

    bool generateFullXRC = false;
    bool generateCPP = false;
    bool generateMakefiles = false;
    bool overwriteCode = false;

    if (res == -1 || res > 0 || cmdParser.Found(wxT("h")))
    {
#ifndef __WXMSW__
        wxLog::SetActiveTarget(new wxLogStderr);
        wxLog::GetActiveTarget()->SetTimestamp(wxEmptyTimestamp);
#endif
        cmdParser.Usage();
        return false;
    }

    if (cmdParser.Found(wxT("v")))
    {
#ifndef __WXMSW__
        wxLog::SetActiveTarget(new wxLogStderr);
        wxLog::GetActiveTarget()->SetTimestamp(wxEmptyTimestamp);
#endif
        wxString msg;
        wxDateTime dt;
        dt.ParseDate(wxT(__DATE__));

        msg.Printf(_("Anthemion DialogBlocks, (c) Julian Smart, 2003-%d Version %.2f, %s"), dt.GetYear(), dbVERSION_NUMBER, wxT(__DATE__));
        wxLogMessage(msg);
        return false;
    }

    if (cmdParser.GetParamCount() > 0)
    {
        cmdFilename = cmdParser.GetParam(0);
        //wxMessageBox(wxString::Format(wxT("Found parameter \"%s\""), cmdFilename.c_str()));

        // Under Windows when invoking via a data file
        // in Explorer, we are passed the short form, for some reason.
        // So normalize and make the long form.
        wxFileName fName(cmdFilename);
        fName.Normalize(wxPATH_NORM_LONG|wxPATH_NORM_DOTS|wxPATH_NORM_TILDE|wxPATH_NORM_ABSOLUTE);
        cmdFilename = fName.GetFullPath();
    }

    if (cmdParser.Found(wxT("l")))
        SetLocalSettingsMode(true);

    if (cmdParser.Found(wxT("i")))
        wbSetIgnoreReadOnly(true);

    if (cmdParser.Found(wxT("r")))
        generateFullXRC = true;

    if (cmdParser.Found(wxT("o")))
        overwriteCode = true;

    if (cmdParser.Found(wxT("g")))
        generateCPP = true;

    if (cmdParser.Found(wxT("m")))
        generateMakefiles = true;

    wxString logFilename;
    if (cmdParser.Found(wxT("w"), & logFilename))
    {
        if (!logFilename.IsEmpty())
        {
            //pxGetProjectManager().SetLogging(true);

            gs_logFile = fopen(logFilename.mb_str(), "w");

            if (gs_logFile)
            {
                wxLog::SetActiveTarget(new wxLogStderr(gs_logFile));
                //if (cmdParser.Found(wxT("i")))
                wxLog::SetVerbose(true);
            }
        }
    }

/*
    if (cmdParser.Found(wxT("e")))
        pmProjectManager::SetProcessEventStyle(pmEVENT_PROCESSEVENT_OLD);
*/

    if ((generateFullXRC || generateCPP || generateMakefiles) && !cmdFilename.IsEmpty())
    {
        m_nonInteractive = true;
        if (!gs_logFile)
            wxLog::SetActiveTarget(new wxLogStderr);
        if (!wxFileExists(cmdFilename))
        {
            wxLogError(_("Could not open %s"), cmdFilename.c_str());
            wxLog::FlushActive();
            return false;
        }
    }

    wxFileSystem::AddHandler(new wxMemoryFSHandler);
    wxFileSystem::AddHandler(new wxZipFSHandler);

    wxXmlResource::Get()->InitAllHandlers();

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

#if wxUSE_LIBTIFF
    wxImage::AddHandler( new wxTIFFHandler );
#endif

    wxImage::AddHandler( new wxICOHandler );

    wxImage::AddHandler( new wxXPMHandler );

    wxImage::AddHandler( new wxXBMHandler );

    wxArtProvider::Push(new wbArtProvider);

    wxString currentDir = wxGetCwd();

    // Use argv to get current app directory
    //m_appDir = pmFindAppPath(argv[0], currentDir, _T("DIALOGBLOCKSDIR"), wxT("DialogBlocks"));
#if 0 // def __WXDEBUG__
    m_appDir = FileUtilities::FindAppPath(wxT("c:\\DialogBlocksPortable\\dialogblocks.exe"), currentDir, wxT("DIALOGBLOCKSDIR"), wxT("DialogBlocks"));
#else
    m_appDir = FileUtilities::FindAppPath(argv[0], currentDir, wxT("DIALOGBLOCKSDIR"), wxT("DialogBlocks"));
#endif

#ifdef __WXMAC__
    m_appDir += wxT("/../Resources");
#endif

#ifdef __WXMSW__
    wxArrayString dirs;
    dirs.Add(wxT("Release28"));
    dirs.Add(wxT("Debug28"));
    dirs.Add(wxT("Release28Unicode"));
    dirs.Add(wxT("Debug28Unicode"));
    dirs.Add(wxT("Release28EnhUnicode"));
    dirs.Add(wxT("Debug28EnhUnicode"));
    dirs.Add(wxT("Debug29Unicode"));
    dirs.Add(wxT("Release29Unicode"));
    wxString p = wxFileNameFromPath(m_appDir);
    // If the development version, go up a directory.
    if (dirs.Index(p) != wxNOT_FOUND)
        m_appDir = wxPathOnly(m_appDir);
#endif

    // Set up the languages
    {
#define OUTPUT_LANGUAGES 0
#if OUTPUT_LANGUAGES
        wxFileOutputStream languageStream(wxT("c:\\temp\\languages.html"));
        wxTextOutputStream textStream(languageStream);
        textStream << wxT("<table>\n");
#endif

        int i;
        for (i = 0; i < (int) wxLANGUAGE_USER_DEFINED; i++)
        {
            const wxLanguageInfo* info = wxLocale::GetLanguageInfo((wxLanguage) i);
            if (info)
            {
                wxString name = info->Description;
                wxString canonicalName = info->CanonicalName;
                if (!name.IsEmpty())
                {
#if OUTPUT_LANGUAGES
                    if (!canonicalName.IsEmpty())
                    {
                        textStream << wxT("<tr><td>") << name << wxT("</td><td>") << canonicalName << wxT("</td></tr>\n");
                    }
#endif

                    bool dirExists = false;
                    if (!canonicalName.IsEmpty())
                    {
                        wxString path = GetFullAppPath(canonicalName);
                        dirExists = wxDirExists(path);
                    }

                    if ((((wxLanguage) i) == wxLANGUAGE_ENGLISH || dirExists) && m_languages.Index(name) == wxNOT_FOUND)
                        m_languages.Add(name);
                }
            }
        }
#if OUTPUT_LANGUAGES
        textStream << wxT("</table>\n");
#endif
    }

    FillToolBarCustomisationManager();

#if wbUSE_IPC // && wbUSE_SINGLE_INSTANCE && wbUSE_SINGLE_INSTANCE_CHECKER
    // if (!m_singleInstanceChecker->IsAnotherRunning())
    if (!m_nonInteractive)
    {
        // Create a new server
        m_server = new wbServer;

        if ( !m_server->Create(wbSERVICE_NAME) )
        {
            wxLogDebug(_("Failed to create a DialogBlocks IPC service."));
        }
    }
#endif

#if defined(__WXMAC__) && !wxCHECK_VERSION(2,9,0)
    wxFileName::MacRegisterDefaultTypeAndCreator( wxT("pjd") , 'PJDD' , 'PJDA' ) ;
#endif

    // Set the title bar colour
#if wbUSE_DB2007
    // pmGetProjectManager().SetDocumentTitleColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DLIGHT));
    // pmGetProjectManager().SetDocumentTitleColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    pmGetProjectManager().SetDocumentTitleColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    pmGetProjectManager().SetTitleStyle(pmTITLE_STYLE_LEFT|pmTITLE_STYLE_BOLD
#ifdef __WXMAC__
                                        |pmTITLE_STYLE_NO_BACKGROUND_COLOUR
#endif
        );
#else
    pmGetProjectManager().SetDocumentTitleColour(wxColour(2, 105, 254));
#endif

    // Set up the project internal data
    pmGetProjectManager().Initialize(m_appDir);

    if (wxGetApp().GetLocalSettingsMode())
    {
        // Initialise the local settings path to the executable path + settings.cnf
        SetLocalSettingsLocation(GetAppDir() + wxFILE_SEP_PATH + wxT("settings.cnf"));
    }

#if 0
    // Set and load the config info
    wxConfigBase* config= NULL;

    {
        wxString configFilename = GetAppDir() + wxFILE_SEP_PATH + wxT("settings.cnf");
        config = new wxFileConfig(wxEmptyString, wxEmptyString, configFilename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    }
    else
    {
        config = new wxConfig(_T("DialogBlocks"), _T("Anthemion Software"));
    }
#endif

    // Try reading startup.cnf for important initial settings
    wxString initialSettings = GetAppDir() + wxFILE_SEP_PATH + wxT("startup.cnf");
    if (wxFileExists(initialSettings))
    {
        wxString actualConfigLocation;
        wxString drive;
        wxString appSupportFilesLocation;

        {
            wxFileConfig initialConfig(wxEmptyString, wxEmptyString, initialSettings, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
            
            initialConfig.Read(wxT("Settings/ConfigLocation"), & actualConfigLocation);

            // For resetting m_appDir to a known path containing associated files
            initialConfig.Read(wxT("Settings/AppSupportFilesDir"), & appSupportFilesLocation);

            initialConfig.Read(wxT("Settings/RunningFromExternalDrive"), & m_runningOnExternalDrive);
            initialConfig.Read(wxT("Settings/ExternalDrive"), & m_externalDrive);

            // For PortableApps.com compatibility, we'd have an entry like this:
            // ConfigLocation=%APPDIR%/../Data
            actualConfigLocation.Replace(wxT("%APPDIR%"), GetAppDir());
            appSupportFilesLocation.Replace(wxT("%APPDIR%"), GetAppDir());

            if (wxIsAbsolutePath(actualConfigLocation))
            {
                wxFileName fname(actualConfigLocation);
                fname.Normalize();
                actualConfigLocation = fname.GetFullPath();
            }

            if (wxIsAbsolutePath(appSupportFilesLocation))
            {
                wxFileName fname(appSupportFilesLocation);
                fname.Normalize();
                appSupportFilesLocation = fname.GetFullPath();

                m_appDir = appSupportFilesLocation;
                SetLocalSettingsLocation(GetAppDir() + wxFILE_SEP_PATH + wxT("settings.cnf"));
            }
        }

        // Find the external drive to use
        if (m_runningOnExternalDrive)
        {
            /// Try to get a volume (drive) from the filename, return true if successful.
            if (FileUtilities::GetVolumeFromFilename(initialSettings, drive))
            {
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
            else if (GetAppDir().Find(wxT("/Applications/")) != wxNOT_FOUND)
            {
                drive = GetAppDir().Left(GetAppDir().Find(wxT("/Applications/")));
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
            else
            {
                // Failure, for now
                SetLocalSettingsMode(false);
                m_runningOnExternalDrive = false;
#if 0
                joDriveSelectionDialog dlg(NULL);
                dlg.SetCanIgnoreDrive(false);
                int ans = dlg.ShowModal();

                if (ans == wxID_CANCEL)
                {
                    m_exitEarly = true;
#if joUSE_IPC
                    if (m_server)
                    {
                        delete m_server;
                        m_server = NULL;
                    }
#endif
                    return false;
                }
                else
                {
                    drive = dlg.GetDrive();
                    SetExternalDrive(drive);
                    SetLocalSettingsMode(true);
                }
#endif
            }
        }
        else
        {
            // Also, if drive not found, give user an option to remove local startup.cnf to restore
            // application back to normal use.
            if (drive.IsEmpty())
            {
#if 0
                joDriveSelectionDialog dlg(NULL);
                int ans = dlg.ShowModal();

                if (ans == wxID_CANCEL)
                {
                    m_exitEarly = true;
#if joUSE_IPC
                    if (m_server)
                    {
                        delete m_server;
                        m_server = NULL;
                    }
#endif
                    return false;
                }

                if (ans == joDriveSelectionDialog::ID_DRIVESELECTIONDIALOG_NOTREQUIRED)
                {
                    wxRemoveFile(initialSettings);

                    SetLocalSettingsMode(false);
                    SetExternalDrive(wxEmptyString);
                    actualConfigLocation = wxEmptyString;
                }
                else
                {
                    drive = dlg.GetDrive();
                    SetExternalDrive(drive);
                    SetLocalSettingsMode(true);
                }
#endif
            }
            else
            {
                SetExternalDrive(drive);
                SetLocalSettingsMode(true);
            }
        }

        if (!actualConfigLocation.IsEmpty())
        {
            if (!wxIsAbsolutePath(actualConfigLocation) && !drive.IsEmpty())
            {
                actualConfigLocation = FileUtilities::AppendPaths(drive, actualConfigLocation);
            }

            if (!wxDirExists(wxPathOnly(actualConfigLocation)))
            {
                wxLogNull logNull;
                FileUtilities::MkDirRecursively(wxPathOnly(actualConfigLocation));
            }
            
            SetLocalSettingsLocation(actualConfigLocation);
        }
    }

    // Any calls to wbGetUserAppDataDirectory must come after we've determined the local settings location.
#if wbUSE_CUSTOM_CONTROLS
    wxString customControlFilename;
    if (cmdParser.Found(wxT("c"), & customControlFilename) && !customControlFilename.IsEmpty())
        m_customControlDefinitionsFilename = customControlFilename;
    else
        m_customControlDefinitionsFilename = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("CustomControls.cst");
#endif

#if wbUSE_CUSTOM_COMMANDS
    m_customCommandDefinitionsFilename = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("CustomCommands.ccm");
    m_customCommandEvents.InitEvents();
#endif

#if wbUSE_INTEGRITY_CHECKER
    GetIntegrityChecker().InitErrors();
    GetIntegrityChecker().LoadFile();
#endif

#if wbUSE_DEFAULTS_PAGE
    /// Initialise global defaults
    InitialiseDefaultSettings();
#endif

    m_elementDescriptions.Initialize();
    wxString elementDefaults = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("ElementDefaults.def");
    m_elementDescriptions.LoadDefaults(elementDefaults);

    wxConfigBase* config = NULL;
    
    if (wxGetApp().GetLocalSettingsMode())
    {
        config = new wxFileConfig(wxEmptyString, wxEmptyString, GetLocalSettingsLocation(), wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    }
    else
    {
        // Don't use new code for now, for compatibility.
#if 0 // def __WXGTK__
        // Can't rely on the default location - use ~/.config
        wxString newConfigPath = FileUtilities::GetAppConfigPath(GetConfigAppName(), true);
        config = new wxFileConfig(wxEmptyString, wxEmptyString, newConfigPath, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
#else
        config = new wxConfig(GetConfigAppName(), _T("Anthemion Software"));
#endif
    }

    config->SetExpandEnvVars(false);

    pmGetProjectManager().SetConfig(config);
    pmGetProjectManager().LoadConfig(* config);

    // Setting this on the command line overrides the config setting
    if (!customControlFilename.IsEmpty())
        m_customControlDefinitionsFilename = customControlFilename;

#ifdef __WXMSW__
    {
        double dpiScale = 1.0;
        wxString dpiScaleStr;
        if (config->Read(wxT("General/Custom display scale"), & dpiScaleStr))
        {
            if (dpiScaleStr == wxT("(auto)"))
            {
                // Leave until OnInit()
            }
            else
            {
                dpiScale = DataUtilities::LocaleIndependentStringToDouble(dpiScaleStr);
            }
        }
        if (dpiScale != 1.0 && (dpiScale >= 0.0 && dpiScale <= 10.0))
        {
            // HiDPI not implemented in DialogBlocks.
            //HiDPI::SetScaleEmulation(dpiScale);

#if !wxCHECK_VERSION(3,0,0)
            wxFont::SetGlobalFontScale(wxRound(dpiScale*100.0));
#endif
        }
    }
#endif

    wxString language;
    pmGetProjectManager().GetConfigValue(wxT("General/Language"), language);

    if (language.IsEmpty())
    {
        language = wxT("English");
        pmGetProjectManager().SetConfigValue(wxT("General/Language"), language);
    }

    // Change the locale if not English and is in the found list of languages.
    // Hm, probably we should still change the locale to English because
    // the default locale may be different for others.
    // OTOH, if we only have UK English, won't this set other aspects of
    // the locale for US users?
    if (/* language != wxT("English") && */ m_languages.Index(language) != wxNOT_FOUND)
    {
        const wxLanguageInfo* info = wxLocale::FindLanguageInfo(language);
        if (info)
        {
            wxLanguage lang = (wxLanguage) info->Language;

#ifndef __WXDEBUG__
            wxLogNull logNull;
#endif
            m_locale.Init(lang);
            m_locale.AddCatalogLookupPathPrefix(GetAppDir());
            m_locale.AddCatalog(wxT("dialogblocks"));
        }
    }

    // Initialise the file system for binary app resources
    {
        wxString appPath = GetAppDir();

        wxString canonicalName;
        if (m_locale.IsOk())
        {
            canonicalName = m_locale.GetCanonicalName();
            if (!canonicalName.IsEmpty())
            {
                wxString appPath = GetAppDir();
                appPath += wxFILE_SEP_PATH;
                appPath += canonicalName;

                if (!wxDirExists(appPath))
                    canonicalName = wxEmptyString;
            }
        }
        wxString resourceArchive = _T("dialogblocks.bin");
        if (!canonicalName.IsEmpty())
        {
            wxString tmpResourceArchive = canonicalName + wxFILE_SEP_PATH + resourceArchive;
            if (wxFileExists(m_appDir + wxFILE_SEP_PATH + tmpResourceArchive))
                resourceArchive = tmpResourceArchive;
        }
        m_appResources.Init(m_appDir, resourceArchive);
    }

#ifdef __WXMAC__
    wxApp::s_macPreferencesMenuItemId = pmID_SETTINGS;
#endif

    // Set up the help controller
#ifdef __WXMSW__
    m_helpController = new wxCHMHelpController;
#else
    m_helpController = new wxHtmlHelpControllerEnh;
#endif

#ifdef __WXMSW__
    wxString helpFilePath(GetLocalizedFile(_T("dialogblocks.chm")));
    wxString helpFilePathDefault(GetFullAppPath(_T("dialogblocks.chm")));
#else
    wxString helpFilePath(GetLocalizedFile(_T("dialogblocks.htb")));
    wxString helpFilePathDefault(GetFullAppPath(_T("dialogblocks.htb")));
#endif

    // Only translate help strings if we have a different help file from
    // the default
    SetTranslateHelp((helpFilePath != helpFilePathDefault));

    m_helpController->Initialize(helpFilePath);

#if wxUSE_TOOLTIPS
    // Set a reasonable delay or tooltips get annoying
    wxToolTip::SetDelay(4000);
#endif

    // Set registration info
    GetShareware().SetNagThreshold(wbNAG_THRESHOLD);
    GetShareware().SetNagInterval(wbNAG_INTERVAL);
    GetShareware().SetPreregistered(wbUSE_PREREGISTERED != 0);

    if (wbEXPIRE_BETA)
    {
        GetShareware().SetExpire(true, wbEXPIRY_DATE);
        // pmGetProjectManager().RefreshTitles();
    }

    // Initialise the edition and feature we use to determine what's available
    // for the current level of registration.
    InitFeatures();

    // See whether we're a registered copy
    {
        wxString userName;
        wxString regKey;
        int useCount = 0;

        pmGetProjectManager().GetConfigValue(_T("General/UserName"), userName);
        pmGetProjectManager().GetConfigValue(_T("General/RegistrationKey"), regKey);
        pmGetProjectManager().GetConfigValue(_T("General/UseCount"), useCount);

#if wbEXPIRE_BETA
        GetShareware().SetExpire(true, wbEXPIRY_DATE);
        if (GetShareware().HasExpired())
        {
            wxMessageBox(_("Sorry, this DialogBlocks beta has expired.\nPlease download a fresh copy from http://www.dialogblocks.com."), _("DialogBlocks Beta Expiry"), wxICON_INFORMATION|wxOK);
#if wbUSE_IPC
            delete m_server;
            m_server = NULL;
#endif
            return false;
        }
#endif
#if wbUSE_PREREGISTERED
        GetShareware().SetRegistrationLevel(wbEDITION_HB_BUNDLE_STANDARD_2012);
        GetShareware().SetRegistered(true);
#else

        // New method
        if (!GetShareware().Register(userName, regKey))
        {
            GetShareware().SetRegistrationLevel(wbEDITION_DEMO);
#if wbUSE_PERSONAL_EDITION
            userName = _("DialogBlocks Personal Edition User");
            regKey = wxGetApp().GetShareware().GenRegistrationKey(userName, wbREG_STRING_PERSONAL);
            pmGetProjectManager().SetConfigValue(_T("General/UserName"), userName);
            pmGetProjectManager().SetConfigValue(_T("General/RegistrationKey"), regKey);
            if (GetShareware().Register(wbREG_STRING_PERSONAL, userName, regKey))
            {
                GetShareware().SetRegistrationLevel(wbEDITION_PERSONAL_EDITION);
            }
            pmGetProjectManager().GetConfig()->Flush();
#endif
        }
#endif

        GetShareware().SetUseCount(useCount);
    }

    // Add project manager resources (icons, bitmaps)
    AddResources();

    // Add the document templates relevant to this application
    AddTemplates();

#if wbUSE_CONFIGURATION
    // Init paths
    m_paths.Init();
#endif

#if wbUSE_EDITOR_SETTINGS
    // Initialise editor settings
    GetEditorSettings().Initialise();

    GetEditorSettings().LoadStyles(wxT("Editor"), * pmGetProjectManager().GetConfig());
#endif

#if wbUSE_CUSTOM_CONTROLS
    m_customControlDefinitions.LoadDefinitions(m_customControlDefinitionsFilename);
#endif

#if wbUSE_CUSTOM_COMMANDS
    m_customCommandDefinitions.LoadDefinitions(m_customCommandDefinitionsFilename);
#endif

#if wbUSE_SNIPPETS
     InitializeSnippets();
#endif

#ifndef __WXMSW__
     CopyApplicationData();
#endif

#ifdef __WXMSW__
    wxIcon icon(wxT("dialogblocks"));
#else
    wxIcon icon(dialogblocks32x32_xpm);
#endif
    wxSystemOptions::SetOption(wxT("msw.remap"), 0);

#if !wxCHECK_VERSION(2,9,0)
    wxSystemOptions::SetOption(wxT("msw.notebook.themed-background"), 0);
#endif

    // Works around gtk-qt bug in 2.8.7 and above
    wxSystemOptions::SetOption(wxT("gtk.window.force-background-colour"), 1);

    // For Mac: use generic list control since native one is messed up in Error window;
    // contents is drawn too far down.
    wxSystemOptions::SetOption(wxT("mac.listctrl.always_use_generic"), 1);
#if 0
    wxSystemOptions::SetOption(wxT("msw.window.no-clip-children"), 1);
#endif

    // All seems to work OK on 2.9 without this, but with this, doesn't paint properly.
#if !wxCHECK_VERSION(2,9,0)
    wxSystemOptions::SetOption(wxT("msw.staticbitmap.htclient"), 1);
    wxSystemOptions::SetOption(wxT("msw.staticbox.htclient"), 1);

    // Required to allow painting around controls in a static box
    wxSystemOptions::SetOption(wxT("msw.staticbox.optimized-paint"), 0);
#endif

    // Suppress fancy toolbar on Vista - doesn't play very well with wxAUI
    // Hm. Doesn't look particularly good either way.
    // wxSystemOptions::SetOption(wxT("msw.toolbar.notheme"), 1);

    pmFrame* frame = pmGetProjectManager().CreateMainFrame(-1, _T("DialogBlocks"), icon,
        wxDEFAULT_FRAME_STYLE|wxCLIP_CHILDREN|wxNO_FULL_REPAINT_ON_RESIZE);

    SetTopWindow(frame);

    // Create major windows: tree view, search window etc.
    m_projectManager->CreateMainFrameElements(frame, pmUI_PROJECT_TAB
#if wbUSE_NESTED_NOTEBOOKS && wbUSE_SUPPORT_WINDOW && wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
        |pmUI_CLIENT_AREA_NOTEBOOK
#endif
#if wbUSE_CONFIGURATION
        |pmUI_OUTPUT_WINDOW
#endif
        );

#if wbUSE_ELEMENT_CHOOSER_PANEL
    m_elementSelectorPanel = new wbElementSelectionPanel(m_projectManager->GetWorkspaceWindow(), wxID_ANY);
    m_projectManager->GetWorkspaceWindow()->AddPage(m_elementSelectorPanel, _("Elements"));

    // The next two lines are necessary for wxOSX/Cocoa 3.x, or 2nd page is selected.
    m_projectManager->GetWorkspaceWindow()->SetSelection(0);
    m_projectManager->GetWorkspaceWindow()->GetPage(0)->SetFocus();
#endif

#if 0 // wxUSE_DISPLAY
    if (wxDisplay::GetCount() > 1)
    {
        // Set the maximum permissable size to the combined monitor area
        wxRect rect;
        size_t i;
        for (i = 0; i < wxDisplay::GetCount(); i++)
        {
            wxDisplay display(i);
            wxRect r(display.GetClientArea());
            rect = rect.Union(r);
        }
        frame->SetSizeHints(wxDefaultSize, rect.GetSize());
    }
#endif

    // On Mac, the size appears to change in CreateMainFrameElements
    frame->SetSize(pmGetProjectManager().GetMainWindowRect().GetSize());

    // wxLogDebug(wxT("Frame size (1) %d, %d"), frame->GetSize().x, frame->GetSize().y);

#if 0 // wbUSE_NON_TABBED_HELP
    // If we're not creating a tabbed client area, Guidelib doesn't
    // add the pane itself, so do it here.
    // Actually, it does now.
    pmGetProjectManager().GetAuiManager().AddPane(frame->GetMultiDocumentContainerWindow(),
        wxAuiPaneInfo().Name(wxT("Client Area")).
        CentrePane().PaneBorder(false).CaptionVisible(false));
#endif

#if wbUSE_NON_TABBED_HELP
    m_embeddedHelpController = new wxHtmlHelpControllerEnh;
    wxHtmlHelpWindowEnh* helpWindow = new wxHtmlHelpWindowEnh;
    m_embeddedHelpWindow = helpWindow;
    m_embeddedHelpWindow->SetController(m_embeddedHelpController);
    m_embeddedHelpController->SetHelpWindow(helpWindow);
    m_embeddedHelpController->UseConfig(pmGetProjectManager().GetConfig(), wxT("EmbeddedHelp"));

    helpWindow->Create(frame,
        -1, wxDefaultPosition, wxSize(600, 100), wxTAB_TRAVERSAL|wxNO_BORDER, wxHF_DEFAULT_STYLE|wxHF_OPEN_FILES);
    m_projectManager->GetAuiManager().AddPane(m_embeddedHelpWindow, wxAuiPaneInfo().Name(wxT("Bookshelf")).
        Right().Dockable().PaneBorder(true).CloseButton(true).CaptionVisible(true).Caption(_("Bookshelf")).Movable(true).
        MinimizeButton().MaximizeButton().PinButton().MinSize(200, 100).FloatingSize(500, 600).BestSize(550, 100).Show(false));

    pmGetProjectManager().GetAuiManager().Update();
#endif

#if pmUSE_AUI
    m_defaultPerspective = pmGetProjectManager().GetAuiManager().SavePerspective();

    wxString perspective;
    if (pmGetProjectManager().GetConfigValue(_T("Windows/Perspective"), perspective))
    {
        if (!perspective.IsEmpty())
        {
            // Only load the perspective if we have ALL currently existing panes, else
            // we may force layout to exclude any new panes, causing windows to mysteriously
            // disappear.
            wxArrayString allPanes;
            allPanes.Add(wxT("Output"));
            allPanes.Add(wxT("Workspace"));
            allPanes.Add(wxT("Client Area"));
#if wbUSE_NON_TABBED_HELP
            allPanes.Add(wxT("Bookshelf"));
#endif

            wxArrayString obsoletePanes;
            obsoletePanes.Add(wxT("Main Toolbar"));

            size_t i;
            for (i = 0; i < allPanes.GetCount(); i++)
            {
                if (perspective.Find(allPanes[i] + wxT(";")) == wxNOT_FOUND)
                {
                    pmGetProjectManager().SetConfigValue(_T("Windows/Perspective"), wxString());
                    perspective = wxEmptyString;
                    break;
                }
            }
            for (i = 0; i < obsoletePanes.GetCount(); i++)
            {
                if (perspective.Find(obsoletePanes[i] + wxT(";")) != wxNOT_FOUND)
                {
                    pmGetProjectManager().SetConfigValue(_T("Windows/Perspective"), wxString());
                    perspective = wxEmptyString;
                    break;
                }
            }
        }
        if (!perspective.IsEmpty())
        {
            pmGetProjectManager().GetAuiManager().LoadPerspective(perspective);
            //frame->ResizeToolBar();
        }
    }
#endif

    bool showStatusBar = true;
    pmGetProjectManager().GetConfig()->Read(_T("General/ShowStatusBar"), & showStatusBar);
    if (showStatusBar)
        frame->CreateStatusBar(2);

#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP

    m_embeddedHelpController = new wxHtmlHelpController;
    m_embeddedHelpWindow = new wxHtmlHelpWindow;
    m_embeddedHelpWindow->SetController(m_embeddedHelpController);
    m_embeddedHelpController->SetHelpWindow(m_embeddedHelpWindow);
    m_embeddedHelpController->UseConfig(pmGetProjectManager().GetConfig(), wxT("EmbeddedHelp"));

    m_embeddedHelpWindow->Create(frame->GetClientAreaNotebook(),
        -1, wxDefaultPosition, wxSize(600, 100), wxTAB_TRAVERSAL|wxNO_BORDER, wxHF_DEFAULT_STYLE|wxHF_OPEN_FILES);

//    pageNumber ++;

#ifdef __WXMAC__
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    frame->GetClientAreaNotebook()->SetFont(normalFont);
#endif

    frame->GetClientAreaNotebook()->AddPage(m_embeddedHelpWindow, _("Reference"), false);
//    if (useImages)
//        frame->GetClientAreaNotebook()->SetPageImage(pageNumber, 8);

    if (m_embeddedHelpWindow->GetToolBar())
         wxSetWindowToNotebookColour(m_embeddedHelpWindow->GetToolBar());

#if 0 // defined(__WXMSW__) && !wxCHECK_VERSION_FULL(2,5,3,3)
    if (wxWinXPThemesEnabled())
    {
#if wxCHECK_VERSION(2,5,0)
        wxColour backColour = frame->GetClientAreaNotebook()->GetThemeBackgroundColour();
#else
        wxColour backColour = wxNotebookGetThemeBackgroundColour(frame->GetClientAreaNotebook());
#endif
        if (m_embeddedHelpWindow->GetToolBar())
            m_embeddedHelpWindow->GetToolBar()->SetBackgroundColour(backColour);
    }
#endif

#endif

#if wbUSE_BUILT_IN_HELP
    bool loadHelpOnDemand = false;
    pmGetProjectManager().GetConfigValue(_T("General/LoadHelpOnDemand"), loadHelpOnDemand);
    if (!loadHelpOnDemand)
        InitReference();
#endif

#if wbUSE_SUPPORT_WINDOW && !wbUSE_NON_TABBED_HELP

#if wbUSE_SUPPORT_BROWSER
    bool useBrowserInSupportWindow = true;
    pmGetProjectManager().GetConfigValue(_T("General/UseWebBrowser"), useBrowserInSupportWindow);

    int supportWindowBorderStyle = 0;
#ifdef __WXMAC__
    supportWindowBorderStyle = wxSUNKEN_BORDER;
#else
    supportWindowBorderStyle = wxNO_BORDER;
#endif

    if (useBrowserInSupportWindow)
    {
        m_supportBrowserWindow = new wbSupportBrowserWindow(frame->GetClientAreaNotebook(),
            -1, wxDefaultPosition, wxSize(200, 100), wxTAB_TRAVERSAL|supportWindowBorderStyle);
        m_supportBrowserWindow->CreateWindows();
        m_supportBrowserWindow->AddQuickLinks();
        m_supportBrowserWindow->LoadInitialPage();
        frame->GetClientAreaNotebook()->AddPage(m_supportBrowserWindow, _("Support"), false);
        m_supportBrowserWindow->SetHelpText(_("The support window provides links to help on wxWidgets and DialogBlocks."));
    }
    else
#endif
    {
        m_supportHtmlWindow = new wbSupportHtmlWindow(frame->GetClientAreaNotebook(),
            -1, wxDefaultPosition, wxSize(200, 100), wxNO_BORDER);
        frame->GetClientAreaNotebook()->AddPage(m_supportHtmlWindow, _("Support"), false);
        m_supportHtmlWindow->SetHelpText(_("The support window provides links to help on wxWidgets and DialogBlocks."));
    }

#endif

    // Install the drop target
    m_projectManager->GetTreeCtrl()->SetDropTarget(new wbTreeCtrlTarget(m_projectManager->GetTreeCtrl()));

    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));

    {
        bool showOutline = true;

        pmGetProjectManager().GetConfigValue(_T("General/ShowProjectOutline"), showOutline);
        if (!showOutline && dialogModule)
        {
            dialogModule->ShowProjectOutlineWindow(false);
        }

#if wbUSE_CONFIGURATION
        bool showOutput = true;

        pmGetProjectManager().GetConfigValue(_T("General/ShowOutputWindow"), showOutput);
        if (!showOutput && dialogModule)
        {
            dialogModule->ShowOutputWindow(false);
        }
#endif
    }

    // Load the file history. This has to be done AFTER the
    // main frame has been created, so that the items
    // will get appended to the file menu.
    {
        pmGetProjectManager().GetConfig()->SetPath(_T("FileHistory/"));
        pmGetProjectManager().GetFileHistory().Load(* pmGetProjectManager().GetConfig());
        pmGetProjectManager().GetConfig()->SetPath(_T("/"));
    }

    m_projectManager->InitializeRoot();
    m_projectManager->DisplayDocument(m_projectManager->GetRootNode());

    wxString localeStr = wxLocale::GetSystemEncodingName();

#if wbUSE_NON_TABBED_HELP
    if (pmGetProjectManager().GetAuiManager().GetPane(wxT("Bookshelf")).IsShown())
        InitReference();
#endif

    bool recoveredFiles = CheckAutoSaveRecovery();

    if (!cmdFilename.IsEmpty())
    {
        if (!wxFileName(cmdFilename).IsAbsolute())
            cmdFilename = currentDir + wxFILE_SEP_PATH + cmdFilename;
        const bool opened = OpenProjectFile(cmdFilename);
        if (m_nonInteractive)
        {
            if (opened && (generateFullXRC || generateCPP || generateMakefiles))
            {
                int flags = 0;

                if (generateFullXRC)
                    flags |= wbREGENERATE_PROJECT_XRC;

                if (generateCPP)
                    flags |= wbREGENERATE_CPP|wbREGENERATE_INDIVIDUAL_XRC;

                if (generateMakefiles)
                    flags |= wbREGENERATE_MAKEFILES;

                if (overwriteCode)
                    flags |= wbREGENERATE_FULL_REGENERATE;

                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                if (dialogModule)
                    dialogModule->Regenerate(flags);
            }

            //OnExit();
            return false;
        }
    }
    else
    {
#if wxCHECK_VERSION(2,5,3) && !pmUSE_AUI
        // Reduce flicker by updating the splitter pane sizes before the
        // frame is shown
        wxSizeEvent sizeEvent(GetTopWindow()->GetSize(), GetTopWindow()->GetId());
        GetTopWindow()->ProcessEvent(sizeEvent);

        pmGetProjectManager().GetTopLevelSplitterWindow()->UpdateSize();
        pmGetProjectManager().GetSplitterWindow()->UpdateSize();
#endif

        GetTopWindow()->Show(true);
        GetTopWindow()->Update();

        bool showWelcomeDialog = false;
        pmGetProjectManager().GetConfigValue(_T("General/ShowWelcomeDialog"), showWelcomeDialog);

        bool loadLastProjects = false;
        pmGetProjectManager().GetConfigValue(_T("General/LoadLastProject"), loadLastProjects);

        bool viewMultipleProjects = false;
        pmGetProjectManager().GetConfigValue(_T("General/ViewMultipleProjects"), viewMultipleProjects);

        // Run initial setup wizard if necessary
        long lastVer = pmGetProjectManager().GetConfigValueLong(_T("General/SetupWizardRunLastVersion"));
        if (lastVer == 0)
        {
            dialogModule->RunSetupWizard(GetTopWindow());
        }

        if (showWelcomeDialog)
        {
            wbWelcomeDialog dialog(frame, -1, _("Welcome to DialogBlocks"));
            int retCode = dialog.ShowModal();
            switch (retCode)
            {
            case wbID_WELCOME_OPEN:
                {
                    OpenProjectFile();
                    break;
                }
            case wbID_WELCOME_LAST:
                {
                    // Load the files that were last loaded
                    if (!GetProjectManager().LoadProjects())
                        GetProjectManager().LoadLastProject();
                    break;
                }
            case wbID_WELCOME_NEW:
                {
                    wbAppModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbAppModule)), wbAppModule);
                    if (module)
                    {
                        module->NewProject();
                    }
                    break;
                }
            case wbID_WELCOME_SAMPLE:
                {
                    wxString sampleFilename = wbGetDocumentDirectory() + wxT("/DialogBlocks Samples/Elements/Elements.pjd");
#ifdef __WXMSW__
                    sampleFilename.Replace(_T("/"), _T("\\"));
#endif
                    if (!wxFileExists(sampleFilename))
                        sampleFilename = GetFullAppPath(wbSAMPLE_FILENAME);
                    GetProjectManager().Open(sampleFilename);
                    break;
                }
            }
        }
        else
        {
            if (loadLastProjects && !recoveredFiles)
            {
                // Load the files that were last loaded
                GetProjectManager().LoadProjects();
            }
        }
    }

    GetTopWindow()->Show(true);

#ifdef __WXMAC__
    wxMenuItem* quitItem = frame->GetMenuBar()->FindItem(wxID_EXIT);
    if (quitItem)
        quitItem->UpdateItemStatus();
#endif

    return true;
}

// Copy samples
bool wbApp::CopyApplicationData()
{
    // Copy samples
    wxString sourceSamplesDir = GetFullAppPath(wxString(wxT("Samples")));

    // Not necessary for Windows since the sample is copied by the installer.
#if defined(__WXGTK__) || defined(__WXMAC__)
    wxString documentDir = wbGetDocumentDirectory();
    wxString dbSamplesDir = documentDir + wxT("/DialogBlocks Samples");
    if (!FileUtilities::DirExists(dbSamplesDir))
    {
        FileUtilities::MkDirRecursively(dbSamplesDir);
    }
    // Only copy those samples that don't exist, to save time.
    if (FileUtilities::DirExists(dbSamplesDir))
    {
        FileUtilities::CopyDir(sourceSamplesDir, dbSamplesDir, true /* only if doesn't exist */, wxT("*"), wxDIR_FILES|wxDIR_DIRS);
    }
#endif

    return true;
}

int wbApp::OnExit(void)
{
#if wbUSE_DEFAULTS_PAGE
    SaveDefaultSettings();
#endif

#if wbUSE_INTEGRITY_CHECKER
    GetIntegrityChecker().SaveFile();
#endif

    wxString elementDefaults = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("ElementDefaults.def");
    m_elementDescriptions.SaveDefaults(elementDefaults);

    GetProjectManager().DeleteTemporaryFiles();

    // Clean up auto-save information
    // Don't do this if there is another DB instance
    if (!GetSingleInstanceChecker()->IsAnotherRunning())
        wxGetApp().GetAutoSave().ClearAllAutoSaveInfo(wxT("AutoSaveFiles"), * GetProjectManager().GetConfig());

    // Save the file history
    pmGetProjectManager().SaveConfig(* pmGetProjectManager().GetConfig());
    pmGetProjectManager().GetConfig()->SetPath(_T("FileHistory/"));
    pmGetProjectManager().GetFileHistory().Save(* pmGetProjectManager().GetConfig());
    pmGetProjectManager().GetConfig()->SetPath(_T("/"));
#if wbUSE_EDITOR_SETTINGS
    GetEditorSettings().SaveStyles(wxT("Editor"), * pmGetProjectManager().GetConfig());
#endif

    m_projectManager->Cleanup();

#if wbUSE_BUILT_IN_HELP
    if (m_embeddedHelpController)
    {
        m_embeddedHelpController->SetHelpWindow(NULL);
        delete m_embeddedHelpController;
    }
#endif

    delete m_projectManager;
    m_projectManager = NULL;

#if wbUSE_IPC
    if (m_server)
    {
        delete m_server;
        m_server = NULL;
    }
#endif

    // Don't clear data from clipboard, flush instead
    // to leave the data on the clipboard.
    wxTheClipboard->Flush();

    delete m_singleInstanceChecker;
    m_singleInstanceChecker = NULL;

#if wbUSE_UPDATE_CHECKING

    // Upgrade the application if we downloaded an update before quitting.
#ifdef __WXMSW__
    if (!m_setupToRunOnExit.IsEmpty() && wxFileExists(m_setupToRunOnExit))
    {
        wxString installerApp = GetAppDir() + wxFILE_SEP_PATH + wxT("dialogblocks_launcher.exe");
        wxString fullCmdLine = wxT("\"") + installerApp + wxT("\"");
        if (wxFileExists(installerApp))
        {
            // Find the uninstaller, if any
            wxString uninstaller = GetAppDir() + wxFILE_SEP_PATH + wxT("unins000.exe");
            if (wxFileExists(uninstaller))
                fullCmdLine << wxT(" \"") << uninstaller << wxT("+/SUPPRESSMSGBOXES+/SILENT\"");
                // fullCmdLine << wxT(" \"") << uninstaller << wxT(" /SUPPRESSMSGBOXES /SILENT\"");

            fullCmdLine << wxT(" \"") << m_setupToRunOnExit << wxT("\"");

            // Run command asynchronously
            wxExecute(fullCmdLine);
        }
    }
#elif defined(__WXMAC__)
    if (!m_setupToRunOnExit.IsEmpty() && wxFileExists(m_setupToRunOnExit))
    {
        wxExecute(wxT("open ") + m_setupToRunOnExit);
    }
#endif

#endif

    if (gs_logFile)
    {
        wxLog::SetActiveTarget(new wxLogStderr);
        fclose(gs_logFile);
        gs_logFile = NULL;
    }

    return 0;
}

#if wbUSE_DEBUGREPORT
void wbApp::OnFatalException()
{
    GenerateReport();
}

/// Generate a debug report
void wbApp::GenerateReport()
{
    wxDebugReportCompress *report = new wxDebugReportCompress;

    // add all standard files: currently this means just a minidump and an
    // XML file with system info and stack trace
    report->AddAll(wxDebugReport::Context_Exception);

    wxString furtherInfo;
    furtherInfo << wxString::Format(wxT("DialogBlocks Version %.2f"), dbVERSION_NUMBER);
#ifdef wxUSE_UNICODE
    furtherInfo << wxT(" (Unicode)");
#else
    furtherInfo << wxT(" (Ansi)");
#endif
    wxString date(wxString::FromAscii(__DATE__));
    wxString userName = wxGetApp().GetShareware().GetUserName();

    furtherInfo << wxT(" built ") << date << wxT("\n");
    furtherInfo << wxT("User: ") << userName;
    furtherInfo << wxT("\n");

    report->AddText(wxT("info.txt"), furtherInfo, wxT("further information"));

    // calling Show() is not mandatory, but is more polite
    if ( AnthemionDebugReportPreview().Show(*report) )
    {
        if ( report->Process() )
        {
#if defined(__WXMSW__)
            wxString messageSubject = wxT("DialogBlocks Bug Report");
            wxString emailAddress = wxT("support@anthemion.co.uk");
            wxString messageBody = wxT("This is an automatically generated bug report, for DialogBlocks version ");
            messageBody << wxString::Format(wxT("%.2f.%d"), dbVERSION_NUMBER, dbVERSION_NUMBER_BUILD);
#if wxUSE_UNICODE
            messageBody << wxT(" (Unicode)");
#endif
            messageBody << wxT(".\n");

            wxString attachmentFilename = report->GetCompressedFileName();

            wxMapiSession session;
            wxMapiMessage message(messageSubject, emailAddress, messageBody, attachmentFilename, wxFileNameFromPath(attachmentFilename));

            bool reportSent = false;
            if (session.MapiInstalled())
            {
                wxString loginName(wxGetUserName());
                if (session.Logon(loginName))
                {
                    if (session.Send(message))
                    {
                        // Done
                        reportSent = true;
                    }
                }
            }
            if (!reportSent)
            {
                FileUtilities::ExploreFolder(wxPathOnly(attachmentFilename));
            }
#else
            FileUtilities::ExploreFolder(wxPathOnly(attachmentFilename));
#endif

            report->Reset();
        }
    }
    //else: user cancelled the report

    delete report;
}
#endif


#if wbUSE_BUILT_IN_HELP
static bool s_ReferenceInitialised = false;

bool wbApp::ReferenceInitialised() const
{
    return s_ReferenceInitialised ;
}

void wbApp::InitReference()
{
    if (s_ReferenceInitialised)
        return;

    s_ReferenceInitialised = true;

    wxArrayString books;

    if (pmGetProjectManager().GetConfig())
    {

        wxString filename;
        if (pmGetProjectManager().GetConfigValue(wxT("Files/FrameworkHelpFile"), filename) && !filename.IsEmpty())
        {
            if (!wxIsAbsolutePath(filename))
            {
                filename = GetAppDir() + wxFILE_SEP_PATH + filename;
                wxFileName fn(filename);
                fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
                filename = fn.GetFullPath();
            }

            // We might be upgrading and using a new default manual
            if (!wxFileExists(filename))
            {
                filename = GetAppDir() + wxFILE_SEP_PATH + wbDEFAULT_WXWIDGETS_MANUAL;
                wxFileName fn(filename);
                fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
                filename = fn.GetFullPath();
            }

            if (wxFileExists(filename))
                books.Add(filename);
        }
        wxString extraFiles;
        if (pmGetProjectManager().GetConfigValue(wxT("Files/ExtraHelpFiles"), extraFiles))
        {
            wxStringTokenizer tkz(extraFiles, wxT(",;"));
            while (tkz.HasMoreTokens())
            {
                wxString f = tkz.GetNextToken();
                if (!wxIsAbsolutePath(f))
                {
                    f = GetAppDir() + wxFILE_SEP_PATH + f;
                    wxFileName fn(f);
                    fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
                    f = fn.GetFullPath();
                }
                if (wxFileExists(f))
                    books.Add(f);
            }
        }
    }

    // Look for other manuals in the DialogBlocks directory
    wxDir dir(GetAppDir());

    if ( dir.IsOpened() )
    {
        wxString filename;

        bool cont = dir.GetFirst(&filename, wxT("*.htb"));
        while ( cont )
        {
            wxString path = GetFullAppPath(filename);
            if (wxFileExists(path))
                books.Add(path);

            cont = dir.GetNext(&filename);
        }
    }

    if (books.GetCount() > 0)
    {
        // Note: if this also has wxPD_APP_MODAL, or there is a non-NULL parent,
        // then wxGTK causes the focus to be lost until the app is killed.
        // There must be an interaction between child windows being changed after
        // the parent has been disabled.

        int style = wxPD_AUTO_HIDE;
        wxWindow* parent = NULL;
        wxProgressDialog dialog(_("Loading Manuals"), _("Please wait, loading manuals..."),
                                books.GetCount(), parent, style);

        size_t i;
        for (i = 0; i < books.GetCount(); i++)
        {
            wxString book(books[i]);
            wxString shortName(wxFileNameFromPath(book));
            dialog.Update(i, wxString::Format(_("Please wait, loading %s (%d of %d)..."), shortName.c_str(), (i+1), (int) books.GetCount()));
            m_embeddedHelpController->AddBook(book);
        }
        dialog.Show(false);
    }
}
#endif

// Add the document templates for this application
void wbApp::AddTemplates()
{
    pmGetProjectManager().SetResourcePrefix(wxT("dialogblocks.bin#zip:"));

    // Dialog document
    pmGetProjectManager().AddTemplate(new wbDialogTemplate(
        CLASSINFO(wbDialogDocument),
        CLASSINFO(wbDialogView),
        _T("Dialog"),
        _T("dialog-document"),
        _T("txt")));

    // Dialog control document
    pmGetProjectManager().AddTemplate(new wbDialogControlTemplate(
        CLASSINFO(wbDialogControlDocument),
        NULL,
        _T("Control"),
        _T("dialog-control-document"),
        _T("")));

#if wbUSE_SOURCEEDITOR
    // Source file
    pmGetProjectManager().AddTemplate(new wbSourceEditorTemplate(
        CLASSINFO(wbSourceEditorDocument),
        CLASSINFO(wbSourceEditorView),
        _T("Source file"),
        _T("source-editor-document"),
        _T("cpp")));

#endif

    // Text note
    pmGetProjectManager().AddTemplate(new pmTextNoteTemplate(
        CLASSINFO(pmTextNoteDocument),
        CLASSINFO(pmTextNoteView),
        _T("Text note"),
        _T("text-document"),
        _T("txt")));

#if 0
    // Folder note
    pmGetProjectManager().AddTemplate(new pmDocumentTemplate(
        CLASSINFO(pmTextFolderDocument),
        CLASSINFO(pmTextFolderView),
        _T("Folder"),
        _T("text-folder-document"),
        _T("txt")));
#endif

    pmHTMLFolderTemplate* folderTemplate;
    pmGetProjectManager().AddTemplate((folderTemplate = new pmHTMLFolderTemplate(
        CLASSINFO(pmHTMLFolderDocument),
        CLASSINFO(pmHTMLFolderView),
        _T("Folder"),
        _T("html-folder-document"),
        _T(""),
        true)));

    // Image document
    pmImageNoteTemplate* templ ;
    pmGetProjectManager().AddTemplate((templ = new pmImageNoteTemplate(
        CLASSINFO(pmImageNoteDocument),
        CLASSINFO(pmImageNoteView),
        _T("Image document"),
        _T("image-document"),
        _T("dim"))));
    templ->SetUseFileNameAsTitle(false);

    // Shortcut document
    pmGetProjectManager().AddTemplate(new pmShortcutTemplate(
        CLASSINFO(pmShortcutDocument),
        CLASSINFO(pmShortcutView),
        _("Shortcut document"),
        _T("shortcut-document"),
        _T("sct")));

    // HTML view-only document
    pmGetProjectManager().AddTemplate(new pmHTMLTemplate(
        CLASSINFO(pmHTMLDocument),
        CLASSINFO(pmHTMLView),
        _T("HTML information document"),
        _T("html-document"),
        _T("htn"),
        false));

    // HTML. non-persistant view-only document
    pmGetProjectManager().AddTemplate(new pmHTMLTemplate(
        CLASSINFO(pmHTMLDocumentNonPersistent),
        CLASSINFO(pmHTMLView),
        _T("HTML information document"),
        _T("html-document"),
        _T(""),
        false));

    // pmRootDocument can't be explicitly created by the user
    pmHTMLFolderTemplate* rootTemplate;
    pmGetProjectManager().AddTemplate((rootTemplate = new pmHTMLFolderTemplate(
        CLASSINFO(pmRootDocument),
        CLASSINFO(pmRootView),
       _T("Root node"),
        _T("root-document"),
        _T(""),
        false)));

    // pmProjectRootNode can't be explicitly created by the user
    pmHTMLFolderTemplate* projectTemplate;
    pmGetProjectManager().AddTemplate((projectTemplate = new pmHTMLFolderTemplate(
        CLASSINFO(pmProjectRootNode),
        CLASSINFO(pmRootView),
        _T("Project Root node"),
        _T("project-root-document"),
        _T(""),
        false)));

    wxString bodyString = wbGetSystemColoursBodyTag();

    wxSetWorkingDirectory(pmGetProjectManager().GetAppDir());
    wxString rootHtmlText;
    GetAppResources().LoadTextResource(rootHtmlText, wxT("root.htm"));
    rootHtmlText.Replace(wxT("<body>"), bodyString);

    rootTemplate->SetHTMLText(rootHtmlText);
    rootTemplate->SetHtmlBorderStyle(wxNO_BORDER);
    rootTemplate->SetCwd(wxGetApp().GetAppDir());
    rootTemplate->SetVerticalAlignment(pmALIGNMENT_CENTRE);

    wxString projectHtmlText;
    GetAppResources().LoadTextResource(projectHtmlText, wxT("project.htm"));
    projectHtmlText.Replace(wxT("<body>"), bodyString);
    projectTemplate->SetHTMLText(projectHtmlText);
    projectTemplate->SetHtmlBorderStyle(wxNO_BORDER);
    projectTemplate->SetCwd(wxGetApp().GetAppDir());
    projectTemplate->SetVerticalAlignment(pmALIGNMENT_TOP);

    wxString folderHtmlText;
    GetAppResources().LoadTextResource(folderHtmlText, wxT("folder.htm"));
    folderHtmlText.Replace(wxT("<body>"), bodyString);
    folderTemplate->SetHTMLText(folderHtmlText);
    folderTemplate->SetHtmlBorderStyle(wxNO_BORDER);
    folderTemplate->SetCwd(wxGetApp().GetAppDir());
    folderTemplate->SetVerticalAlignment(pmALIGNMENT_TOP);

    // So root data document can be created
    pmGetProjectManager().AddTemplate(new pmDocumentTemplate(
        CLASSINFO(pmDataDocument),
        NULL,
       _T("Data document"),
        _T("data-document"),
        _T(""),
        false));

#if wbUSE_CONFIGURATION
    pmGetProjectManager().AddTemplate(new wbConfigDataTemplate(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T(""),
        _T("config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateGCC(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("GCC"),
        _T("gcc-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateMinGW(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("MinGW"),
        _T("mingw-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateCygwin(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("Cygwin"),
        _T("cygwin-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateVC(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("VC++"),
        _T("vc-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateVCProject(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("VC++ Project"),
        _T("vc-project-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateBCC(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("BC++"),
        _T("bcc-config-data-document"),
        _T("")));

    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateDMC(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("DMC++"),
        _T("dmc-config-data-document"),
        _T("")));
#if 1
    pmGetProjectManager().AddTemplate(new wbConfigDataTemplateWatcom(
        CLASSINFO(wbConfigDataDocument),
        NULL,
       _T("Watcom C++"),
        _T("openwatcom-config-data-document"),
        _T("")));
#endif
#endif
}

/*
 * wxModalHelp
 * A convenience class particularly for use on wxMac,
 * where you can only show modal dialogs from a modal
 * dialog.
 *
 * Use like this:
 *
 * wxModalHelp help(parent, filename, topic);
 *
 * If topic is empty, the help contents is displayed.
 */

// See writerscafe.cpp for a modal help window that saves and restores its dimensions.
class wxModalHelp
{
public:
    wxModalHelp(wxWindow* parent, const wxString& helpFile, const wxString& topic = wxEmptyString,
        int style = wxHF_FLAT_TOOLBAR | wxHF_CONTENTS | wxHF_INDEX | wxHF_SEARCH | wxHF_DIALOG | wxHF_MODAL)
    {
        // Force some mandatory styles
        style |= wxHF_DIALOG | wxHF_MODAL;
        
        wxHtmlHelpControllerEnh controller(style);
        controller.Initialize(helpFile);
        controller.SetParentWindow(parent);
        
        if (topic.IsEmpty())
            controller.DisplayContents();
        else
            controller.DisplaySection(topic);
    }
};

/// Shows help using normal help controller or
/// modal help controller if modalParent is non-NULL
void wbApp::ShowHelp(const wxString& topic, wxWindow* modalParent)
{
    wxString translatedTopic;
    if (!topic.IsEmpty() && GetTranslateHelp())
        translatedTopic = wxGetTranslation(topic);
    else
        translatedTopic = topic;

#if wbUSE_MODAL_HELP
    if (modalParent)
    {
#ifdef __WXMSW__
        wxString helpFilePath(GetLocalizedFile(_T("dialogblocks.chm")));
#else
        wxString helpFilePath(GetLocalizedFile(_T("dialogblocks.htb")));
#endif
        wxModalHelp help(modalParent, helpFilePath, translatedTopic);
    }
    else
#endif
    {
        InitReference();

#if wbUSE_NON_TABBED_HELP
        pmGetProjectManager().GetAuiManager().GetPane(wxT("Bookshelf")).Show();
        pmGetProjectManager().GetAuiManager().Update();
#endif
        if (translatedTopic.IsEmpty())
            GetReferenceHelpController()->DisplayContents();
        else
            GetReferenceHelpController()->DisplaySection(translatedTopic);
    }
}

#ifdef __WXMAC__
void wbApp::MacOpenFile(const wxString& filename)
{
    OpenProjectFile(filename);
}

void wbApp::MacPrintFile(const wxString& filename)
{
    // Not applicable
}

void wbApp::MacNewFile()
{
#if 0
    wbAppModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbAppModule)), wbAppModule);
    if (module)
    {
        module->NewProject();
    }
#endif
}
#endif

// Prepend the current program directory to the name
wxString wbApp::GetFullAppPath(const wxString& filename) const
{
    wxString path(m_appDir);
    if (path.Last() != wxFILE_SEP_PATH && filename[0] != wxFILE_SEP_PATH)
        path += wxFILE_SEP_PATH;
    path += filename;

    return path;
}

// Add image resources for this application
void wbApp::AddResources()
{
    pmGetProjectManager().SetAppTitle(wxT("DialogBlocks"));
    pmGetProjectManager().SetProjectExtension(wxT("pjd"));
    pmGetProjectManager().SetAppURL(wxT("http://www.anthemion.co.uk"));
    pmGetProjectManager().SetAppIcon(wxIcon(book_xpm));

    pmGetProjectManager().AddIcon(wxT("project"), wxIcon(project16x16_xpm));
    pmGetProjectManager().AddIcon(wxT("folder"), wxIcon(folder_icon_xpm));
    pmGetProjectManager().AddIcon(wxT("text"),   wxIcon(helppage_xpm));
    pmGetProjectManager().AddIcon(wxT("shortcut"),wxIcon(shortcut_icon_xpm));
    pmGetProjectManager().AddIcon(wxT("source-editor"),   wxIcon(helppage_xpm));
    pmGetProjectManager().AddIcon(wxT("toplevel"), wxIcon(folder_icon_xpm)); // wxIcon(bluediamond_xpm));
    pmGetProjectManager().AddIcon(wxT("searchtab"), wxIcon(magnify_xpm));
    pmGetProjectManager().AddIcon(wxT("projecttab"), wxIcon(dialogblocks16x16_xpm));
    pmGetProjectManager().AddIcon(wxT("dialog"), wxIcon(dialog_xpm));
    pmGetProjectManager().AddIcon(wxT("wizarddialog"), wxIcon(wizarddialog_xpm));
    pmGetProjectManager().AddIcon(wxT("dialogcontrol"), wxIcon(button_xpm));
    pmGetProjectManager().AddIcon(wxT("sizer"), wxIcon(sizer_xpm));
    pmGetProjectManager().AddIcon(wxT("dialogsfolder"), wxIcon(folder_icon_xpm));
    pmGetProjectManager().AddIcon(wxT("bitmapsfolder"), wxIcon(folder_icon_xpm));
    pmGetProjectManager().AddIcon(wxT("sourcesfolder"), wxIcon(folder_icon_xpm));
    pmGetProjectManager().AddIcon(wxT("image"), wxIcon(easel_xpm));
    pmGetProjectManager().AddIcon(wxT("menu"), wxIcon(menu_xpm));
    pmGetProjectManager().AddIcon(wxT("menubar"), wxIcon(menubar_xpm));
    pmGetProjectManager().AddIcon(wxT("menuitem"), wxIcon(menuitem_xpm));
    pmGetProjectManager().AddIcon(wxT("frame"), wxIcon(frame_xpm));
    pmGetProjectManager().AddIcon(wxT("panel"), wxIcon(panel_xpm));
    pmGetProjectManager().AddIcon(wxT("scrolledwindow"), wxIcon(scrolledwindow_xpm));
    pmGetProjectManager().AddIcon(wxT("splitter"), wxIcon(splitter_xpm));
    pmGetProjectManager().AddIcon(wxT("toolbar"), wxIcon(toolbar_xpm));
    pmGetProjectManager().AddIcon(wxT("auitoolbar"), wxIcon(auitoolbar_xpm));
    pmGetProjectManager().AddIcon(wxT("statusbar"), wxIcon(statusbar_xpm));

    pmGetProjectManager().AddIcon(wxT("bitmapbutton"), wxIcon(bitmapbutton_xpm));
    pmGetProjectManager().AddIcon(wxT("calendar"), wxIcon(calendar_xpm));
    pmGetProjectManager().AddIcon(wxT("checkbox"), wxIcon(checkbox_xpm));
    pmGetProjectManager().AddIcon(wxT("choice"), wxIcon(choice_xpm));
    pmGetProjectManager().AddIcon(wxT("combobox"), wxIcon(combobox_xpm));
    pmGetProjectManager().AddIcon(wxT("contexthelpbutton"), wxIcon(contexthelpbutton_xpm));
    pmGetProjectManager().AddIcon(wxT("foreign"), wxIcon(foreign_xpm));
    pmGetProjectManager().AddIcon(wxT("gauge"), wxIcon(gauge_xpm));
    pmGetProjectManager().AddIcon(wxT("grid"), wxIcon(grid_xpm));
    pmGetProjectManager().AddIcon(wxT("htmlwindow"), wxIcon(htmlwindow_xpm));
    pmGetProjectManager().AddIcon(wxT("listbox"), wxIcon(listbox_xpm));
    pmGetProjectManager().AddIcon(wxT("listctrl"), wxIcon(listctrl_xpm));
    pmGetProjectManager().AddIcon(wxT("notebook"), wxIcon(notebook_xpm));
    pmGetProjectManager().AddIcon(wxT("radiobox"), wxIcon(radiobox_xpm));
    pmGetProjectManager().AddIcon(wxT("radiobutton"), wxIcon(radiobtn_xpm));
    pmGetProjectManager().AddIcon(wxT("scrollbar"), wxIcon(scrolbar_xpm));
    pmGetProjectManager().AddIcon(wxT("slider"), wxIcon(slider_xpm));
    pmGetProjectManager().AddIcon(wxT("spacer"), wxIcon(spacer_xpm));
    pmGetProjectManager().AddIcon(wxT("spinctrl"), wxIcon(spinctrl_xpm));
    pmGetProjectManager().AddIcon(wxT("staticbitmap"), wxIcon(staticbitmap_xpm));
    pmGetProjectManager().AddIcon(wxT("staticbox"), wxIcon(staticbox_xpm));
    pmGetProjectManager().AddIcon(wxT("staticline"), wxIcon(staticline_xpm));
    pmGetProjectManager().AddIcon(wxT("statictext"), wxIcon(statictext_xpm));
    pmGetProjectManager().AddIcon(wxT("textctrl"), wxIcon(textctrl_xpm));
    pmGetProjectManager().AddIcon(wxT("togglebutton"), wxIcon(togglebutton_xpm));
    pmGetProjectManager().AddIcon(wxT("treectrl"), wxIcon(treectrl_xpm));
    pmGetProjectManager().AddIcon(wxT("app"), wxIcon(app_xpm));

    wxBitmap logoBitmap;
    GetAppResources().LoadBitmapResource(logoBitmap, _T("splash.png"), wxBITMAP_TYPE_PNG);
    if (logoBitmap.Ok())
    {
        pmGetProjectManager().SetLogoBitmap(logoBitmap);
    }
}

/// Check if auto-save recovery is necessary
bool wbApp::CheckAutoSaveRecovery()
{
    bool suppressRecovery = pmGetProjectManager().GetConfigValueBool(_T("General/SuppressFileRecoveryForMultipleCopies"));
    if (suppressRecovery && GetSingleInstanceChecker()->IsAnotherRunning())
        return false;

    int recovered = 0;
    wxArrayString filenames, autoSaveFilenames;

    if (GetAutoSave().GetAutoSaveFilesToRecover(wxT("AutoSaveFiles"), * pmGetProjectManager().GetConfig(),
        filenames, autoSaveFilenames))
    {
        GetTopWindow()->Show(true);

        if (GetSingleInstanceChecker()->IsAnotherRunning())
        {
            wxString msg;
            msg.Printf(_("DialogBlocks or the operating system didn't terminate properly last time,\n\
and DialogBlocks has detected one or more auto-save files you may wish to recover.\n\n\
However, another copy of DialogBlocks is running, and so the auto-save files\n\
may belong to the other copy, generating a false warning.\n\
If you are sure you wish to continue with file recovery anyway, press OK,\n\
otherwise press Cancel to ignore the auto-save files."));

            if (wxCANCEL == wxMessageBox(msg, _("DialogBlocks File Recovery"), wxOK|wxCANCEL|wxICON_INFORMATION, wxGetApp().GetTopWindow()))
                return false;
        }

        size_t i;
        for (i = 0; i < filenames.GetCount(); i++)
        {
            wxString filename = filenames[i];
            wxString autoSaveFilename = autoSaveFilenames[i];

            if (wxFileExists(autoSaveFilename))
            {
                wxString fileDateStamp, autoSaveFileDateStamp;
                if (wxFileExists(filename))
                    fileDateStamp = wxFileName(filename).GetModificationTime().Format();
                else
                    fileDateStamp = _("unknown modification time");
                autoSaveFileDateStamp = wxFileName(autoSaveFilename).GetModificationTime().Format();

                wxString msg;
                msg.Printf(_("DialogBlocks or the operating system didn't terminate properly last time,\n\
and DialogBlocks has detected an auto-save file you may wish to recover.\n\n\
The auto-saved file is\n\n\
%s\n\
last modified %s\n\n\
and the file it may replace is:\n\n\
%s\n\
last modified %s\n\n\
Do you wish to replace the old file with the auto-save file?\n\
If you choose Yes, the old file will be available with a .bak extension."),
autoSaveFilename.c_str(), autoSaveFileDateStamp.c_str(), filename.c_str(), fileDateStamp.c_str());

                if (wxYES == wxMessageBox(msg, _("DialogBlocks File Recovery"), wxYES_NO|wxICON_QUESTION, wxGetApp().GetTopWindow()))
                {
                    if (wxFileExists(filename))
                    {
                        wxString destFilename = filename;
                        destFilename += wxT(".bak");
                        wxCopyFile(filename, destFilename);
                    }

                    if (!wxCopyFile(autoSaveFilename, filename))
                    {
                        wxString msg2;
                        msg2.Printf(_("Sorry, could not copy %s to %s.\n\nFile not recovered."), autoSaveFilename.c_str(), filename.c_str());
                        wxMessageBox(msg2, _("DialogBlocks File Recovery"), wxOK|wxICON_INFORMATION, wxGetApp().GetTopWindow());
                    }
                    else
                    {
                        wxRemoveFile(autoSaveFilename);
                        GetAutoSave().ClearAutoSaveInfo(wxT("AutoSaveFiles"), * GetProjectManager().GetConfig(), filename);

                        wxString msg2;
                        msg2.Printf(_("Open %s now?"), filename.c_str());
                        if (wxYES == wxMessageBox(msg2, _("DialogBlocks File Recovery"), wxYES_NO|wxICON_QUESTION, wxGetApp().GetTopWindow()))
                        {
                            GetProjectManager().Open(filename, false);

                            recovered ++;
                        }
                    }
                }
            }
            else
                // Auto-save file has gone, clear this information
                GetAutoSave().ClearAutoSaveInfo(wxT("AutoSaveFiles"), * GetProjectManager().GetConfig(), filename);
        }
    }

    GetProjectManager().GetConfig()->Flush();

    return (recovered > 0);
}

// Show the registration dialog
bool wbApp::Register()
{
    wbAppModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbAppModule)), wbAppModule);
    if (module && (!GetShareware().IsRegistered() ||
                   (wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL)))
    {
        return module->Register();
    }
    else
        return true;
}

/// Show settings dialog.
bool wbApp::ShowSettings(const wxString& page, wxWindow* parent)
{
    if (!parent)
        parent = pmGetProjectManager().GetCurrentFrame();

    pmSettingsDialog dialog(parent, -1, _("Settings"),
        wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER);

    int width = -1, height = -1;
    pmGetProjectManager().GetConfigValue(_T("Windows/SettingsDialogWidth"), width);
    pmGetProjectManager().GetConfigValue(_T("Windows/SettingsDialogHeight"), height);

    wxSize dialogSize = dialog.GetSize();
    if (width != -1 && height != -1 && !wbHasSmallScreen())
    {
        width = wxMax(width, dialogSize.x);
        height = wxMax(height, dialogSize.y);

        dialog.SetSize(width, height);
        dialog.Centre(wxBOTH);
    }

    if (!page.IsEmpty())
        dialog.ShowPath(page);

#if 0 // def __WXGTK__
    if (wbHasSmallScreen())
    {
        wxSize sz = dialog.GetSize();
        sz.y -= 30;
        dialog.SetSizeHints(-1, -1, -1, -1);
        dialog.SetSize(sz);
    }
#endif

    dialog.ShowModal();

    dialogSize = dialog.GetSize();

    pmGetProjectManager().SetConfigValue(_T("Windows/SettingsDialogWidth"), dialogSize.x);
    pmGetProjectManager().SetConfigValue(_T("Windows/SettingsDialogHeight"), dialogSize.y);

    return true;
}

/// Get the full directory where a resource may be contained,
/// for the current language.
wxString wbApp::GetLocalizedAppDir()
{
    wxString appPath = GetAppDir();

    wxString canonicalName;
    if (m_locale.IsOk())
    {
        canonicalName = m_locale.GetCanonicalName();
        if (!canonicalName.IsEmpty())
        {
            appPath += wxFILE_SEP_PATH;
            appPath += canonicalName;

            if (!wxDirExists(appPath))
                appPath = GetAppDir();
        }
    }

    return appPath;
}

/// Add the given filename to the localized app dir.
wxString wbApp::GetLocalizedFile(const wxString& filename, bool checkExists)
{
    wxString appPath = GetLocalizedAppDir();
    wxString localizedFile = appPath + wxFILE_SEP_PATH + filename;

    if (checkExists && !wxFileExists(localizedFile))
        localizedFile = GetFullAppPath(filename);
    return localizedFile;
}

/// Open an XRC or project file
bool wbApp::OpenProjectFile(const wxString& filename)
{
    if (!wxFileExists(filename))
    {
        wxString errMsg;
        errMsg.Printf(_("Could not open %s"), (const wxChar*) filename);

        if (m_nonInteractive)
            wxLogError(wxT("%s"), errMsg.c_str());
        else
            wxMessageBox(errMsg, _("Open File"), wxICON_EXCLAMATION|wxOK, GetTopWindow());
        return false;
    }

    wxString path, name, ext;
    wxFileName::SplitPath(filename, & path, & name, & ext);
    ext.MakeLower();

    bool viewMultipleProjects = false;
    pmGetProjectManager().GetConfigValue(_T("General/ViewMultipleProjects"), viewMultipleProjects);

    if (ext == wxT("xrc"))
    {
        wxString projectFilename = path + wxFILE_SEP_PATH + name + wxT(".pjd");
        if (wxFileExists(projectFilename))
        {
            wxString msg;
            msg.Printf(_("DialogBlocks would like to overwrite %s to create a project file for %s.\nPress Yes to overwrite the existing project file, or No to do nothing."),
                (const wxChar*) projectFilename, (const wxChar*) filename);
            if (wxNO == wxMessageBox(msg, _("Open XRC"), wxICON_QUESTION|wxYES_NO, GetTopWindow()))
            {
                return false;
            }
            else
            {
                // TODO: make configurable
                wxString oldFilename = projectFilename + wxT(".old");
                if (wxFileExists(oldFilename))
                    wxRemoveFile(oldFilename);

                wxRenameFile(projectFilename, oldFilename);
            }
        }
        pmProject* project = pmGetProjectManager().New(projectFilename, !viewMultipleProjects);

        if (!project)
        {
            return false;
        }

        wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
        if (clientData)
        {
#if 0
            // Set copyright, user name
            clientData->m_userName = dialog.m_userName;
            clientData->m_copyright = dialog.m_copyright;
#endif

            clientData->m_generateCPPForXRC = true;
            clientData->m_workingMode = wbWORKING_MODE_XRC;
            clientData->m_xrcFilename = filename;
        }

        // Use a hidden dialog to calculate dialog units,
        // and specify whether we will work in dialog units
        // for all imported dialogs.
        wxDialog dummyDialog(NULL, -1, wxT("Dummy"), wxDefaultPosition);
        bool useDialogUnits = false;
        pmGetProjectManager().GetConfig()->Read(wxT("General/UseDialogUnits"), & useDialogUnits);

        wbXRCImporter importer(& dummyDialog, useDialogUnits) ;

        // TODO: really need to set source encoding before we start creating C++ source!
        if (!importer.Import(clientData->GetDialogsRootNode(), filename))
        {
            project->Close();
            return false;
        }

        wxString fileEncoding = importer.GetFileEncoding();
        if (!fileEncoding.IsEmpty())
        {
            clientData->m_sourceEncoding = fileEncoding;
            clientData->m_xrcEncoding = fileEncoding;
            clientData->m_projectEncoding = fileEncoding;
        }

        project->SetModified(false);

        if (!wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
        {
            Register();
        }

        return true;
    }
    else
    {
        pmProject* project = pmGetProjectManager().Open(filename, !viewMultipleProjects);

        bool success = (NULL != project);

        if (success && !wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
        {
            Register();
        }
        return success;
    }
}

/// Open an XRC or project file, with prompting
bool wbApp::OpenProjectFile()
{
    wxString ext(pmGetProjectManager().GetProjectExtension());
    wxString wildcard = wxString(wxT("Project files (*.")) + ext + wxT(")|*.") + ext;
    wildcard += wxT("|XRC files (*.xrc)|*.xrc|All files (*.*)|*.*");

    wxString path = wxGetApp().GetPaths().GetPath(wxT("DBPROJECTS"));

    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Open Project File"), path, wxEmptyString,
        wildcard, wxFD_OPEN);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString filename = dialog.GetPath();

        wxString projectFilename = filename;
        FileUtilities::StripExtension(projectFilename);
        projectFilename += wxT(".pjd");

        if (pmGetProjectManager().IsProjectFilenameUsed(filename) || pmGetProjectManager().IsProjectFilenameUsed(projectFilename))
        {
            wxMessageBox(_("Sorry, this project is already in use.\nPlease choose another project."), pmGetProjectManager().GetAppTitle(), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        return wxGetApp().OpenProjectFile(filename);
    }
    else
        return false;
}

#if wbUSE_DEFAULTS_PAGE

/*
#define AVAILABLE_CHARSETS \
    _T(":utf-8:iso-8859-1:iso-8859-2:iso-8859-3:iso-8859-4:iso-8859-5")\
    _T(":iso-8859-6:iso-8859-7:iso-8859-8:iso-8859-9:iso-8859-10")\
    _T(":iso-8859-11:iso-8859-12:iso-8859-13:iso-8859-14:iso-8859-15:")\
    _T(":koi8-r:windows-1250:windows-1251:windows-1252:windows-1253:")\
    _T(":windows-1254:windows-1255:windows-1256:windows-1257:")
*/

/// Initialise global defaults
void wbApp::InitialiseDefaultSettings()
{
    // Initialize settings
    m_defaultProperties.SetProperty(wxVariant(true, wxTRANSLATE("Translate strings")));
    m_defaultProperties.SetProperty(wxVariant(true, wxTRANSLATE("Make Unicode strings source-friendly")));
    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Extract strings to separate include file")));
    // m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Convert images to XPM")));

    wxArrayString imageModes;
    imageModes.Add(wxTRANSLATE("Load image from file"));
    imageModes.Add(wxTRANSLATE("If not XPM, convert to XPM"));
    imageModes.Add(wxTRANSLATE("If not XPM, convert to C data"));

    wbProperty* property = new wbProperty(_("The mode for image conversion"), wxVariant(wxT("Load image from file"), wxTRANSLATE("Image mode")),
        wxT("choice"));
    property->SetChoices(imageModes);
    m_defaultProperties.AddProperty(property);

    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Include images inline")));
    m_defaultProperties.SetProperty(wxVariant(true, wxTRANSLATE("Use help text for tooltips")));
    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Use two-step construction")));
    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Use enums for identifiers")));
    // m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Use member variable name for identifier name"))); // global anyway
    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Use identifier prefix")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("Identifier prefix")));
    m_defaultProperties.SetProperty(wxVariant(false, wxTRANSLATE("Use identifier suffix")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("Identifier suffix")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("Target wxWidgets version")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("External symbol filenames")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("Project author")));
    m_defaultProperties.SetProperty(wxVariant(wxEmptyString, wxTRANSLATE("Project copyright")));
    m_defaultProperties.SetProperty(wxVariant(true, wxTRANSLATE("Save as XML")));

    wxArrayString compilerVersions, dummy;
    wbToolDetector::GetVCConfigVersionsAndPaths(compilerVersions, dummy);

    property = new wbProperty(_("The version of VC++ to use for new projects."), wxVariant(wxT("10"), wxTRANSLATE("VC++ version")), wxT("editablechoice"));
    property->SetChoices(compilerVersions);
    m_defaultProperties.AddProperty(property);

    // Experimental
    wxArrayString vcFolderVersions;
    //vcFolderVersions.Add(wxT("14.10.24629"));
    // TODO: add dynamically when we show the dialog.
#if 1
    property = new wbProperty(_("The VC++ command-line tools folder name, e.g. 14.10.24629."), wxVariant(wxT(""), wxTRANSLATE("VC++ tools version")), wxT("editablechoice"));
#else
    property = new wbProperty(_("The VC++ versioned folder name, e.g. 14.10.24629."), wxVariant(wxT(""), wxTRANSLATE("Full VC++ version")), wxT("editablechoice"));
#endif
    property->SetChoices(vcFolderVersions);
    m_defaultProperties.AddProperty(property);
    
    wxArrayString platformFolderVersions;
    // TODO: add dynamically when we show the dialog.
#if 0
    platformFolderVersions.Add(wxT("10.0.14393.0")); // VS 2017
    platformFolderVersions.Add(wxT("10.0.10240.0"));
    platformFolderVersions.Add(wxT("10.0.10150.0"));
    platformFolderVersions.Add(wxT("10.0.10056.0"));
#endif
    property = new wbProperty(_("The platform SDK versioned folder name, e.g. 10.0.14393.0."), wxVariant(wxT(""), wxTRANSLATE("Full Platform SDK version")), wxT("editablechoice"));
    property->SetChoices(platformFolderVersions);
    m_defaultProperties.AddProperty(property);
    
#if 0
    wxStringTokenizer tkn(AVAILABLE_CHARSETS, _T(":"), wxTOKEN_STRTOK);
#endif
    wxArrayString encodings;
    encodings.Add(wxEmptyString);
    encodings.Add(wxT("<System>"));

    AnthemionUI::GetCharacterSetNames(encodings);

#if 0
    while (tkn.HasMoreTokens())
    {
        wxString strToken = tkn.GetNextToken();
        encodings.Add(strToken);
    }
#endif

    property = new wbProperty(_("The encoding for all source files"), wxVariant(wxEmptyString, wxTRANSLATE("Source encoding")),
        wxT("editablechoice"));
    property->SetChoices(encodings);
    m_defaultProperties.AddProperty(property);

    property = new wbProperty(_("The encoding for XRC files"), wxVariant(wxEmptyString, wxTRANSLATE("XRC encoding")),
        wxT("editablechoice"));
    property->SetChoices(encodings);
    m_defaultProperties.AddProperty(property);

    property = new wbProperty(_("The encoding for project files"), wxVariant(wxEmptyString, wxTRANSLATE("Project encoding")),
        wxT("editablechoice"));
    property->SetChoices(encodings);
    m_defaultProperties.AddProperty(property);

    property = new wbProperty(_("The encoding for compiler error messages"), wxVariant(wxEmptyString, wxTRANSLATE("Message encoding")),
        wxT("editablechoice"));
    property->SetChoices(encodings);
    m_defaultProperties.AddProperty(property);

    // Use a string in case we wish to add px/du units later
    m_defaultProperties.AddProperty(new wbProperty(_("The default border size in pixels"), wxVariant(wxT("5"), wxTRANSLATE("Border size"))));

    // Use a string in case we wish to add px/du units later
    m_defaultProperties.AddProperty(new wbProperty(_("The default spacer size in pixels"), wxVariant(wxT("5"), wxTRANSLATE("Spacer size"))));

    wxString filename(wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("GlobalDefaults.def"));
    if (wxFileExists(filename))
    {
        // Map old names to new names
        wxGeneralPurposeStringHashMap hashMap;
        hashMap[wxT("Full VC++ version")] = wxT("VC++ tools version");

        m_defaultProperties.Load(filename, & hashMap);
    }
}

/// Save global defaults
void wbApp::SaveDefaultSettings()
{
    wxString filename(wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("GlobalDefaults.def"));
    m_defaultProperties.Save(filename);
}
#endif

void wbApp::FillToolBarCustomisationManager()
{
    wxToolBarCustomisationInfo* info;

    info = new wxToolBarCustomisationInfo(wxT("Main Toolbar"));

    info->AddButton(wxID_NEW,   wxTRANSLATE("New project"),     _("New"),   wxBitmap(new_large_xpm),    _("Create a new project"));
    info->AddButton(wxID_OPEN,  wxTRANSLATE("Open project"),    _("Open"),  wxBitmap(open_large_xpm),   _("Open a project"));
    info->AddButton(wxID_SAVE,  wxTRANSLATE("Save project"),    _("Save"),  wxBitmap(save_large_xpm),   _("Save the project"));
    info->AddSeparator();
    info->AddButton(wxID_UNDO,  wxTRANSLATE("Undo"),             _("Undo"), wxBitmap(undo_large_xpm),    _("Undo"));
    info->AddButton(wxID_REDO,  wxTRANSLATE("Redo"),             _("Redo"), wxBitmap(redo_large_xpm),    _("Redo"));
    info->AddSeparator();
    info->AddButton(wxID_COPY,  wxTRANSLATE("Copy"),             _("Copy"), wxBitmap(copy_large_xpm),    _("Copy"));
    info->AddButton(wxID_CUT,   wxTRANSLATE("Cut"),              _("Cut"), wxBitmap(cut_large_xpm),      _("Cut"));
    info->AddButton(wxID_PASTE, wxTRANSLATE("Paste"),           _("Paste"), wxBitmap(paste_large_xpm),   _("Paste"));
    info->AddSeparator();
    info->AddButton(pmID_DOC_DEL, wxTRANSLATE("Delete document"), _("Delete"), wxBitmap(delete_large_xpm), _("Delete the active document")).Enable(false);
    info->AddButton(pmID_DOC_LEFT, wxTRANSLATE("Previous document"), _("Left"), wxBitmap(up_large_xpm), _("Previous document")).Enable(false);
    info->AddButton(pmID_DOC_RIGHT, wxTRANSLATE("Next document"), _("Right"), wxBitmap(down_large_xpm), _("Next document")).Enable(false);
    info->AddSeparator();
    info->AddButton(wbID_NEW_ELEMENT, wxTRANSLATE("New element"), _("Element"), wxBitmap(newelement_large_xpm), _("New top-level element"));
    info->AddSeparator();
    info->AddButton(wbID_BUILD_AND_RUN_PROJECT, wxTRANSLATE("Build project"), _("Build"), wxBitmap(play_large_xpm), _("Build and run the project"));
    info->AddButton(pmID_SETTINGS, wxTRANSLATE("Settings"), _("Settings"), wxBitmap(spanner_large_xpm), _("Edit project and global settings"));
    info->AddSeparator();
    info->AddControl(wbID_PLATFORM_SELECTOR, wxTRANSLATE("Platform"), _("Platform"), _("Select a platform"));
    info->AddSeparator();
    info->AddControl(wbID_CONFIG_SELECTOR, wxTRANSLATE("Configuration"), _("Config"), _("Select a configuration"));

#ifndef __WXMAC__
    info->AddSeparator();
    info->AddButton(wxID_CONTEXT_HELP, wxTRANSLATE("Describe"), _("Describe"), wxBitmap(cshelp_large_xpm), _("Describes the window under the pointer"));
#endif

    info->SetUseLabels(!wbHasSmallScreen());
    info->SetCanHaveLabels(true);

    m_toolBarCustomisationManager.Add(info);
}

/// (Re)create the toolbar for the given frame
bool wbApp::RecreateToolBar(wbFrame* frame)
{
    wxToolBarCustomisationInfo* info = wxGetApp().GetToolBarCustomisationManager().Find(wxT("Main Toolbar"));
    if (!info)
        return false;

    long style = wxNO_BORDER | wxTB_FLAT | wxTB_HORIZONTAL;

    if (info->GetUseLabels())
        style |= wxTB_TEXT;

    if (frame->GetToolBar())
    {
        // May be important to respect this ordering when deleting the toolbar,
        // to avoid a crash on Windows. Also, clearing and then adding tools
        // causes separators to go away when the toolbar is created (XP).
        wxToolBar* oldToolBar = frame->GetToolBar();

        frame->SetToolBar(NULL);

        // Crashes in an assert on Mac if we do this
#if 0 // ndef __WXMAC__
        oldToolBar->ClearTools();
#endif
        delete oldToolBar;
        oldToolBar = NULL;
    }

    if (info->IsToolBarEnabled())
    // if (!frame->GetToolBar())
    {
        wxCustomisableToolBar* toolBar = new wxCustomisableToolBar(frame, wxID_ANY, wxDefaultPosition, wxDefaultSize, style);
        toolBar->SetCustomisationName(wxT("Main Toolbar"));
#ifdef __WXMAC__
        // We want small text in the combobox
        toolBar->SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

        frame->SetToolBar(toolBar);

        toolBar->SetHelpText(_("The toolbar gives you easy access to commonly used commands."));
    }

#if 0
    else
    {
        if (oldStyle != style)
        {
            // The ordering of this is important.
            // Do it before clearing tools, because on Windows this
            // tells the implementation to recreate the underlying window
            // which forces the labels to be added - otherwise the visual style will only
            // be switched once or twice (for some reason). On other platforms, things
            // may be very different.
            frame->GetToolBar()->SetWindowStyle(style);
            // changeStyle = true;
            // mustUpdate = true;
        }
        frame->GetToolBar()->ClearTools();
    }
#endif

    wxToolBar* toolBar = frame->GetToolBar();
    if (toolBar)
    {
        toolBar->SetToolBitmapSize(wxSize(24,24));

        // Iterate through the _enabled_ items in the toolbar
        info->Reset(toolBar);
        while (info->GetNextItem())
        {
            const wxToolBarCustomisationInfoItem& item = info->GetCurrentItem();
            if (item.IsButton())
            {
                info->CreateTool();
            }
            else if (item.IsControl())
            {
                if (item.GetId() == wbID_CONFIG_SELECTOR)
                {
                    int configSelectorWidth = 180;
#ifndef __WXMSW__
                    configSelectorWidth += 20;
#endif

                    wbCONFIG_CONTROL_CLASS* configChoice = new wbCONFIG_CONTROL_CLASS(toolBar, wbID_CONFIG_SELECTOR,
#if wbCONFIG_CONTROL_COMBOBOX
                        wxEmptyString,
#endif

                        wxDefaultPosition, wxSize(configSelectorWidth, -1), 0, NULL, wbCONFIG_CONTROL_STYLE);
                    // configChoice->SetWindowVariant(wxWINDOW_VARIANT_SMALL);
                    configChoice->SetToolTip(_("Select the current build configuration."));
                    configChoice->SetHelpText(_("Select the current build configuration."));

                    configChoice->Append(wxT("<None>"));

                    info->CreateTool(configChoice);
                }
                else if (item.GetId() == wbID_PLATFORM_SELECTOR)
                {
#if wbUSE_DIFFERENT_COMBOBOX_FOR_TOOLBAR
                    wxChoice* comboBox = new wxChoice(toolBar, wbID_PLATFORM_SELECTOR, wxDefaultPosition, wxSize(130, -1));
#else
                    wxComboBox* comboBox = new wxComboBox(toolBar, wbID_PLATFORM_SELECTOR, wxEmptyString, wxDefaultPosition, wxSize(130, -1));
#endif
                    // comboBox->SetWindowVariant(wxWINDOW_VARIANT_SMALL);
                    comboBox->SetToolTip(_("Select the platform(s) to show."));
                    comboBox->SetHelpText(_("Select the platform(s) to show."));

                    comboBox->Append(wxT("<All platforms>"));
                    comboBox->Append(wxT("__WXMSW__"));
                    comboBox->Append(wxT("__WXGTK__"));
                    comboBox->Append(wxT("__WXMAC__"));
                    comboBox->Append(wxT("__WXMAC_OSX__"));
                    comboBox->Append(wxT("__WXMAC_CLASSIC__"));
                    comboBox->Append(wxT("__WXCOCOA__"));
                    // comboBox->Append(wxT("__WXWINCE__"));
                    comboBox->Append(wxT("__WXMOTIF__"));
                    comboBox->Append(wxT("__WXX11__"));
                    comboBox->Append(wxT("__UNIX__"));

                    info->CreateTool(comboBox);
                }
            }
        }

        toolBar->Realize();

        toolBar->Show(info->IsToolBarEnabled());
    }

    if (pmGetProjectManager().GetSelectedProject())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->UpdateConfigSelector(pmGetProjectManager().GetSelectedProject());
    }

    return true;
}

#if wbUSE_SNIPPETS
void wbApp::InitializeSnippets()
{
    wxLog logNull;

    wxString standardSnippetsSrc = GetAppDir() + wxFILE_SEP_PATH + wxT("Standard.snippets");
    wxString standardSnippetsDest = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("Standard.snippets");

    if (!wxFileExists(standardSnippetsSrc))
        return;

    if (!wxFileExists(standardSnippetsDest) ||
        (wxFileName(standardSnippetsSrc).GetModificationTime().IsLaterThan(wxFileName(standardSnippetsDest).GetModificationTime())))
    {
        if (wxFileExists(standardSnippetsDest))
            wxCopyFile(standardSnippetsDest, standardSnippetsDest + wxT(".bak"));
        wxCopyFile(standardSnippetsSrc, standardSnippetsDest);
    }

    GetSnippets().FindSnippetFiles();
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbAppModule, pmModule)

BEGIN_EVENT_TABLE(wbAppModule, pmModule)
    EVT_MENU(wxID_ABOUT, wbAppModule::OnAbout)
    EVT_MENU(wxID_OPEN, wbAppModule::OnOpen)
    EVT_MENU(wxID_SAVE, wbAppModule::OnSave)
    EVT_MENU(pmID_SETTINGS, wbAppModule::OnSettings)
    EVT_UPDATE_UI(pmID_SETTINGS, wbAppModule::OnUpdateSettings)
    EVT_MENU(wbID_REGISTER, wbAppModule::OnRegister)
    EVT_UPDATE_UI(wbID_REGISTER, wbAppModule::OnUpdateRegister)
    EVT_MENU(wbID_CHOOSE_EDITION, wbAppModule::OnChooseEdition)
    EVT_MENU(wbID_DESCRIBE_EDITIONS, wbAppModule::OnDescribeEditions)
    EVT_MENU(wbID_VISIT_WEBSITE, wbAppModule::OnVisitWebSite)
    EVT_MENU(wxID_CONTEXT_HELP, wbAppModule::OnContextHelp)
    EVT_MENU(wxID_HELP, wbAppModule::OnHelp)
    EVT_COMMAND_RANGE(wxID_FILE1, wxID_FILE9, wxEVT_COMMAND_MENU_SELECTED, wbAppModule::OnRecentFile)
    EVT_MENU(wxID_COPY, wbAppModule::OnCopy)
    EVT_MENU(wxID_CUT, wbAppModule::OnCut)
    EVT_MENU(wxID_PASTE, wbAppModule::OnPaste)
    EVT_MENU(wbID_PASTE_NO_ID_CHANGE, wbAppModule::OnPastePreservingIdentifiers)
    EVT_UPDATE_UI(wxID_COPY, wbAppModule::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_CUT, wbAppModule::OnUpdateCut)
    EVT_UPDATE_UI(wxID_PASTE, wbAppModule::OnUpdatePaste)
    EVT_UPDATE_UI(wbID_PASTE_NO_ID_CHANGE, wbAppModule::OnUpdatePaste)
//    EVT_MENU(wxID_SAVEAS, wbAppModule::OnSaveAs)
//    EVT_UPDATE_UI(wxID_SAVEAS, wbAppModule::OnUpdateSaveAs)
    EVT_MENU(wxID_NEW, wbAppModule::OnNew)

#if pmUSE_AUI
    EVT_AUINOTEBOOK_ALLOW_DND(wxID_ANY, wbAppModule::OnAllowNotebookDnD)
    EVT_AUINOTEBOOK_PAGE_CLOSE(wxID_ANY, wbAppModule::OnNotebookClose)
#endif

END_EVENT_TABLE()

/// Constructor.
wbAppModule::wbAppModule()
{
    SetPriority(pmHIGHEST_PRIORITY);

    // The default setting.
    pmGetProjectManager().SetMultiDocumentMode(false);
}

bool wbAppModule::OnInit()
{
    return true;
}

bool wbAppModule::OnInitUI()
{
    return true;
}

void wbAppModule::OnExit()
{
    // Must delete this now since the DLL loading library will be
    // uninitialised by the time the app object is deleted
    wxGetApp().ClearHelpController();
}

/// Called to add permanent (document-independent) menu items to
/// the menubar for the main window or undocked window.
bool wbAppModule::AddPermanentMenuItems(wxMenuBar* menuBar, bool undockedFrame)
{
    // Make a menubar
    wxMenu *fileMenu = new wxMenu;

    if (!undockedFrame)
        pmGetProjectManager().GetFileHistory().UseMenu(fileMenu);

    if (!undockedFrame)
    {
        fileMenu->Append(wxID_NEW, _("&New Project...\tCtrl+N"), _("Creates a new project."));
        fileMenu->Append(wxID_OPEN, _("&Open Project...\tCtrl+O"), _("Opens an existing project."));

        fileMenu->AppendSeparator();

        fileMenu->Append(wxID_CLOSE, _("&Close Project"), _("Closes the selected project."));
        fileMenu->Append(pmID_DOC_CLOSE_ALL, _("Close A&ll"), _("Closes all loaded projects."));

        fileMenu->AppendSeparator();

        fileMenu->Append(wxID_SAVE, _("&Save Project\tCtrl+S"), _("Saves the selected project."));
        fileMenu->Append(wxID_SAVEAS, _("Save Project &As..."), _("Saves the project in a new location."));
        fileMenu->AppendSeparator();

        fileMenu->Append(wbID_IMPORT_XRC, _("&Import Dialog from XRC..."), _("Imports dialogs from an XRC file."));
        fileMenu->Append(wbID_IMPORT_RC, _("Im&port Dialog from RC..."), _("Imports dialogs from a Windows RC file."));
        fileMenu->AppendSeparator();
        fileMenu->Append(wbID_EXPORT_XRC, _("Export X&RC..."), _("Exports the project to an XRC file."));
        fileMenu->AppendSeparator();
        fileMenu->Append(wbID_IMPORT_BITMAPS, _("Import Ima&ges..."), _("Imports images."));
        fileMenu->AppendSeparator();

    }
    fileMenu->Append(wbID_DOC_PROPERTIES, _("Document Proper&ties...\tAlt+Enter"), _("Shows properties for the selected document."));
#ifndef __WXMAC__
    fileMenu->AppendSeparator();
#endif

    if (undockedFrame)
    {
#ifdef __WXMAC__
        fileMenu->Append(wxID_EXIT, _("&Quit\tCtrl+Q"), _("Exits the program"));
#endif

        fileMenu->Append(pmID_CLOSE_WINDOW, _("&Close\tAlt+X"), _("Closes the window"));
    }
    else
    {
#ifdef __WXMAC__
        fileMenu->Append(wxID_EXIT, _("&Quit\tCtrl+Q"), _("Exits the program."));
#else
        fileMenu->Append(wxID_EXIT, _("E&xit\tAlt+F4"), _("Exits the program."));
#endif
    }

    wxMenu *editMenu = new wxMenu;
    editMenu->Append(wxID_UNDO, _("&Undo\tCtrl+Z"), _("Undoes the last command."));
    editMenu->Append(wxID_REDO, _("&Redo\tCtrl+Y"), _("Redoes the last command."));
    editMenu->AppendSeparator();
    editMenu->Append(pmID_DOC_DEL, AnthemionUI::MakeAccelerator(_("&Delete Document"), wxT("Alt+Del"), wxEmptyString), _("Deletes the selected document."));
    editMenu->Append(pmID_DOC_EDIT_TITLE, _("Edit &Title"), _("Edits the selected document's title."));
    editMenu->AppendSeparator();
    editMenu->Append(wxID_CUT, _("Cu&t\tCtrl+X"), _("Cuts selected data."));
    editMenu->Append(wxID_COPY, _("&Copy\tCtrl+C"), _("Copies selected data to the clipboard."));
    editMenu->Append(wxID_PASTE, _("&Paste\tCtrl+V"), _("Pastes data from the clipboard."));
    editMenu->Append(wbID_PASTE_NO_ID_CHANGE, _("Paste Preserving &Identifiers"), _("Pastes elements without changing identifiers."));

    editMenu->AppendSeparator();
#ifdef __WXGTK__
    // Don't want to clash with vertical sizer creation
    editMenu->Append(wbID_PASTE_IMAGE, _("Paste &New Image"), _("Pastes a new image document."));
#else
    editMenu->Append(wbID_PASTE_IMAGE, _("Paste &New Image\tShift+Ctrl+V"), _("Pastes a new image document."));
#endif

    editMenu->AppendSeparator();
    editMenu->Append(pmID_FIND, _("&Find...\tCtrl+F"), _("Finds a string in a source file."));
    editMenu->Append(pmID_REPLACE, _("&Replace...\tCtrl+R"), _("Replaces one string with another in a source file."));
    editMenu->Append(pmID_GOTO, _("&Go To Line...\tCtrl+G"), _("Goes to a particular line in the source file."));

#if wbUSE_SNIPPETS
    editMenu->Append(wbID_INSERT_SNIPPET, _("Insert Code &Snippet...\tCtrl+I"), _("Shows available code snippets to insert."));
#endif

#ifdef __WXMAC__
    editMenu->AppendSeparator();
    editMenu->Append(pmID_SETTINGS, _("Preference&s...\tCtrl+T"), _("Shows the application and project preferences."));
#endif

#if wbUSE_CONFIGURATION
    wxMenu *buildMenu = NULL;
    if (!undockedFrame)
    {
        buildMenu = new wxMenu;
        buildMenu->Append(wbID_CREATE_MAKEFILE, _("Generate &Makefile"), _("Regenerates the project makefile."));
        buildMenu->Append(wbID_BUILD_PROJECT, _("&Build Project\tF8"), _("Builds the project using the selected configuration."));
        buildMenu->Append(wbID_REBUILD_PROJECT, _("&Rebuild Project\tCtrl+F8"), _("Cleans and then builds the project."));
        buildMenu->Append(wbID_CLEAN_PROJECT, _("&Clean Project"), _("Cleans the project."));
        buildMenu->Append(wbID_GOTO_SOURCE_LINE, _("&Go To Source Line\tShift+Ctrl+G"), _("Shows the source line for the error at the cursor."));
        buildMenu->AppendSeparator();
        buildMenu->Append(wbID_RUN_PROJECT, _("&Run Project\tF9"), _("Runs the project."));
        buildMenu->Append(wbID_BUILD_AND_RUN_PROJECT, _("Build and R&un Project\tCtrl+F9"), _("Builds and then runs the project."));
#if wbUSE_INTEGRATED_DEBUGGER
        buildMenu->Append(wbID_DEBUG_PROJECT, _("&Debug Project"), _("Debugs the project using GDB."));
#endif
        buildMenu->AppendSeparator();
        buildMenu->Append(wbID_BUILD_FRAMEWORK, _("Build &wxWidgets"), _("Builds wxWidgets library for the selected configuration."));
        buildMenu->Append(wbID_CLEAN_FRAMEWORK, _("Clean w&xWidgets"), _("Cleans wxWidgets for the selected configuration."));
        buildMenu->AppendSeparator();
        buildMenu->Append(wbID_STOP_PROCESS, AnthemionUI::MakeAccelerator(_("Stop Current &Task"), wxT("F12"), wxT("Alt+F12")), _("Stops the current build task."));
        buildMenu->AppendSeparator();
        buildMenu->Append(wbID_SHOW_CONFIGURATIONS, _("C&onfigurations..."), _("Shows the configuration editor."));
    }
#endif

    wxMenu *viewMenu = new wxMenu;

    // FIXME: whether Ctrl+Up or Alt+Up, this indents by about 3 characters
    // on the Mac
    viewMenu->Append(pmID_DOC_LEFT, _("&Previous Document\tAlt+Up"), _("Goes to the previous document."));
    viewMenu->Append(pmID_DOC_RIGHT, _("&Next Document\tAlt+Down"), _("Goes to the next document."));

#if pmUSE_GUIDELIB_DOCKING
    if (undockedFrame)
        viewMenu->Append(pmID_DOC_TOGGLE_DOCKED, _("&Dock Window"), _("Closes the window and shows document in main window."));
    else
#endif
    {
#if pmUSE_GUIDELIB_DOCKING
        viewMenu->Append(pmID_DOC_TOGGLE_DOCKED, _("&Undock Window"), _("Shows the document in a new window."));
#endif
#if pmUSE_AUI
        viewMenu->Append(wbID_RESTORE_DEFAULT_PERSPECTIVE, _("&Restore Default Layout"), _("Restores initial window layout."));
#endif

        viewMenu->AppendSeparator();
        viewMenu->AppendCheckItem(pmID_TOGGLE_MULTIDOCUMENT_MODE, _("&Multi-Document Mode"), _("Toggles tabbed document display."));
    }

    if (!undockedFrame)
        viewMenu->Append(pmID_CLOSE_DOCUMENT, _("&Close Document\tCtrl+W"), _("Closes the document window."));

    viewMenu->AppendSeparator();
    viewMenu->Append(wbID_SHOW_DIALOG_EDITOR, _("&Dialog Editor\tAlt+1"), _("Shows the dialog editor window."));
    viewMenu->Append(wbID_SHOW_CODE_EDITOR_H, _("&Header Source\tAlt+2"), _("Shows the header source window."));
    viewMenu->Append(wbID_SHOW_CODE_EDITOR_CPP, _("&Implementation Source\tAlt+3"), _("Shows the implementation source window."));
    viewMenu->Append(wbID_SHOW_CODE_EDITOR_XRC, _("&XRC Source\tAlt+4"), _("Shows the XRC source window."));
    viewMenu->AppendSeparator();
    viewMenu->AppendCheckItem(wbID_TOGGLE_STATUSBAR, _("&Show Status Bar"), _("Shows or hides the status bar."));
    viewMenu->AppendCheckItem(wbID_TOGGLE_TOOLBAR, _("Show &Toolbar"), _("Shows or hides the main toolbar."));
    viewMenu->Append(wbID_SHOW_DESCRIPTION_WINDOW, _("Show Description &Window"), _("Toggles the description window."), wxITEM_CHECK);
    viewMenu->Append(wbID_SHOW_PROJECT_OUTLINE, _("Show Project &Outline Window"), _("Toggles the outline window."), wxITEM_CHECK);
#if wbUSE_CONFIGURATION
    viewMenu->Append(wbID_SHOW_OUTPUT_WINDOW, _("Show Out&put Window\tShift+Ctrl+O"), _("Toggles the output window."), wxITEM_CHECK);
#endif
    viewMenu->Append(wbID_SHOW_SIZERS, _("Show Si&zers\tShift+Ctrl+Z"), _("Shows or hides sizer boundaries."), wxITEM_CHECK);
    viewMenu->AppendCheckItem(wbID_SHOW_FULLSCREEN, _("Show &Full Screen\tF11"), _("Show the application full screen."));

#if 0
#if wbUSE_GETTINGSTARTED_WIZARD
    viewMenu->AppendSeparator();
    viewMenu->Append(wbID_GETTING_STARTED_WIZARD, _("Setup &Wizard..."), _("Let DialogBlocks guide you through basic settings."));
#endif
#endif


#if wbUSE_SWITCHER_DIALOG
    viewMenu->AppendSeparator();

#if defined(__WXMAC__)
    wxString switcherAccel = wxT("Alt+Tab");
#elif defined(__WXGTK__)
    wxString switcherAccel = wxT("Ctrl+/");
#else
    wxString switcherAccel = wxT("Ctrl+Tab");
#endif

    viewMenu->Append(wbID_SHOW_SWITCHER_DIALOG, wxString(_("S&witch Window...")) + wxT("\t") + switcherAccel, _("Switch quickly between panes."));
#endif

    //viewMenu->Append(pmID_SETTINGS, _("Preference&s...\tCtrl+T"), _("Shows the application and project preferences."));
#ifndef __WXMAC__
    viewMenu->AppendSeparator();
    viewMenu->Append(pmID_SETTINGS, _("&Settings...\tCtrl+T"), _("Shows the application and project settings."));
#endif
    viewMenu->Append(wbID_CUSTOMIZE_TOOLBARS, _("C&ustomise Toolbars..."), _("Shows the toolbar settings."));

#if wbUSE_CUSTOM_COMMANDS
    wxMenu* toolsMenu = new wxMenu;
    wxGetApp().GetCustomCommandDefinitions().CreateToolsMenu(toolsMenu);
#endif

    wxMenu* tasksMenu = new wxMenu;
    wxGetApp().GetElementDescriptions().CreateTasksMenu(tasksMenu);

    wxMenu *helpMenu = new wxMenu;
    helpMenu->Append(wxID_HELP, _("&Help Contents"), _("Shows the online help contents"));
#ifndef __WXMAC__
    helpMenu->Append(wxID_CONTEXT_HELP, _("&What's This?"), _("Clicks on a window to get a brief description"));
#endif
    helpMenu->Append(wbID_SUPPORT, _("&Support"), _("Shows the DialogBlocks support page."));
    helpMenu->AppendSeparator();
    helpMenu->Append(wbID_CLASS_HELP, _("Help On &Class\tF3"), _("Shows the wxWidgets class reference for the currently edited element"));
    helpMenu->AppendSeparator();
#if !wbUSE_PREREGISTERED
    helpMenu->Append(wbID_REGISTER, _("&Register DialogBlocks..."), _("Allows you to enter your registration details."));
#endif
    helpMenu->Append(wbID_VISIT_WEBSITE, _("&Go to the DialogBlocks Web Site"), _("Shows the DialogBlocks web site for more information and updates."));
#if wbUSE_UPDATE_CHECKING
    helpMenu->Append(wbID_CHECK_FOR_UPDATES, _("Check for &Updates..."), _("Checks for a more recent version of DialogBlocks."));
#endif

    // For my eyes only
#ifdef __WXDEBUG__
    helpMenu->AppendSeparator();
    helpMenu->Append(wbID_CHOOSE_EDITION, wxT("Choose Edition..."), wxT("Tests a specific edition."));
    helpMenu->Append(wbID_DESCRIBE_EDITIONS, wxT("Describe Editions"), wxT("Describes the available editions and features."));
#endif

    // Not on Mac, because the About item will be moved, leaving
    // a separator at the end.
#ifndef __WXMAC__
    helpMenu->AppendSeparator();
#endif

#ifdef __WXMAC__
    helpMenu->Append(wxID_ABOUT, _("&About"), _("Gives DialogBlocks version information."));
#else
    helpMenu->Append(wxID_ABOUT, _("&About..."), _("Gives DialogBlocks version information."));
#endif

    menuBar->Append(fileMenu, _("&File"));
    menuBar->Append(editMenu, _("&Edit"));
//    if (!undockedFrame)
//        menuBar->Append(findMenu, _("&Fi&nd"));

#if wbUSE_CONFIGURATION
    if (!undockedFrame)
        menuBar->Append(buildMenu, _("&Build"));
#endif

    menuBar->Append(viewMenu, _("&View"));
#if wbUSE_CUSTOM_COMMANDS
    menuBar->Append(toolsMenu, _("&Tools"));
#endif
    menuBar->Append(tasksMenu, _("T&asks"));
    menuBar->Append(helpMenu, _("&Help"));

    return true;
}

/// Called to add permanent (document-independent) tools to
/// the main toolbar for the main window or undocked window.
bool wbAppModule::AddPermanentToolBarItems(wxToolBar* WXUNUSED(toolBar), bool WXUNUSED(undocked))
{
    return true;
}

/// Called to add zero or more pages to the settings dialog.
/// TODO: some way of specifying applying changes to views.
bool wbAppModule::AddSettingsPages(pmSettingsDialog* dialog, wxWindow* panelParent)
{
    wxString topLevelDescr;
    wxString bodyString = wbGetSystemColoursBodyTag(wxSYS_COLOUR_3DFACE);

    //wxString backgroundColour = wxString(_T("#")) + pmColourToHexString(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    topLevelDescr << _T("<HTML>") << bodyString;
    topLevelDescr << _T("<B>") << _("DialogBlocks Settings") << wxT("</B><HR><BR>");
    topLevelDescr << _("This is the DialogBlocks settings dialog. Please click on an item to show specific settings.");
    topLevelDescr << _T("\n</BODY></HTML>");

    dialog->AddNodeDescription(_T("/"), topLevelDescr);
    dialog->AddPanel(_("General"), new wbGeneralSettingsPage(panelParent));

    return true;
}

void wbAppModule::OnAbout(wxCommandEvent& event)
{
    // REMOVE ME!!! For debug report testing purposes only.
#if 0
    {
        wxString* s = NULL;
        (*s) = wxEmptyString;
    }
#endif

    wxString htmlText;

    wxGetApp().GetAppResources().LoadTextResource(htmlText, _T("about.htm"));

    if (htmlText.IsEmpty())
    {
        htmlText.Printf(_T("<html><head><title>Warning</title></head><body><P>Sorry, could not find resource for About dialog<P></body></html>"));
    }

    // Customize the HTML
    wxString verString;
    wxString date(wxString::FromAscii(__DATE__));
    verString.Printf(wxT("%.2f.%d"), dbVERSION_NUMBER, dbVERSION_NUMBER_BUILD);

#if wbEXPIRE_BETA
    verString += wxT(" beta");
#endif

#if wxUSE_UNICODE
    verString += wxT(" (Unicode)");
#endif

#if defined(__LP64__) || defined(_WIN64)
    verString += wxT(" (64-bit)");
#endif

    htmlText.Replace(_T("$VERSION$"), verString);
    htmlText.Replace(_T("$DATE$"), date);
    wxString registration;
    if (wxGetApp().GetShareware().IsRegistered())
    {
        wxString userName = wxGetApp().GetShareware().GetUserName();
        if (!userName.IsEmpty())
        {
            registration = _("Registered to:");
            registration += wxT(" ");
            registration += userName;
        }

        if (!registration.IsEmpty())
            registration += wxT(", ");

        registration += wxT("<br>");

        registration += _("Edition: <b>");
        registration += wxGetApp().GetShareware().GetCurrentEditionName();
        registration += _("</b>");
    }
    else
        registration = _("UNREGISTERED");
    htmlText.Replace(wxT("$REGISTRATION$"), registration);

    htmlText.Replace(wxT("<img src=\"dialogblocks.bin"), wxString(wxT("<img src=\"")) + wxFileSystem::FileNameToURL(wxGetApp().GetAppResources().GetAppResourcesFilename()));

    wxString bodyString = wbGetSystemColoursBodyTag();
    htmlText.Replace(wxT("<body>"), bodyString);

    wxSetWorkingDirectory(wxGetApp().GetAppDir());

    wxWindow* parent = wxTheApp->GetTopWindow();

    wxString caption = _("About DialogBlocks");

    wxSize htmlSize(420, 340);

#ifdef __WXMAC__
    htmlSize.x += 20;
    htmlSize.y += 40;
#endif
#ifdef __WXGTK__
    htmlSize.x += 20;
    htmlSize.y += 40;
#endif

#ifdef __WXMSW__
    {
        // Scale the window according to the current DPI
        wxScreenDC dc;
        wxSize dpi = dc.GetPPI();
        if (dpi.x != 96)
        {
            // Scaling by the whole amount seems to make it too
            // big, so reduce the scale
            double factor = 0.95;
            double scale = (double) ((double)dpi.x/96.0);
            htmlSize.x = (int) ((double) htmlSize.x * scale * factor);
            htmlSize.y = (int) ((double) htmlSize.y * scale * factor);
        }
    }
#endif

    wxHtmlAboutDialog dialog(htmlText, caption, parent, htmlSize);
    dialog.ShowModal();
}

void wbAppModule::OnRegister(wxCommandEvent& event)
{
    Register();
}

void wbAppModule::OnChooseEdition(wxCommandEvent& event)
{
#ifdef __WXDEBUG__
    if (wxGetApp().GetShareware().SelectEdition(wxGetApp().GetTopWindow()))
    {
        pmGetProjectManager().RefreshTitles();
    }
#endif
}

void wbAppModule::OnDescribeEditions(wxCommandEvent& event)
{
#ifdef __WXDEBUG__
    wxGetApp().GetShareware().Describe(wxGetApp().GetTopWindow());
#endif
}

bool wbAppModule::Register()
{
    wbRegistrationDialog dialog(wxTheApp->GetTopWindow(), _("Register DialogBlocks"));
    if (dialog.ShowModal() == wxID_OK)
    {
        pmGetProjectManager().RefreshTitles();
    }

    return true;
}

void wbAppModule::OnUpdateRegister(wxUpdateUIEvent& event)
{
    // Always allow the user to upgrade
    event.Enable(true);
/*
#ifdef __WXDEBUG__
    event.Enable(true);
#else
    // Allow the user to upgrade from personal to standard
    event.Enable(!wxGetApp().GetShareware().IsRegistered() ||
                 wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL);
#endif
*/
}

void wbAppModule::OnVisitWebSite(wxCommandEvent& event)
{
    heViewHTMLFile(wbSYMBOL_WEBSITE);
}

void wbAppModule::OnContextHelp(wxCommandEvent& event)
{
    wxWindow* parent = pmGetProjectManager().GetCurrentFrame();
    if (!parent)
        parent = wxTheApp->GetTopWindow();

    wxContextHelp contextHelp(parent);
}


void wbAppModule::OnHelp(wxCommandEvent& event)
{
    wxGetApp().ShowHelp(wxEmptyString);
}


void wbAppModule::OnOpen(wxCommandEvent& event)
{
#if 1
    wxGetApp().OpenProjectFile();
#else
    bool viewMultipleProjects = false;
    pmGetProjectManager().GetConfigValue(_T("General/ViewMultipleProjects"), viewMultipleProjects);

    pmGetProjectManager().Open(!viewMultipleProjects);

    if (!wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
    {
        Register();
    }
#endif
}

void wbAppModule::OnSave(wxCommandEvent& event)
{
    pmGetProjectManager().Save(true);
    if (!wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
    {
        Register();
    }
}

void wbAppModule::OnNew(wxCommandEvent& event)
{
    NewProject();
}

void wbAppModule::NewProject()
{
    bool viewMultipleProjects = false;
    pmGetProjectManager().GetConfigValue(_T("General/ViewMultipleProjects"), viewMultipleProjects);

    wbNewProjectWizard dialog(pmGetProjectManager().GetCurrentFrame());

    wxString fullFilename;

    if (dialog.Run())
    {
        // Save user name and copyright
        pmGetProjectManager().SetConfigValue(wxT("General/ProjectUserName"), dialog.m_userName);
        pmGetProjectManager().SetConfigValue(wxT("General/ProjectCopyright"), dialog.m_copyright);
        pmGetProjectManager().SetConfigValue(wxT("Templates/TemplateFilename"), dialog.m_templateFilename);
        pmGetProjectManager().SetConfigValue(wxT("Templates/UseTemplate"), dialog.m_useTemplate);

        fullFilename = wbStripTrailingSeparator(dialog.m_projectFolder) + wxFILE_SEP_PATH + dialog.m_projectFilename;

        // Add .pjd
        if (wbGetExtension(fullFilename) == wxEmptyString)
        {
            FileUtilities::StripExtension(fullFilename);
            fullFilename += wxT(".pjd");
        }

        if (!viewMultipleProjects)
        {
            if (!pmGetProjectManager().SaveModifiedAll())
                return ;
            pmGetProjectManager().Close(true);
        }

        // TODO: wrap this in a function so we
        // don't have to repeat it

        pmProject* newProject = NULL;

        if (dialog.m_useTemplate && wxFileExists(dialog.m_templateFilename))
        {
            // Save the templates info
            wxString templates;
            pmGetProjectManager().GetConfigValue(wxT("Templates/RecentTemplate"), templates);
            wxArrayString arrTemplates;
            wbSplitPaths(templates, wxT(";"), arrTemplates);

            if (arrTemplates.Index(dialog.m_templateFilename) == wxNOT_FOUND)
            {
                arrTemplates.Insert(dialog.m_templateFilename, 0);
                if (arrTemplates.GetCount() > 20)
                    arrTemplates.RemoveAt(arrTemplates.GetCount()-1);

                wxString templates;
                wbCombinePaths(arrTemplates, templates, wxT(";"));

                // Save
                pmGetProjectManager().GetConfigValue(wxT("Templates/RecentTemplates"), templates);
            }

            wxString errMsg = _("Sorry, there was a problem copying from the template.");

            // Take a copy of the template, open it, save the details.
            if (!wxCopyFile(dialog.m_templateFilename, fullFilename))
            {
                wxMessageBox(errMsg, _("New Project"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                return;
            }

            newProject = pmGetProjectManager().Open(fullFilename, !viewMultipleProjects);
            if (!newProject)
            {
                wxMessageBox(errMsg, _("New Project"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                return;
            }

            wxString oldFolder = wxPathOnly(dialog.m_templateFilename);
            wxString newFolder = wxPathOnly(fullFilename);

            if (!newProject->SaveDocumentsAs(newProject->GetProjectRootNode(), oldFolder, newFolder))
            {
                newProject->Close();
                wxMessageBox(errMsg, _("New Project"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                return;
            }

        }
        else
        {
            newProject = pmGetProjectManager().New(fullFilename, !viewMultipleProjects);

            if (!newProject)
            {
#if wbUSE_CONFIGURATION
                dialog.ApplyOrDeleteConfigurations(NULL);
#endif
                return;
            }
        }

        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
#if wbUSE_CONFIGURATION
        // Add the selected configurations to the project, if any
        dialog.ApplyOrDeleteConfigurations(newProject);

        dialogModule->UpdateConfigSelector(newProject);
#endif

        // Set copyright, user name, etc.
        if (newProject)
        {
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(newProject);

            clientData->m_appKind = dialog.m_appKindName;

            clientData->m_userName = dialog.m_userName;
            clientData->m_copyright = dialog.m_copyright;

            clientData->m_workingMode = (wbWorkingModeType) (dialog.m_workingMode + 1);
            clientData->m_xrcFilename = dialog.m_xrcFilename;

            clientData->m_sourceEncoding = dialog.m_sourceEncoding;
            clientData->m_projectEncoding = dialog.m_projectEncoding;
            clientData->m_xrcEncoding = dialog.m_xrcEncoding;

            wxString version = pmGetProjectManager().GetConfigValueString(_T("General/DefaultFrameworkVersion"));
            if (!version.IsEmpty())
                clientData->m_targetVersion = version;
            wxString defaultVersion = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Target wxWidgets version"));
            if (!defaultVersion.IsEmpty())
                clientData->m_targetVersion = defaultVersion;

            clientData->m_translateStrings = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Translate strings"));
            clientData->m_makeUnicodeStrings = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Make Unicode strings source-friendly"));
            clientData->m_extractStrings = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Extract strings to separate include file"));
            // clientData->m_convertImagesToXPM = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Convert images to XPM"));

            wbProperty* property = wxGetApp().GetDefaultProperties().GetProperty(wxT("Image mode"));
            if (property)
            {
                const wxArrayString& imageModeStrings = property->GetChoices();
                wxString value = property->GetVariant().GetString();
                int idx = imageModeStrings.Index(value);
                if (idx == -1)
                    idx = 0;

                clientData->m_imageMode = idx;
            }

            clientData->m_inlineImages = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Include images inline"));
            clientData->m_useHelpForTooltips = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Use help text for tooltips"));
            clientData->m_useTwoStepConstruction = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Use two-step construction"));
            clientData->m_useEnums = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Use enums for identifiers"));
            clientData->m_externalSymbolFilenames = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("External symbol filenames"));

            bool saveAsXML = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Save as XML"));

            newProject->SetFileFormat(saveAsXML ? pmPROJECT_TYPE_XML : pmPROJECT_TYPE_BINARY);

            // Add RC file: TODO: ultimately, add plist file for Mac

            if ((dialog.m_workingMode+1) != wbWORKING_MODE_XRC)
            {
                wxString programName = dialog.m_projectFilename;
                wxString rcFilename = dialogModule->GetDefaultRCFilename(newProject, programName);
                if (dialogModule->CreateDefaultRCFileIfNecessary(newProject, rcFilename))
                {
                    pmDocument* sourcesDoc = clientData->GetSourcesRootNode();
                    dialogModule->AddSourceFile(newProject, rcFilename, sourcesDoc, false);
                }
            }

            if ((dialog.m_workingMode+1) != wbWORKING_MODE_XRC && dialog.m_generateAppClass && !dialogModule->FindAppProxy(newProject))
            {
                int appId = wbID_NEW_APP;

                wbToolkit* toolkit = wxGetApp().GetElementDescriptions().FindToolkitModule(clientData->m_appKind);
                if (toolkit)
                    appId = toolkit->GetAppId();

                // Tells CreateNewDocument what kind of dialog to create
                wbDialogDocument::SetNewWindowType(appId);

                pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
                if (containerWindow)
                {
                    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(newProject);
                    pmDocument* parentDoc = clientData->GetDialogsRootNode();

                    // Suppress initial generation so we don't save using the wrong filenames
                    wbDialogDocument::SetInitialGenerate(false);

                    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().CreateNewDocument(
                        _T("Untitled"), CLASSINFO(wbDialogDocument), parentDoc, containerWindow), wbDialogDocument);

                    doc->SetAppKind(clientData->m_appKind);

                    wbDialogDocument::SetInitialGenerate(true);

                    if (doc && doc->GetProxy())
                    {
                        wbProxy* proxy = doc->GetProxy();
                        proxy->SetPropertyString(wxT("Class"), dialog.m_appClassName);
                        proxy->GetDocument()->SetName(dialog.m_appClassName);
                        proxy->SetPropertyString(wxT("Header filename"), dialog.m_appClassHeader);
                        proxy->SetPropertyString(wxT("Implementation filename"), dialog.m_appClassImplementation);
                        wbDialogView* view = wxDynamicCast(proxy->GetDocument()->GetView(), wbDialogView);
                        if (view)
                        {
                            // Update the property editor view
                            view->GetDialogContainerWindow()->GetPropertyEditor()->UpdateProxy();
                            proxy->GetDocument()->UpdateTreeItem();
                            view->RefreshHeader();
                            view->RefreshTitle();
                            view->InitialLoadOrGenerate(doc);
                            view->AdjustPalette();
                        }
                    }
                }
            }

#if 0
            // Now create a new dialog
            if (dialogModule)
            {
                dialogModule->NewDialog(wbID_DOC_NEW_DIALOG);
            }
#endif
        }
    }
#if wbUSE_CONFIGURATION
    else
        dialog.ApplyOrDeleteConfigurations(NULL);
#endif

}

// File history
void wbAppModule::OnRecentFile(wxCommandEvent& event)
{
    wxString filename = pmGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - wxID_FILE1);
    wxGetApp().OpenProjectFile(filename);

#if 0
    bool viewMultipleProjects = false;
    pmGetProjectManager().GetConfigValue(_T("General/ViewMultipleProjects"), viewMultipleProjects);

    wxString filename = pmGetProjectManager().GetFileHistory().GetHistoryFile(event.GetId() - wxID_FILE1);

    pmGetProjectManager().Open(filename, !viewMultipleProjects);

    if (!wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
    {
        Register();
    }
#endif
}

void wbAppModule::OnSettings(wxCommandEvent& event)
{
    wxGetApp().ShowSettings();
}

void wbAppModule::OnUpdateSettings(wxUpdateUIEvent& event)
{
#ifndef __WXMAC__
    event.Enable(true);
#endif
}

// Called just before the frame is closed. Return false vetoes
// the frame/app close.
bool wbAppModule::OnCloseMainWindow()
{
#if wbUSE_INTEGRITY_CHECKER
    if (wxGetApp().GetIntegrityChecker().GetDirty())
        wxGetApp().GetIntegrityChecker().SaveFile();

    wxGetApp().GetIntegrityChecker().ClearErrors();
#endif

#if wbUSE_BUILT_IN_HELP
    wxGetApp().GetReferenceHelpController()->WriteCustomization(pmGetProjectManager().GetConfig(), wxT("EmbeddedHelp"));
#endif
    return true;
}

/// Read config settings
bool wbAppModule::LoadConfig(wxConfigBase& config)
{
    // Do initialisation for settings that
    // don't yet exist

    // Set defaults
    wxConfigInit init(& config);
    init.Init(_T("General/LoadLastProject"), false);
    init.Init(_T("General/ShowWelcomeDialog"), true);
    init.Init(_T("General/UseToolTips"), true);
    init.Init(_T("General/ShowStatusBar"), true);

#ifdef __WXMSW__
    init.Init(_("General/Custom display scale"), wxString(wxT("1.0")));
#endif

    init.Init(_T("General/ViewMultipleProjects"), false);
    init.Init(_T("General/ExtraButtonSpace"), (long) wbPLATFORM_EXTRA_SPACE);
    init.Init(_T("General/UseDialogUnits"), false);
    init.Init(_T("General/CopyImages"), false);
    init.Init(_T("General/ShowProjectOutline"), true);
    init.Init(_T("General/ShowOutputWindow"), false);
    init.Init(_T("General/PropertyEditorPosition"), (long) 1); // 1 means on right, 0 means on left
    init.Init(_T("General/SaveAsXML"), true);
    init.Init(_T("General/ExpandElementsOnSelection"), true);
    init.Init(_T("General/LeaveProjectBackups"), true);
    init.Init(_T("General/UseWebBrowser"), true);
    init.Init(_T("General/PromptToBuildFramework"), true);
    init.Init(_T("General/LoadHelpOnDemand"), true);
    init.Init(_T("General/UseSystemTempDir"), false); // Use local temp dir instead of network
    init.Init(_T("General/PromptForReload"), true); // Prompt to reload changed files
    init.Init(_T("General/AutoReloadModifiedFiles"), true); // reload changed files
    init.Init(_T("General/PromptForProjectProblems"), true); // Prompt for various problems in project
    init.Init(_T("General/ShowOutputWindowDuringBuild"), true);
    if (wbHasSmallScreen())
        init.Init(_T("General/HideOutputWindowAfterBuild"), true);
    else
        init.Init(_T("General/HideOutputWindowAfterBuild"), false);
    init.Init(_T("General/UseImagePreviews"), true);
    init.Init(_T("General/ClearUndoOnSave"), false);
    init.Init(_T("General/ShowSizers"), true);
    init.Init(_T("General/ColourProperties"), true);
    init.Init(_T("General/PreserveFilenameCase"), false);
    init.Init(_T("General/UseCompactPalette"), wbHasSmallScreen());
    init.Init(_T("General/CustomPaletteToolCount"), 20);

#if wbUSE_TOOL_PALETTE
    init.Init(_T("General/UseClassicElementToolBars"), false);
#endif
    init.Init(_T("General/UseTabbedPropertyEditor"), true);

    // Used in wxWidgets Location page of Setup Wizard
    init.Init(_T("General/FrameworkLocationMethod"), (long) 0); // 0 = specified location, 1 = wx-config, 2 = none
    init.Init(_T("General/WxConfigLocation"), wxString());
    init.Init(_T("General/UseWxConfigLocation"), false);
    init.Init(_T("General/SetupWizardRunLastVersion"), (long) 0);

    // Used in wxWidgets version page
    init.Init(_T("General/DefaultFrameworkVersion"), wxString(wbDEFAULT_WX_VERSION));

    // Used in wxWidgets compilers page
    init.Init(_T("General/VCVersion"), wxString(wxT("Version 6")));

    init.Init(_T("General/AutoSave"), true);
    init.Init(_T("General/AutoSaveInterval"), (long) 3);

    init.Init(_T("Templates/TemplateFilename"), wxString(wxT("")));
    init.Init(_T("Templates/UseTemplate"), false);
    init.Init(_T("Templates/RecentTemplates"), wxString(wxT("")));

    // TODO: we need to make sure that if we don't find the 2.6 manual, we load the 2.8 manual
    init.Init(_T("Files/FrameworkHelpFile"), wxString(wbDEFAULT_WXWIDGETS_MANUAL));
    init.Init(_T("Files/ExtraHelpFiles"), wxString(wxEmptyString));

    wxString customControlDefinitions;
    if (config.Read(_T("General/CustomControlDefinitions"), & customControlDefinitions))
        wxGetApp().SetCustomControlDefinitionsFilename(customControlDefinitions);

    wxString customCommandDefinitions;
    if (config.Read(_T("General/CustomCommandDefinitions"), & customCommandDefinitions))
        wxGetApp().SetCustomCommandDefinitionsFilename(customCommandDefinitions);

    // Read the projects last loaded
    config.SetPath(_T("ProjectFileHistory/"));

    pmGetProjectManager().GetProjectFiles().Clear();
    int n = 0;
    config.Read(_T("noProjects"), & n);
    if (n > 0)
    {
        int i;
        for (i = 0; i < n; i++)
        {
            wxString whichProject;
            whichProject.Printf(_T("project%d"), i);
            wxString file;
            config.Read(whichProject, & file);
            pmGetProjectManager().GetProjectFiles().Add(file);
        }
    }
    config.SetPath(_T("/"));

#if wbUSE_CONFIGURATION
    config.SetPath(_T("Paths"));
    wxGetApp().GetPaths().Load(config);
    config.SetPath(_T("/"));
#endif

    wxGetApp().GetToolBarCustomisationManager().Load(wxT("Toolbars"), config);

    bool runningProgram = false;
    config.Read(wxT("General/RunningProgram"), & runningProgram);

    // runningProgram should be zero if all is well. If 1,
    // it crashed during a run, so we should disable the auto-load
    // facility just in case it's trying to load a damaged file.
    if (runningProgram)
    {
        config.Write(wxT("General/LoadLastProject"), false);
    }

    config.Write(wxT("General/RunningProgram"), true);
    config.Flush();
    return true;
}

/// Write config settings
bool wbAppModule::SaveConfig(wxConfigBase& config)
{
#if pmUSE_AUI
    wxString perspective = pmGetProjectManager().GetAuiManager().SavePerspective();
    config.Write(wxT("Windows/Perspective"), perspective);
#endif

    config.Write(wxT("General/UseCount"), (long) wxGetApp().GetShareware().GetUseCount() + 1);

    config.Write(_T("General/CustomControlDefinitions"), wxGetApp().GetCustomControlDefinitionsFilename());
    config.Write(_T("General/CustomCommandDefinitions"), wxGetApp().GetCustomCommandDefinitionsFilename());

    // Causes a crash: restore when the crash is fixed
#if 0
    if (config.HasGroup(_T("ProjectFileHistory")))
        config.DeleteGroup(_T("ProjectFileHistory"));
#endif

    config.SetPath(_T("ProjectFileHistory/"));

    int n = pmGetProjectManager().GetProjectFiles().GetCount();
    config.Write(_T("noProjects"), (long) n);
    int i;
    for (i = 0; i < n; i++)
    {
        wxString whichProject;
        whichProject.Printf(_T("project%d"), i);
        config.Write(whichProject, wxString(pmGetProjectManager().GetProjectFiles()[i]));
    }
    config.SetPath(_T("/"));

#if wbUSE_CONFIGURATION
    config.SetPath(_T("Paths"));
    wxGetApp().GetPaths().Save(config);
    config.SetPath(_T("/"));
#endif

    wxGetApp().GetToolBarCustomisationManager().Save(wxT("Toolbars"), config);

    // Indicate that we're no longer running, so we know if the program
    // crashed last time around.
    config.Write(wxT("General/RunningProgram"), false);

    return true;
}

void wbAppModule::OnCopy(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    if (doc && doc->CanCopy())
        doc->Copy();
}

void wbAppModule::OnCut(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    if (dialogDoc)
    {
        wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
        if (view)
        {
            view->ClosePropertyEditorControls();
        }
    }

    if (doc && doc->CanCut())
        doc->Cut();
}

void wbAppModule::OnPaste(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* clipboard = pmGetProjectManager().GetTreeClipboard();
    if (clipboard && doc)
    {
        if (clipboard->CanPaste(doc, NULL))
            pmGetProjectManager().PasteNote(doc, NULL);
        else if (clipboard->CanPaste(doc->GetParent(), doc))
            pmGetProjectManager().PasteNote(doc->GetParent(), doc);
    }
}

void wbAppModule::OnPastePreservingIdentifiers(wxCommandEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* clipboard = pmGetProjectManager().GetTreeClipboard();
    if (clipboard && doc)
    {
        // Pretend we're in a drag operation, so as to not change the
        // identifiers.
        pmGetProjectManager().SetPasteInDrag(true);

        if (clipboard->CanPaste(doc, NULL))
            pmGetProjectManager().PasteNote(doc, NULL);
        else if (clipboard->CanPaste(doc->GetParent(), doc))
            pmGetProjectManager().PasteNote(doc->GetParent(), doc);

        pmGetProjectManager().SetPasteInDrag(false);
    }
}

void wbAppModule::OnUpdateCopy(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCopy() );
}

void wbAppModule::OnUpdateCut(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    event.Enable( (doc != NULL) && doc->CanCut() );
}

void wbAppModule::OnUpdatePaste(wxUpdateUIEvent& event)
{
    pmDocument* doc = pmGetProjectManager().GetSelectedDocument();
    pmDocument* clipboard = pmGetProjectManager().GetTreeClipboard();
    event.Enable( (doc != NULL)  && (clipboard != NULL) &&
                    (clipboard->CanPaste(doc, NULL) || (doc->GetParent() && clipboard->CanPaste(doc->GetParent(), doc))) );
}

#if 0
void wbAppModule::OnSaveAs(wxCommandEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (project)
        SaveAs(project);
}

void wbAppModule::OnUpdateSaveAs(wxUpdateUIEvent& event)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    event.Enable(project != NULL);
}

/// Implements SaveAs
bool wbAppModule::SaveAs(pmProject* project)
{
    wxString wildcard = wxT("*.") + pmGetProjectManager().GetProjectExtension();
    wxFileDialog dialog(wxTheApp->GetTopWindow(), _("Save Project As"), wxPathOnly(project->GetFilename()), wxFileNameFromPath(project->GetFilename()),
        wildcard, wxFD_SAVE|wxFD_OVERWRITE_PROMPT);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString path = dialog.GetPath();
        wxString folder = wxPathOnly(path);
        wxString oldFolder = project->GetProjectFolder();
        wxString filename = wxFileNameFromPath(path);
        if (folder == oldFolder)
        {
            // No copying necessary since it's the same folder.
            if (project->SaveIndex(path))
            {
                project->SetFilename(path);
                return true;
            }
            else
                return false;
        }
        else
        {
            if (SaveAs(project, project->GetProjectRootNode(), oldFolder, folder))
            {
                project->SetModified(true);
                if (project->SaveIndex(path))
                {
                    project->SetFilename(path);
                    return true;
                }
                else
                    return false;
            }
            else
                return false;
        }
    }
    return false;
}

bool wbAppModule::SaveAs(pmProject* project, pmDocument* doc, const wxString& oldFolder, const wxString& newFolder)
{
}
#endif


#if pmUSE_AUI
/// Allow DnD between panes
void wbAppModule::OnAllowNotebookDnD(wxAuiNotebookEvent& evt)
{
    wxAuiNotebook* nb = (wxAuiNotebook*) evt.GetEventObject();
    if (nb->GetPageCount() > 1)
        evt.Allow();
    else
        evt.Veto();
}

/// Notebook close
void wbAppModule::OnNotebookClose(wxAuiNotebookEvent& evt)
{
    evt.Veto();
}
#endif

#if 0

// General settings page. NOW IN SEPARATE FILE

IMPLEMENT_CLASS(wbGeneralSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(wbGeneralSettingsPage, pmSettingsPage)
EVT_BUTTON(ID_GENERAL_SETTINGS_UPDATE_FILE_ASSOCIATION, wbGeneralSettingsPage::OnRefreshFileAssociation)
END_EVENT_TABLE()

wbGeneralSettingsPage::wbGeneralSettingsPage(wxWindow *parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
        long style):
        pmSettingsPage(parent, id, pos, size, style)
{
    CreateControls();
}

void wbGeneralSettingsPage::CreateControls()
{
    wxConfigBase* c = pmGetProjectManager().GetConfig();

    wxWindow* parent = this;

//////// BEGIN GENERATED CODE

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item3 = new wxStaticBox( parent, -1, _("General settings") );
    wxStaticBoxSizer *item2 = new wxStaticBoxSizer( item3, wxVERTICAL );

    // wxBoxSizer *item5 = new wxBoxSizer( wxVERTICAL );
    wxSizer* item5 = new wxFlexGridSizer(2);
    ((wxFlexGridSizer*) item5)->AddGrowableCol(0);
    ((wxFlexGridSizer*) item5)->AddGrowableCol(1);

    wxCheckBox *item6 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT, _("&Load last projects on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item6, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item7 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS, _("&View multiple projects"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item18 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_LEAVE_BACKUPS, _("Leave &project backups (.bak)"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item18, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item22 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_USE_IMAGE_PREVIEWS, _("Create image pre&views (.prv)"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item22, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item23 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE, _("Clear &undo history on save"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item23, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item8 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG, _("Show &welcome dialog on startup"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item17 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_EXPAND_ELEMENTS, _("&Expand elements when selected"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item17, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );


    wxCheckBox *item19 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_BUILD_FRAMEWORK_PROMPT, _("&Prompt to build framework"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item19, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *itemAutoReload = new wxCheckBox( parent, ID_GENERAL_SETTINGS_AUTO_FILE_RELOAD, _("Reload &modified sources"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( itemAutoReload, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item20 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_RELOAD_FILE_PROMPT, _("Prompt to &reload modified sources"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item20, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item21 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_MISC_CHECKING_PROMPT, _("Warn about project problems"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item11 = new wxCheckBox( parent, ID_GENERAL_SETTINGS_USE_DIALOG_UNITS, _("Use dialog &units"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *useLocalTempDirCheckBox = new wxCheckBox( parent, ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIR, _("Use &local temp directory for file saving"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( useLocalTempDirCheckBox, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *showOutputWindowDuringBuild = new wxCheckBox( parent, ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD, _("Show output window &during build"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( showOutputWindowDuringBuild, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *hideOutputWindowAfterBuild = new wxCheckBox( parent, ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD, _("&Hide output window after build"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( hideOutputWindowAfterBuild, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *colourProperties = new wxCheckBox( parent, ID_GENERAL_SETTINGS_COLOUR_PROPERTIES, _("Use property &colouring"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( colourProperties, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *filenameCaseProperties = new wxCheckBox( parent, ID_GENERAL_SETTINGS_FILENAME_CASE, _("Preserve generated &filename case"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( filenameCaseProperties, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

#if wbUSE_TOOL_PALETTE
    wxCheckBox *classicToolbars = new wxCheckBox( parent, ID_GENERAL_SETTINGS_CLASSIC_TOOLBARS, _("Use classic element &toolbars"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( classicToolbars, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    wxCheckBox *compactPalette = new wxCheckBox( parent, ID_GENERAL_SETTINGS_COMPACT_PALETTE, _("Use compact &palette"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( compactPalette, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *tabbedPropertyEditor = new wxCheckBox( parent, ID_GENERAL_SETTINGS_TABBED_PROPERTY_EDITOR, _("Use tabbed property edit&or"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( tabbedPropertyEditor, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item2->Add( item5, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item5 = new wxBoxSizer( wxVERTICAL );

    wxString propertyEditorChoices[] = {
        _("To the left of the editor"),
        _("To the right of the editor")
    };

    wxRadioBox *propEditorPosition = new wxRadioBox( parent, ID_GENERAL_SETTINGS_PROPERTY_EDITOR_POSITION, _("&Property editor position:"), wxDefaultPosition, wxDefaultSize, 2,
        propertyEditorChoices, 2, wxRA_SPECIFY_COLS);

    item5->Add( propEditorPosition, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText* languageLabel = new wxStaticText( parent, wxID_STATIC, _("&Language:"));
    item5->Add( languageLabel, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
    wxComboBox *languageCombo = new wxComboBox( parent, ID_GENERAL_SETTINGS_LANGUAGE, wxEmptyString, wxDefaultPosition, wxSize(220,-1), wxGetApp().GetLanguages(), wxCB_READONLY );
    item5->Add( languageCombo, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item2->Add( item5, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );


    /// BEGIN AUTOSAVE

    wxBoxSizer* autoSaveSizer = new wxBoxSizer(wxHORIZONTAL);
    item5->Add(autoSaveSizer, 0, 0);

    wxCheckBox* autoSaveCheckBox = new wxCheckBox(parent, ID_GENERAL_SETTINGS_AUTOSAVE, _("&Auto-save every"));
    wxSpinCtrl* autoSaveMins = new wxSpinCtrl(parent, ID_GENERAL_SETTINGS_AUTOSAVE_MINS, wxEmptyString,
        wxDefaultPosition, wxSize(60, -1), wxSP_ARROW_KEYS, 0, 100, 3);
    wxStaticText* autoSaveStatic = new wxStaticText(parent, wxID_ANY, _("minutes"));
    autoSaveSizer->Add(autoSaveCheckBox, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5);
    autoSaveSizer->Add(autoSaveMins, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5);
    autoSaveSizer->Add(autoSaveStatic, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5);

    wxCheckBox* suppressRecoveryCheckBox = new wxCheckBox(parent, ID_GENERAL_SETTINGS_SUPPRESS_RECOVERY, _("&Suppress file recovery if another copy of DialogBlocks is running"));
    item5->Add(suppressRecoveryCheckBox, 0, wxALL, 5);

#ifdef __WXMSW__
    wxButton* refreshFileAssociationButton = new wxButton(parent, ID_GENERAL_SETTINGS_UPDATE_FILE_ASSOCIATION, _("&Restore File Associations"));
    wbSetHelpText(this, ID_GENERAL_SETTINGS_UPDATE_FILE_ASSOCIATION,
        _("Click to reassociate the .pjd extension with DialogBlocks."));
    item5->Add( refreshFileAssociationButton, 0, wxALL, 5 );
#endif

    /// END AUTOSAVE

    item1->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//    item1->Add( 10, 10, 0, wxALIGN_CENTRE, 5 );
#if 0
    wxStaticBox *item13 = new wxStaticBox( parent, -1, _("Search options") );
    wxStaticBoxSizer *item12 = new wxStaticBoxSizer( item13, wxHORIZONTAL );

    wxCheckBox *item14 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_IGNORE_CASE, _("&Ignore case"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item14, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxCheckBox *item15 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_TITLES_ONLY, _("Search &titles only"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item15, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxCheckBox *item16 = new wxCheckBox( parent, ID_SEARCH_SETTINGS_UNDER_SELECTION, _("Search under se&lection"), wxDefaultPosition, wxDefaultSize, 0 );
    item12->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 );

    item1->Add( item12, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//////// END GENERATED CODE

    // Set validators
    FindWindow( ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT )->SetValidator(
        wxConfigValidator(_T("General/LoadLastProject"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_LOAD_LAST_DOCUMENT,
        _("If checked, the last saved project will be loaded on startup."));

    FindWindow( ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS )->SetValidator(
        wxConfigValidator(_T("General/ViewMultipleProjects"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_VIEW_MULTIPLE_PROJECTS,
        _("If checked, you can open multiple projects simultaneously."));

    FindWindow( ID_GENERAL_SETTINGS_LEAVE_BACKUPS )->SetValidator(
        wxConfigValidator(_T("General/LeaveProjectBackups"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_LEAVE_BACKUPS,
        _("If checked, leaves the previous project file state as a .bak file."));

    FindWindow( ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE )->SetValidator(
        wxConfigValidator(_T("General/ClearUndoOnSave"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_CLEAR_UNDO_ON_SAVE,
        _("If checked, clears the undo history after saving the project."));

    FindWindow( ID_GENERAL_SETTINGS_USE_IMAGE_PREVIEWS )->SetValidator(
        wxConfigValidator(_T("General/UseImagePreviews"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_USE_IMAGE_PREVIEWS,
        _("If checked, creates .prv preview files for image folder thumbnails."));

    FindWindow( ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG )->SetValidator(
        wxConfigValidator(_T("General/ShowWelcomeDialog"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_SHOW_WELCOME_DIALOG,
        _("If checked, the welcome dialog will be shown on startup."));

    FindWindow( ID_GENERAL_SETTINGS_USE_DIALOG_UNITS )->SetValidator(
        wxConfigValidator(_T("General/UseDialogUnits"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_USE_DIALOG_UNITS,
        _("If checked, new and imported dialogs will use dialog units."));

    FindWindow( ID_GENERAL_SETTINGS_EXPAND_ELEMENTS )->SetValidator(
        wxConfigValidator(_T("General/ExpandElementsOnSelection"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_EXPAND_ELEMENTS,
        _("If checked, an element's children will be shown on selection."));

#if 0
    FindWindow( ID_GENERAL_SETTINGS_SHOW_TOOLTIPS )->SetValidator(
        wxConfigValidator(_T("General/UseToolTips"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_SHOW_TOOLTIPS,
        _("If checked, DialogBlocks dialogs will show tooltips."));
#endif

#if 0
    FindWindow( ID_GENERAL_SETTINGS_SAVE_AS_XML )->SetValidator(
        wxConfigValidator(_T("General/SaveAsXML"), wxVAL_BOOL, c));
#endif

#if 0
    wbSetHelpText(this, ID_GENERAL_SETTINGS_SAVE_AS_XML,
        _("If checked, DialogBlocks projects will be saved as XML. Binary is faster."));
#endif

    FindWindow( ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIR )->SetValidator(
        wxConfigValidator(_T("General/UseSystemTempDir"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_USE_LOCAL_TEMP_DIR,
        _("If checked, DialogBlocks will write to a local temporary directory before writing to the network."));

    FindWindow( ID_GENERAL_SETTINGS_PROPERTY_EDITOR_POSITION )->SetValidator(
        wxConfigValidator(_T("General/PropertyEditorPosition"), wxVAL_LONG, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_PROPERTY_EDITOR_POSITION,
        _("Choose the position of the property editor."));

    FindWindow( ID_GENERAL_SETTINGS_BUILD_FRAMEWORK_PROMPT )->SetValidator(
        wxConfigValidator(_T("General/PromptToBuildFramework"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_BUILD_FRAMEWORK_PROMPT,
        _("Check to verify if wxWidgets is built before building your project."));

    FindWindow( ID_GENERAL_SETTINGS_RELOAD_FILE_PROMPT )->SetValidator(
        wxConfigValidator(_T("General/PromptForReload"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_RELOAD_FILE_PROMPT,
        _("Check to prompt for source reloading, clear to reload quietly."));

    FindWindow(ID_GENERAL_SETTINGS_AUTO_FILE_RELOAD)->SetValidator(
        wxConfigValidator(_T("General/AutoReloadModifiedFiles"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_AUTO_FILE_RELOAD,
        _("Check to reload files that have been modified externally."));
    
    FindWindow( ID_GENERAL_SETTINGS_MISC_CHECKING_PROMPT )->SetValidator(
        wxConfigValidator(_T("General/PromptForProjectProblems"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_MISC_CHECKING_PROMPT,
        _("Check to prompt for miscellaneous project problems."));

    FindWindow( ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD )->SetValidator(
        wxConfigValidator(_T("General/ShowOutputWindowDuringBuild"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_SHOW_OUTPUT_WINDOW_DURING_BUILD,
        _("Check to show the output window during builds."));

    FindWindow( ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD )->SetValidator(
        wxConfigValidator(_T("General/HideOutputWindowAfterBuild"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_HIDE_OUTPUT_WINDOW_AFTER_BUILD,
        _("Check to hide the output window after a build."));

    FindWindow( ID_GENERAL_SETTINGS_COLOUR_PROPERTIES )->SetValidator(
        wxConfigValidator(_T("General/ColourProperties"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_COLOUR_PROPERTIES,
        _("Check to have properties coloured according to category."));

    FindWindow( ID_GENERAL_SETTINGS_FILENAME_CASE )->SetValidator(
        wxConfigValidator(_T("General/PreserveFilenameCase"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_FILENAME_CASE,
        _("Check to preserve generated filename case instead of converting to lower case."));

#if wbUSE_TOOL_PALETTE
    FindWindow( ID_GENERAL_SETTINGS_CLASSIC_TOOLBARS )->SetValidator(
        wxConfigValidator(_T("General/UseClassicElementToolBars"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_CLASSIC_TOOLBARS,
        _("Check to use old-style element toolbars (requires restart)."));
#endif

    FindWindow( ID_GENERAL_SETTINGS_COMPACT_PALETTE )->SetValidator(
        wxConfigValidator(_T("General/UseCompactPalette"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_COMPACT_PALETTE,
        _("Check to use a more compact palette to reclaim some vertical pixels (requires restart)."));

    FindWindow( ID_GENERAL_SETTINGS_TABBED_PROPERTY_EDITOR )->SetValidator(
        wxConfigValidator(_T("General/UseTabbedPropertyEditor"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_TABBED_PROPERTY_EDITOR,
        _("Check to use tabbed property editor (requires restart)."));

    // Language
    FindWindow( ID_GENERAL_SETTINGS_LANGUAGE )->SetValidator(
        wxConfigValidator(_T("General/Language"), wxVAL_STRING, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_LANGUAGE,
        _("Choose a language."));


    FindWindow( ID_GENERAL_SETTINGS_AUTOSAVE )->SetValidator(
        wxConfigValidator(_T("General/AutoSave"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_AUTOSAVE,
        _("Check to auto-save every few minutes."));

    FindWindow( ID_GENERAL_SETTINGS_AUTOSAVE_MINS )->SetValidator(
        wxConfigValidator(_T("General/AutoSaveInterval"), wxVAL_LONG, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_AUTOSAVE_MINS,
        _("Enter the minutes between auto-saves."));

    FindWindow( ID_GENERAL_SETTINGS_SUPPRESS_RECOVERY )->SetValidator(
        wxConfigValidator(_T("General/SuppressFileRecoveryForMultipleCopies"), wxVAL_BOOL, c));

    wbSetHelpText(this, ID_GENERAL_SETTINGS_SUPPRESS_RECOVERY,
        _("Check to avoid spurious auto-save warnings if another copy of DialogBlocks is running."));

    SetHelpText(_("The general settings dialog allows you to adjust a variety of settings."));

    SetSizer(item0);
    SetAutoLayout( true );
    item0->Fit(this);
}


bool wbGeneralSettingsPage::TransferDataFromWindow()
{
    bool oldColourPropertiesValue = pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties"));
    pmSettingsPage::TransferDataFromWindow();

    bool saveAsXML = true;
    pmGetProjectManager().GetConfigValue(wxT("General/SaveAsXML"), saveAsXML);
    pmGetProjectManager().SetIOMethod(saveAsXML ? pmFILE_IO_ASCII : pmFILE_IO_BINARY);

    bool newColourPropertiesValue = pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties"));

    if (oldColourPropertiesValue != newColourPropertiesValue)
        wbPropertyEditor::SetupColours();

    return true;
}

void wbGeneralSettingsPage::OnRefreshFileAssociation(wxCommandEvent& event)
{
    int ans = wxMessageBox(_("This operation will reassociate the .pjd file extension with the current DialogBlocks executable.\n\nContinue?"),
        _("File Association"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
    if (ans == wxYES)
    {
        if (wxGetApp().RegisterDialogBlocksAssociation(wxGetApp().GetAppDir()))
        {
            wxMessageBox(_("File extension association succeeded."), _("File Association"), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        }
        else
        {
            wxMessageBox(_("Sorry, there was a problem associating the file extension."), _("File Association"), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        }
    }

}

#endif

/*
 * Custom project manager class
 */

/// Override to append to the frame title
wxString wbProjectManager::GetFrameTitle(pmDocument* doc)
{
#if 1
    wxString appName;

    if (!wxGetApp().GetShareware().IsRegistered())
        appName = GetAppTitle() + wxString(wxT(" ")) + _("[UNREGISTERED]");
    else
        appName = wxGetApp().GetShareware().GetCurrentEditionProgramName();

    wxString projectName;
    wxString documentName;

    if (doc)
    {
        if (doc->GetProject())
            projectName = doc->GetProject()->GetProjectName();

        wxString title(GetAppTitle());
        if (doc->GetParent() && doc->GetParent()->GetParent())
        {
            documentName = wxT(" - [");
            documentName += doc->GetEffectiveName();
            if (doc->IsModified())
                documentName += wxT("*");
            documentName += wxT("]");
        }
    }

    wxString title;

    if (!projectName.IsEmpty())
        title = projectName + wxT(" - ") + appName;
    else
        title = appName;

    if (!documentName.IsEmpty())
        title += documentName;

#else
    wxString title = pmProjectManager::GetFrameTitle(doc);

    wxString appName = title.BeforeFirst(wxT(' '));
    wxString secondPart ;
    if (appName != title)
        secondPart = wxT(' ') + title.AfterFirst(wxT(' '));

    if (!wxGetApp().GetShareware().IsRegistered())
        appName += wxString(wxT(" ")) + _("[UNREGISTERED]");
    else
        appName = wxString(wxT(" ")) + wxGetApp().GetShareware().GetCurrentEditionProgramName();

    title = appName + secondPart;
#endif

    return title;
}

// Make first letter of each word (following a space)
// lower case
static void wbMakeInitialLetterLowerCase(wxString& s)
{
    size_t len = s.Length();
    size_t i;
    for (i = 0; i < len; i++)
    {
        if (i > 0 && s[i-1] == wxT(' '))
            s[i] = wxTolower(s[i]);
    }
}

/// Allows the application to process online help invocation.
/// Return true if you process with the string.
bool wbProjectManager::OnHelp(const wxString& helpString, wxWindow* modalParent)
{
    wxString s(helpString);
    // wxHtmlHelpController requires the case to be identical
    if (helpString == wxT("/ Settings") || helpString == wxT("Settings"))
        s = wxTRANSLATE("Settings dialog");
    else
        wbMakeInitialLetterLowerCase(s);
    if (pmProjectManager::OnHelp(s, modalParent))
        return true;

    wxGetApp().ShowHelp(s, modalParent);
    return true;
}

/// Creates the document context menu.
wxMenu* wbProjectManager::CreateDocumentContextMenu(pmDocument* doc)
{
    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT, true /* capitalize first */);

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(doc->GetProject());
    if (!clientData)
    {
        wxMenu* menu = new wxMenu();
        menu->Append(wxID_NEW, _("&New Project..."));
        menu->Append(wxID_OPEN, _("&Open Project..."));
        return menu;
    }

    // Create the tree edit menu
    wxMenu* menu = new wxMenu();

#if wbUSE_SOURCEEDITOR
    if (doc->IsDescendant(clientData->GetSourcesRootNode()))
    {
        menu->Append(wbID_ADD_SOURCE_FILES, wxString(_("&Add Source Files...")));
    }
#endif
#if wbUSE_RESOURCES_FOLDER
    if (clientData->GetResourcesRootNode() && doc->IsDescendant(clientData->GetResourcesRootNode()))
    {
        menu->Append(wbID_ADD_RESOURCE_FILES, wxString(_("&Add Resource Files...")));
    }
#endif
    if (doc->IsDescendant(clientData->GetBitmapsRootNode()))
    {
        menu->Append(wbID_ADD_IMAGE_FILES, wxString(_("&Add Image Files...")));
    }
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    if (dialogDoc && dialogDoc->GetProxy())
    {
        if (dialogDoc->GetProxy()->GetClassInfo() == CLASSINFO(wbDialogProxy) ||
            dialogDoc->GetProxy()->GetClassInfo() == CLASSINFO(wbWizardProxy) ||
            dialogDoc->GetProxy()->GetClassInfo() == CLASSINFO(wbFrameProxy) ||
            dialogDoc->GetProxy()->GetClassInfo() == CLASSINFO(wbAppProxy))
        {
            menu->Append(wbID_TEST_DIALOG, wxString(_("&Test")));
            if (dialogDoc->GetProxy()->GetClassInfo() != CLASSINFO(wbAppProxy))
            {
                menu->Append(wbID_TEST_XRC, wxString(_("Test with &XRC")));
                menu->Append(wbID_REFRESH_LAYOUT, wxString(_("&Refresh")));
            }
            menu->AppendSeparator();
        }
    }

#if wbUSE_CUSTOM_COMMANDS
    wxString eventName;
    if (dialogDoc)
        eventName = wxT("element-context-menu");
    else
        eventName = wxT("file-context-menu");

    if (!eventName.IsEmpty())
    {
        int count = 0;
        wxObjectList::compatibility_iterator node = wxGetApp().GetCustomCommandDefinitions().GetDefinitions().GetFirst();
        while (node)
        {
            wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
            if (def->m_events.Index(eventName) != wxNOT_FOUND)
            {
                count ++;
                //if (count == 1)
                //    menu->AppendSeparator();
                menu->Append(wbID_CONTENT_MENU_CUSTOM_FIRST+count, def->m_name);
            }
            node = node->GetNext();
        }
        if (count > 0)
            menu->AppendSeparator();
    }
#endif

#if 1
    if (dialogDoc && doc->IsDescendant(clientData->GetDialogsRootNode()))
    {
        menu->Append(wbID_ADD_ELEMENT, wxString(_("&Add Element...")));

        // Don't replace top-level object
        if (dialogDoc->GetProxy() && dialogDoc->GetProxy()->GetParent())
            menu->Append(wbID_REPLACE_ELEMENT, wxString(_("&Replace Element...")));
    }
#endif
    menu->Append(pmID_DOC_NEW, wxString(_("&New")) + wxT(" ") + docName + wxT("..."));
    menu->AppendSeparator();
    if (doc->GetProject()->GetProjectRootNode() == doc)
    {
        menu->Append(wxID_CLOSE, wxT("Close &Project"));
        menu->AppendSeparator();
    }
    menu->Append(pmID_TREE_CUT, _("Cu&t"));
    menu->Append(pmID_TREE_COPY, _("C&opy"));
    menu->AppendSeparator();
    menu->Append(pmID_TREE_PASTE_BEFORE, _("Paste &Before This Document"));
    menu->Append(pmID_TREE_PASTE_AFTER, _("Paste &After This Document"));
    menu->Append(pmID_TREE_PASTE_AS_CHILD, _("Paste As &Child of This Document"));
    menu->AppendSeparator();
    menu->Append(pmID_TREE_DELETE, _("&Delete"));
    menu->AppendSeparator();
    menu->Append(pmID_TREE_RENAME, _("&Rename Document..."));
    if (doc->IsFolder())
    {
        menu->Append(wbID_SORT_ITEMS, _("&Sort Children"));
    }

    menu->AppendSeparator();

    menu->Append(pmID_DOCUMENT_PROPERTIES, _("&Properties..."));
    return menu;
}

/// Create the main frame. The position and size will be take
/// from GetMainWindowRect() which will have been read in from config,
/// or will take default values.
pmFrame* wbProjectManager::CreateMainFrame(wxWindowID windowId, const wxString& title, const wxIcon& icon, long style)
{
    //    wxLogDebug(wxT("Frame size before %d, %d"), m_mainWindowRect.GetSize().x, m_mainWindowRect.GetSize().y);
    pmFrame* frame = new wbFrame(NULL, windowId, title,
        m_mainWindowRect.GetPosition(), m_mainWindowRect.GetSize(),
        style);
    //    wxLogDebug(wxT("Frame size after %d, %d"), frame->GetSize().x, frame->GetSize().y);

    frame->SetIcon(icon);

    switch (m_mainWindowStatus)
    {
    case pmSHOW_STATUS_MAXIMIZED:
        {
#if !(defined(__WXGTK__) && !defined(__WXGTK20__))
            frame->Maximize(true);
#endif
            break;
        }
    case pmSHOW_STATUS_MINIMIZED:
        {
            frame->Iconize(true);
            break;
        }
    default:
    case pmSHOW_STATUS_NORMAL:
        {
            break;
        }
    }

    return frame;
}

// Create a new undocked frame, and any container window
pmFrame* wbProjectManager::CreateUndockedFrame(wxRect* rect)
{
    wxPoint pos = wxDefaultPosition;
    wxSize sz = wxDefaultSize;
    if (rect)
    {
        pos.x = rect->x;
        pos.y = rect->y;
        sz.x = rect->width;
        sz.y = rect->height;
    }

    pmFrame* frame = new wbFrame(NULL, -1,
        _("Undocked Frame"), pos, sz, wxDEFAULT_FRAME_STYLE);

    pmMultiDocumentContainerWindow* container = new pmMultiDocumentContainerWindow(false, frame, -1,
        wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);

    frame->SetMultiDocumentContainerWindow(container);

    if (wxTheApp->GetTopWindow() && wxTheApp->GetTopWindow()->IsKindOf(CLASSINFO(wxFrame)))
    {
        wxFrame* topFrame = (wxFrame*) wxTheApp->GetTopWindow();
        frame->SetIcon(topFrame->GetIcon());
    }
    frame->SetJustUndocked(true);

    CreateMenuBar(frame, true);
    CreateToolBar(frame, true);

    return frame;
}

/// Creates the toolbar.
bool wbProjectManager::CreateToolBar(wxFrame* parent, bool WXUNUSED(undockedFrame))
{
    return wxGetApp().RecreateToolBar((wbFrame*) parent);
}

/// Override to create an output window.
wxWindow* wbProjectManager::CreateOutputWindow(wxFrame* frame, wxWindow* parent)
{
#if pmUSE_AUI
    long style = (wxAUI_NB_TAB_EXTERNAL_MOVE|wxAUI_NB_DEFAULT_STYLE|wxNO_BORDER) &
        ~(wxAUI_NB_CLOSE_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_CLOSE_ON_ALL_TABS);
#else
    long style = wxSUNKEN_BORDER;
#endif

    return new wbOutputWindow(parent, -1, wxDefaultPosition, wxDefaultSize, style);
}

// Launch file or document.
int wbProjectManager::ExecuteFile(const wxString& location, wxWindow* WXUNUSED(parentWindow))
{
    if (wbExecuteFile(location))
        return 0;
    else
        return -1;
}

/*
 * Art provider class
 */

// ----------------------------------------------------------------------------
// helper macros
// ----------------------------------------------------------------------------

// Standard macro for getting a resource from XPM file:
#define ART(artId, xpmRc) \
    if ( id == artId ) return wxBitmap(xpmRc##_xpm);

// Compatibility hack to use wxApp::GetStdIcon of overriden by the user
#if WXWIN_COMPATIBILITY_2_2
    #define GET_STD_ICON_FROM_APP(iconId) \
        if ( client == wxART_MESSAGE_BOX ) \
        { \
            wxIcon icon = wxTheApp->GetStdIcon(iconId); \
            if ( icon.Ok() ) \
            { \
                wxBitmap bmp; \
                bmp.CopyFromIcon(icon); \
                return bmp; \
            } \
        }
#else
    #define GET_STD_ICON_FROM_APP(iconId)
#endif

// There are two ways of getting the standard icon: either via XPMs or via
// wxIcon ctor. This depends on the platform:
#if defined(__WXUNIVERSAL__)
    #define CREATE_STD_ICON(iconId, xpmRc) return wxNullBitmap;
#elif defined(__WXGTK__) || defined(__WXMOTIF__)
    #define CREATE_STD_ICON(iconId, xpmRc) return wxBitmap(xpmRc##_xpm);
#else
    #define CREATE_STD_ICON(iconId, xpmRc) \
        { \
            wxIcon icon(_T(iconId)); \
            wxBitmap bmp; \
            bmp.CopyFromIcon(icon); \
            return bmp; \
        }
#endif

// Macro used in CreateBitmap to get wxICON_FOO icons:
#define ART_MSGBOX(artId, iconId, xpmRc) \
    if ( id == artId ) \
    { \
        GET_STD_ICON_FROM_APP(iconId) \
        CREATE_STD_ICON(#iconId, xpmRc) \
    }


// ----------------------------------------------------------------------------
// XPMs with the art
// ----------------------------------------------------------------------------

// XPM hack: make the arrays const
//#define static static const

#include "bitmaps/helpback.xpm"
// #include "bitmaps/helpbook.xpm"
#include "bitmaps/helpdown.xpm"
#include "bitmaps/helpforward.xpm"
#include "bitmaps/helpoptions.xpm"
// #include "bitmaps/helppage.xpm"
#include "bitmaps/helpsidepanel.xpm"
#include "bitmaps/helpup.xpm"
#include "bitmaps/helpuplevel.xpm"
#include "bitmaps/helpicon.xpm"

//#undef static

// ----------------------------------------------------------------------------
// CreateBitmap routine
// ----------------------------------------------------------------------------

wxBitmap wbArtProvider::CreateBitmap(const wxArtID& id,
                                            const wxArtClient& client,
                                            const wxSize& WXUNUSED(size))
{
#if wxUSE_HTML
    ART(wxART_HELP_SIDE_PANEL,                     helpsidepanel)
    ART(wxART_HELP_SETTINGS,                       helpoptions)
    ART(wxART_HELP_BOOK,                           helpbook)
    ART(wxART_HELP_FOLDER,                         helpbook)
    ART(wxART_HELP_PAGE,                           helppage)
#endif // wxUSE_HTML
    //ART(wxART_ADD_BOOKMARK,                        addbookm)
    //ART(wxART_DEL_BOOKMARK,                        delbookm)
    ART(wxART_GO_BACK,                             helpback)
    ART(wxART_GO_FORWARD,                          helpforward)
    ART(wxART_GO_UP,                               helpup)
    ART(wxART_GO_DOWN,                             helpdown)
    ART(wxART_GO_TO_PARENT,                        helpuplevel)
    if (client == wxART_HELP_BROWSER)
    {
        ART(wxART_FRAME_ICON,                          helpicon)
        ART(wxART_HELP,                          helpicon)
    }

    //ART(wxART_GO_HOME,                             home)

    // Any wxWidgets icons not implemented here
    // will be provided by the default art provider.
    return wxNullBitmap;
}

/*
 * Custom frame class
 */

IMPLEMENT_CLASS(wbFrame, pmFrame)

BEGIN_EVENT_TABLE(wbFrame, pmFrame)
    EVT_ACTIVATE(wbFrame::OnActivate)
    EVT_IDLE(wbFrame::OnIdle)
#if pmUSE_AUI
    EVT_AUINOTEBOOK_PAGE_CHANGED(pmID_WINDOW_CLIENT_AREA_NOTEBOOK, wbFrame::OnClientAreaTabChanged)
#else
    EVT_NOTEBOOK_PAGE_CHANGED(pmID_WINDOW_CLIENT_AREA_NOTEBOOK, wbFrame::OnClientAreaTabChanged)
#endif
    EVT_MENU(wbID_TOGGLE_STATUSBAR, wbFrame::OnToggleStatusBar)
    EVT_UPDATE_UI(wbID_TOGGLE_STATUSBAR, wbFrame::OnUpdateToggleStatusBar)
    EVT_MENU(wbID_TOGGLE_TOOLBAR, wbFrame::OnToggleToolBar)
    EVT_UPDATE_UI(wbID_TOGGLE_TOOLBAR, wbFrame::OnUpdateToggleToolBar)
    EVT_MENU(wbID_CUSTOMIZE_TOOLBARS, wbFrame::OnCustomizeToolBars)
    EVT_MENU(wxID_CUSTOMIZE_TOOLBAR, wbFrame::OnCustomiseThisToolBar)
    EVT_MENU(wbID_SHOW_FULLSCREEN, wbFrame::OnShowFullScreen)
    EVT_UPDATE_UI(wbID_SHOW_FULLSCREEN, wbFrame::OnUpdateShowFullScreen)
END_EVENT_TABLE()

// Define my frame constructor
wbFrame::wbFrame(wxFrame *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size,
    long style):
  pmFrame(parent, id, title, pos, size, style)
{
}

void wbFrame::OnActivate(wxActivateEvent& event)
{
    event.Skip();

    if (!event.GetActive())
        return;

    bool autoReload = pmGetProjectManager().GetConfigValueBool(wxT("General/AutoReloadModifiedFiles"));
    wbDialogModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (module && autoReload)
        module->CheckFilesUpdated();
}

// Make sure the correct toolbars are showing for the active view
void wbFrame::OnIdle(wxIdleEvent& event)
{

#if wbUSE_CONFIGURATION
    if (IsMainFrame() && wxGetApp().HandleProcessInput())
        event.RequestMore();
#endif

    if (IsMainFrame() && pmGetProjectManager().GetConfig() && pmGetProjectManager().GetConfigValueBool(wxT("General/AutoSave")))
    {
        static bool s_autoSaving = false;

        // Don't loop if idle processing is called
        if (!s_autoSaving)
        {
            s_autoSaving = true;

            long autoSaveInterval = pmGetProjectManager().GetConfigValueLong(wxT("General/AutoSaveInterval"));
            if (wxGetApp().GetAutoSave().ShouldAutoSave(autoSaveInterval))
            {
                wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
                while (node)
                {
                    pmProject* project = (pmProject*) node->GetData();
                    wxString filename = project->GetFilename();

                    if (project->IsModified())
                    {
                        wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
                        if (clientData)
                            clientData->SetAutoSaving(true);

                        wxString autoSaveFile = wxGetApp().GetAutoSave().GetAutoSaveFileName(filename);

                        wxBusyCursor busy;
                        wbFrame* frame = wxDynamicCast(wxGetApp().GetTopWindow(), wbFrame);
                        if (frame && frame->GetStatusBar())
                        {
                            frame->GetStatusBar()->PushStatusText(_("Auto-saving, please wait..."));
                            frame->GetStatusBar()->Update();
                        }

                        bool success = project->DoSaveIndex(autoSaveFile, true /* suppress handlers */, true /* forceNoBackup */);
                        if (success)
                            wxGetApp().GetAutoSave().RecordAutoSaveInfo(wxT("AutoSaveFiles"), * pmGetProjectManager().GetConfig(), filename, autoSaveFile);
                        else
                            wxGetApp().GetAutoSave().ClearAutoSaveInfo(wxT("AutoSaveFiles"), * pmGetProjectManager().GetConfig(), filename);

                        if (frame && frame->GetStatusBar())
                            frame->GetStatusBar()->PopStatusText();

                        if (clientData)
                            clientData->SetAutoSaving(false);
                    }
                    else
                    {
                        wxGetApp().GetAutoSave().ClearAutoSaveInfo(wxT("AutoSaveFiles"), * pmGetProjectManager().GetConfig(), filename);
                    }
                    node = node->GetNext();
                }

                wxGetApp().GetAutoSave().RecordLastSaved();

                pmGetProjectManager().GetConfig()->Flush();
            }

            s_autoSaving = false;
        }
    }

    event.Skip();
}

bool wbFrame::DoCloseWindow()
{
#if wbUSE_CONFIGURATION
    if (IsMainFrame())
    {
        if (wxGetApp().IsProcessRunning())
        {
            if (!wxGetApp().KillCurrentProcess(true))
                return false;
        }
#if wbUSE_INTEGRATED_DEBUGGER
        wbDebuggerWindow* debugWindow = wxGetApp().GetOutputWindow()->GetDebuggerWindow();
        if (debugWindow->IsDebuggerRunning())
        {
            debugWindow->KillDebugger();
            if (debugWindow->IsDebuggerRunning())
            {
                wxMessageBox(_("Sorry, could not stop the debugger. Please stop it manually."), _("DialogBlocks"), wxOK|wxICON_EXCLAMATION, this);
                return false;
            }
        }
#endif
    }
#endif
    if (!pmFrame::DoCloseWindow())
        return false;

#ifdef __WXGTK20__
    // Workaround for wxGTK crash-on-exit problem.
    // Always do it on Eee PCs, since recent models seem to suffer from it.
    // Also, do it if [General]/FixCrashOnExit is set to 1 in settings file.
    if (IsMainFrame() && (wxDirExists(wxT("/opt/xandros/share/AsusLauncher")) || pmGetProjectManager().GetConfigValueBool(wxT("General/FixCrashOnExit"))))
    {
        wxGetApp().OnExit();
        exit(0);
    }
#endif

    return true;
}

#if pmUSE_AUI
/// Receive notification that a tab selection changed
void wbFrame::OnClientAreaTabChanged(wxAuiNotebookEvent& event)
{
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
    if (wxGetApp().GetReferenceWindow() == GetClientAreaNotebook()->GetPage(event.GetSelection()))
    {
        if (!wxGetApp().ReferenceInitialised())
        {
            wxBusyCursor busy;
            wxGetApp().InitReference();
        }
    }
#endif
}
#else
/// Receive notification that a tab selection changed
void wbFrame::OnClientAreaTabChanged(wxNotebookEvent& event)
{
#if wbUSE_BUILT_IN_HELP && !wbUSE_NON_TABBED_HELP
    // If Reference page, load help if necessary
    if (event.GetSelection() == 1)
    {
        if (!wxGetApp().ReferenceInitialised())
        {
            wxBusyCursor busy;
            wxGetApp().InitReference();
        }
    }
#endif
}
#endif

void wbFrame::OnShowFullScreen(wxCommandEvent& event)
{
    if (IsFullScreen())
        ShowFullScreen(false);
    else
    {
#if defined(__WXGTK__) && !wxCHECK_VERSION(2,8,7)
        wxArrayString titles;
        titles.Add(wxT("&File"));
        titles.Add(wxT("&Edit"));
        titles.Add(wxT("&Element"));
        titles.Add(wxT("&Build"));
        titles.Add(wxT("&View"));
        titles.Add(wxT("&Tools"));
        titles.Add(wxT("T&asks"));
        titles.Add(wxT("&Help"));
        wxAcceleratorTable accel = AnthemionUI::CreateAcceleratorTableForMenuBar(GetMenuBar(), titles);
        if (accel.IsOk())
        {

            SetAcceleratorTable(accel);
        }
#endif

        ShowFullScreen(true);
    }
}

void wbFrame::OnUpdateShowFullScreen(wxUpdateUIEvent& event)
{
    event.Check(IsFullScreen());
}

void wbFrame::OnToggleStatusBar(wxCommandEvent& WXUNUSED(event))
{
    bool showStatusBar = true;
    pmGetProjectManager().GetConfig()->Read(_T("General/ShowStatusBar"), & showStatusBar);
    showStatusBar = !showStatusBar;
    pmGetProjectManager().GetConfig()->Write(_T("General/ShowStatusBar"), showStatusBar);

    if (showStatusBar)
    {
        if (!GetStatusBar())
        {
            RecreateStatusBar();
            //GetStatusBar()->SetHelpText(_("The status bar shows help on menus and tools."));
        }
    }
    else
    {
        if (GetStatusBar())
        {
            delete GetStatusBar();
            SetStatusBar(NULL);
        }
    }

    SendSizeEvent();
#if 0
    wxSizeEvent sizeEvent(wxGetApp().GetMainFrame()->GetSize(), wxGetApp().GetMainFrame()->GetId());
    wxGetApp().GetMainFrame()->GetEventHandler()->ProcessEvent(sizeEvent);
#endif
}

void wbFrame::OnUpdateToggleStatusBar(wxUpdateUIEvent& event)
{
    event.Enable(true);
    event.Check(GetStatusBar() != NULL);
}

void wbFrame::RecreateStatusBar()
{
    CreateStatusBar(2);
}

void wbFrame::OnToggleToolBar(wxCommandEvent& WXUNUSED(event))
{
    wxToolBarCustomisationInfo* info = wxGetApp().GetToolBarCustomisationManager().Find(wxT("Main Toolbar"));
    if (info)
    {
        info->SetToolBarEnabled(!info->IsToolBarEnabled());

        if (info->IsToolBarEnabled())
        {
            if (!GetToolBar())
                wxGetApp().RecreateToolBar(this);
            else
                GetToolBar()->Show(true);
        }
        else
        {
            GetToolBar()->Show(false);
        }
    }

    SendSizeEvent();

#if defined(__WXGTK__) && !wxCHECK_VERSION(2,9,0)
    GtkOnSize();
#endif
}

void wbFrame::OnUpdateToggleToolBar(wxUpdateUIEvent& event)
{
    event.Enable(true);
    event.Check(GetToolBar() && GetToolBar()->IsShown());
}

void wbFrame::OnCustomizeToolBars(wxCommandEvent& event)
{
    ShowToolBarCustomisation();
}

void wbFrame::OnCustomiseThisToolBar(wxCommandEvent& event)
{
    ShowToolBarCustomisation(event.GetString());
}

/// Show the toolbar customisation dialog
void wbFrame::ShowToolBarCustomisation(const wxString& toolBarName, wxWindow* parent)
{
    if (!parent)
        parent = this;

    wxToolBarCustomisationDialog dlg;
    dlg.SetShowToolTips(wbUseToolTips());

    dlg.SetInitialToolBar(toolBarName);

    dlg.Create(& wxGetApp().GetToolBarCustomisationManager(), parent);
    dlg.ShowModal();

    size_t i;
    for (i = 0; i < dlg.GetChanged().GetCount(); i++)
    {
        wxString name = dlg.GetChanged()[i];
        wxToolBarCustomisationInfo* info = wxGetApp().GetToolBarCustomisationManager().Find(name);

        if (name == wxT("Main Toolbar"))
        {
            if (dlg.ToolsChanged(name) || dlg.ToolBarLabelsChanged(name))
            {
                wxGetApp().RecreateToolBar(this);
            }
            else if (dlg.ToolBarVisibilityChanged(name))
            {
                if (info->IsToolBarEnabled())
                {
                    if (!GetToolBar())
                        wxGetApp().RecreateToolBar(this);
                    else
                        GetToolBar()->Show(true);
                }
                else
                {
                    GetToolBar()->Show(false);
                }
            }
#if defined(__WXGTK__) && !wxCHECK_VERSION(2,9,0)
            GtkOnSize();
#endif
            SendSizeEvent();
        }
    }
}

/// Drop target for tree
bool wbTreeCtrlTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    wbDialogModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (!module)
        return false;
    pmProject* selProject = pmGetProjectManager().GetSelectedProject();
    if (!selProject)
        return false;

    size_t nFiles = filenames.GetCount();
    size_t i;
    for (i = 0; i < nFiles; i++)
    {
        wxString filename = filenames[i];
#if 0 // def __WXMSW__
        wxString path, file, ext;
        wxFileName::SplitPath(filename, & path, & file, & ext);
        if (ext.Lower() == wxT("lnk"))
        {
            wxString linkedFilename = stGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif
        module->ImportFile(filename, selProject);
    }
    return true;
}

#if wbUSE_IPC

wxConnectionBase *wbServer::OnAcceptConnection(const wxString& topic)
{
    if (topic.Lower() == wxT("dialogblocks"))
    {
        // Check that there are no modal dialogs active
        // (at least, no wxWidgets ones)
        wxWindowList::compatibility_iterator node = wxTopLevelWindows.GetFirst();
        while (node)
        {
            wxDialog* dialog = wxDynamicCast(node->GetData(), wxDialog);
            if (dialog && dialog->IsModal())
            {
                return NULL;
            }

            node = node->GetNext();
        }
        return new wbConnection();
    }
    else
        return NULL;
}

// ----------------------------------------------------------------------------
// wbConnection
// ----------------------------------------------------------------------------

wbConnection::wbConnection()
: wxConnection()
{
}

wbConnection::~wbConnection()
{
}

bool wbConnection::OnExecute(const wxString& WXUNUSED(topic),
                             wxChar *data,
                             int WXUNUSED(size),
                             wxIPCFormat WXUNUSED(format))
{
    pmFrame* frame = wxDynamicCast(wxGetApp().GetTopWindow(), pmFrame);
    wxString command(data);
    if (command.IsEmpty())
    {
        // Just raise the main window
        if (frame)
            frame->Raise();
    }
    else
    {
        wxStringTokenizer tkz(command, wxT(" "));
        wxString commandName, commandTail;
        if (tkz.HasMoreTokens())
        {
            commandName = tkz.GetNextToken();
            commandTail = tkz.GetString();
            commandTail.Trim(false);
            commandTail.Trim(true);
        }
        commandName.MakeLower();

        if (!commandName.IsEmpty())
        {
            if (commandName == wxT("show"))
            {
                frame->Raise();
                return true;
            }
            else if (commandName == wxT("reload-source"))
            {
                wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
                if (doc && doc->GetProxy())
                    doc->GetProxy()->CheckFilesUpdated(true); // force loading of changed files
                return true;
            }
            else if (commandName == wxT("open"))
            {
                wxString filename = commandTail;

                wxString projectFilename = filename;
                FileUtilities::StripExtension(projectFilename);
                projectFilename += wxT(".pjd");

                if (pmGetProjectManager().IsProjectFilenameUsed(filename) || pmGetProjectManager().IsProjectFilenameUsed(projectFilename))
                {
                    frame->Raise();
                    return true;
                }

                return wxGetApp().OpenProjectFile(filename);
            }
            else if (commandName == wxT("save"))
            {
                return pmGetProjectManager().Save(true);
            }
            else if (commandName == wxT("export-xrc"))
            {
                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                if (!dialogModule)
                    return false;

                wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
                while (node)
                {
                    pmProject* project = (pmProject*) node->GetData();
                    dialogModule->ExportXRC(project, false);

                    node = node->GetNext();
                }
                return true;
            }
            else if (commandName == wxT("show-element"))
            {
                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                if (!dialogModule)
                    return false;

                wxString className = commandTail.BeforeFirst(wxT('/'));
                wxString identifier ;
                if (commandTail.Find(wxT("/")) != -1)
                    identifier = commandTail.AfterLast(wxT('/'));

                wbDialogDocument* doc = NULL;
                wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
                while (node)
                {
                    pmProject* project = (pmProject*) node->GetData();
                    doc = dialogModule->FindDialogDocument(project,
                        className, identifier, NULL);
                    if (doc)
                        break;

                    node = node->GetNext();
                }
                if (doc)
                {
                    pmGetProjectManager().ShowDocument(doc, true);
                    frame->Raise();
                }

                return true;
            }
        }
    }

    return true;
}

bool wbConnection::OnPoke(const wxString& WXUNUSED(topic),
                          const wxString& item,
                          wxChar *data,
                          int WXUNUSED(size),
                          wxIPCFormat WXUNUSED(format))
{
    return true;
}

wxChar *wbConnection::OnRequest(const wxString& WXUNUSED(topic),
                                const wxString& WXUNUSED(item),
                                int * WXUNUSED(size),
                                wxIPCFormat WXUNUSED(format))
{
    return NULL;
}

bool wbConnection::OnStartAdvise(const wxString& WXUNUSED(topic),
                                 const wxString& WXUNUSED(item))
{
    return true;
}

#endif
    // wbUSE_IPC


// Regenerate code and individual XRC files
bool wbApp::RegenerateCode(bool merge)
{
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        RegenerateCode(project->GetProjectRootNode(), merge);

        node = node->GetNext();
    }
    return true;
}

// Regenerate code and individual XRC files
bool wbApp::RegenerateCode(pmDocument* doc, bool merge)
{
    if (doc->GetClassInfo() == CLASSINFO(wbDialogDocument))
    {
        wbDialogDocument* dialogDoc = (wbDialogDocument*) doc;
        if (!merge && dialogDoc->GetProxy())
        {
            wxString sourceFilename = dialogDoc->GetProxy()->GetImplementationFilename();
            wxString headerFilename = dialogDoc->GetProxy()->GetHeaderFilename();
            if (!sourceFilename.IsEmpty() && wxFileExists(sourceFilename))
                wxRemoveFile(sourceFilename);
            if (!headerFilename.IsEmpty() && wxFileExists(headerFilename))
                wxRemoveFile(headerFilename);
        }

        wxString dummy = dialogDoc->GenerateCPP();
        dummy = dialogDoc->GenerateH();
        dummy = dialogDoc->GenerateXRC();
        dummy.Empty(); // Avoid warning
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        RegenerateCode(child, merge);

        node = node->GetNext();
    }
    return true;
}

// Regenerate code and individual XRC files
bool wbApp::RegenerateProjectXRC()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (!dialogModule)
        return false;

    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
    while (node)
    {
        pmProject* project = (pmProject*) node->GetData();
        dialogModule->ExportXRC(project, false);

        node = node->GetNext();
    }
    return true;
}

#if wbUSE_CONFIGURATION

// Implements a piped process

class wbPipedProcess : public wbPipedProcessBase
{
public:
    DECLARE_CLASS(wbPipedProcess)

    wbPipedProcess(const wxString& cmd): wbPipedProcessBase(wxGetApp().GetTopWindow()), m_cmd(cmd)
    {
        Redirect();
    }

    virtual void OnTerminate(int pid, int status);

    virtual bool HasInput();

protected:
    wxString    m_cmd;
};

IMPLEMENT_CLASS(wbPipedProcess, wbPipedProcessBase)


void wbPipedProcess::OnTerminate(int pid, int status)
{
    // show the rest of the output
    while ( HasInput() )
        ;

    wxGetApp().UnregisterProcess(wxGetApp().GetProcess());

    wxGetApp().SetProcess(NULL);

    wxGetApp().OnProcessTerminate();

    wxGetApp().SetAborting(false);

    delete this;
}

bool wbPipedProcess::HasInput()
{
    bool hasInput = false;
    // wxTextCtrl* ctrl = wxGetApp().GetOutputLogWindow();
    wbOutputWindow* ctrl = wxGetApp().GetOutputWindow();
    //static char buffer[4096];

    wxString inputEncoding = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Message encoding"));
    if (inputEncoding == wxT("<System>"))
        inputEncoding = wxEmptyString;

    if ( IsInputAvailable() )
    {
#if 1
        wxTextInputStreamEx tis(*GetInputStream(), wxT("\t"), inputEncoding.IsEmpty() ? wxConvLocal : wxCSConv(inputEncoding));

        // this assumes that the output is always line buffered
        wxString msg = tis.ReadLine() ;
#else
        buffer[GetInputStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');

        wxString msg(buffer, wxConvUTF8);
        msg = msg.BeforeLast(wxT('\n'));
#endif

        if (ctrl)
        {
            ctrl->AddLine(msg);
            wxGetApp().GetOutputWindow()->AddErrorsLine(msg);
        }

        hasInput = true;
    }

    if ( IsErrorAvailable() )
    {
#if 1
        wxTextInputStreamEx tis(*GetErrorStream(), wxT("\t"), inputEncoding.IsEmpty() ? wxConvLocal : wxCSConv(inputEncoding));

        // this assumes that the output is always line buffered
        wxString msg = tis.ReadLine() ;
#else

        buffer[GetErrorStream()->Read(buffer, WXSIZEOF(buffer) - 1).LastRead()] = _T('\0');
        wxString msg(buffer, wxConvUTF8);
        msg = msg.BeforeLast(wxT('\n'));
#endif

        // Make sure we don't output *** if the line is empty
        wxString err = msg;
        err.Trim(true);
        if (!err.IsEmpty())
        {
            msg = wxT("*** ") + msg;
            msg.Replace(wxT("\n"), wxT("\n*** "));
        }

        if (ctrl)
        {
            ctrl->AddLine(msg);
            wxGetApp().GetOutputWindow()->AddErrorsLine(msg);
        }

        hasInput = true;
    }

    return hasInput;
}

/// Execute asynchronous command, outputting to output window
bool wbApp::Execute(const wxString& cmd, int buildCmd, const wxString& buildConfig)
{
    if (m_process)
        return false;

    wbOutputWindow* ctrl = wxGetApp().GetOutputWindow();
    ctrl->AddLine(cmd);

    wbPipedProcess *process = new wbPipedProcess(cmd);
    m_pid = wxExecute(cmd, wxEXEC_ASYNC, process);

    if ( !m_pid )
    {
        wxLogError( _("Execution of '%s' failed."), cmd.c_str() );

        delete process;
        return true;
    }
    else
    {
        m_process = process;
        m_buildCmd = buildCmd;
        m_buildConfig = buildConfig;
        m_buildProject = pmGetProjectManager().GetSelectedProject();

        RegisterProcess(process);

        return true;
    }

}

/// Register a process with the application, and start
/// idle timer if necessary
bool wbApp::RegisterProcess(wxProcess* process)
{
    if (!m_processes.Find(process))
        m_processes.Append(process);

    if (!m_wakeUpTimer.IsRunning())
        m_wakeUpTimer.Start(100);
    return true;
}

/// UnregisterProcess
bool wbApp::UnregisterProcess(wxProcess* process)
{
    bool success = m_processes.DeleteObject(process);
    if (!HasProcesses())
    {
        if (m_wakeUpTimer.IsRunning())
            m_wakeUpTimer.Stop();
    }
    return success;
}

void wbApp::OnTimer(wxTimerEvent& WXUNUSED(event))
{
    wxWakeUpIdle();
}

/// Handle any pending input, in idle time
bool wbApp::HandleProcessInput()
{
    if (!HasProcesses())
        return false;

    bool hasInput = false;

#if wbUSE_EVENT_LOOP
    if (m_customEventLoop && m_customEventLoopTimeout != 0 && (wxGetLocalTime() > (m_customEventLoopTimeout + m_customEventLoopStart)))
    {
        // Should send terminate event (?)
        wxGetApp().KillCurrentProcess(false);
    }
#endif

    wxObjectList::compatibility_iterator node = m_processes.GetFirst();
    while (node)
    {
        wbPipedProcessBase* process = wxDynamicCast(node->GetData(), wbPipedProcessBase);
        if (process && process->HasInput())
            hasInput = true;
        node = node->GetNext();
    }
    return hasInput;
}

/// Kill the current process
bool wbApp::KillCurrentProcess(bool interactive)
{
    if (!m_process)
        return true;

    if (interactive)
    {
        if (wxNO == wxMessageBox(_("Stop the current process?"), _("Stop process"), wxYES_NO|wxICON_QUESTION))
            return false;
    }
    m_tasks.Clear();
    m_aborting = true;
#ifdef __WXMSW__
    wxKillAllChildren(m_pid, wxSIGKILL);
#endif
    return wxKill(m_pid, wxSIGKILL) == 0;
}

/// Called on process termination
void wbApp::OnProcessTerminate()
{
    wbOutputWindow* ctrl = wxGetApp().GetOutputWindow();

    if (GetAborting())
        ctrl->AddLine(_("*** Aborted."));
    else
    {
        ctrl->AddLine(_("Done."));

        bool hideOutputWindowAfterBuild = true;
        pmGetProjectManager().GetConfigValue(wxT("General/HideOutputWindowAfterBuild"), hideOutputWindowAfterBuild);

        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));

        if (GetBuildCommand() == wbID_BUILD_PROJECT || GetBuildCommand() == wbID_BUILD_FRAMEWORK)
        {
            if (dialogModule)
            {
                wxArrayString lines;
                size_t i;
                for (i = 0; i < (size_t) ctrl->GetLogLineCount(); i++)
                {
                    lines.Add(ctrl->GetLogLineText(i));
                }

                int errors, warnings;
                dialogModule->CountErrorsAndWarnings(lines, errors, warnings, m_buildProject, m_buildConfig);

                wxString pluralErrors;
                wxString pluralWarnings;
                if (errors == 0 || errors > 1)
                    pluralErrors = _("errors");
                else
                    pluralErrors = _("error");

                if (warnings == 0 || warnings > 1)
                    pluralWarnings = _("warnings");
                else
                    pluralWarnings = _("warning");

                wxString msg;
                msg.Printf(wxT("\n%d %s, %d %s"), errors, (const wxChar*) pluralErrors, warnings, (const wxChar*) pluralWarnings);
                ctrl->AddLine(msg);

                m_errorCountLastTask = errors;

                if (errors == 0)
                {
                    // Make sure the output window is shown
                    if (hideOutputWindowAfterBuild)
                    {
                        dialogModule->ShowOutputWindow(false);
                    }
                }
                else
                {
                    // If we normally don't show the output window during a build,
                    // if there are errors, show it.
                    if (!GetOutputWindow()->IsShown())
                        dialogModule->ShowOutputWindow(true);
                }

                // Add errors to error window again: this time in error/warning order.
                if (errors > 0 || warnings > 0)
                {
                    GetOutputWindow()->ClearErrors();
                    GetOutputWindow()->AddErrors(lines, errors, warnings, m_buildProject, m_buildConfig);
                    GetOutputWindow()->ShowErrorWindow();
                }

                // If there were errors, don't do next task, else... do next task(s).

                if (m_errorCountLastTask == 0)
                {
                    while (m_tasks.MoreTasks() && !IsProcessRunning())
                        m_tasks.DoNextTask();
                }
                else
                    m_tasks.Clear();
            }
        }
        else
        {
            // E.g. Clean command
            // Make sure the output window is shown
            if (hideOutputWindowAfterBuild && GetOutputWindow()->IsShown() && dialogModule)
            {
                dialogModule->ShowOutputWindow(false);
            }
        }
    }

#if wbUSE_EVENT_LOOP
    if (!IsProcessRunning() && m_customEventLoop)
    {
        m_customEventLoop->Exit();
        m_customEventLoop = NULL;
    }
#endif
}

#if wbUSE_EVENT_LOOP
/// Register event loop so we can continue when the process terminates
bool wbApp::RegisterEventLoop(wxEventLoop* eventLoop, int timeout)
{
    wxASSERT(m_customEventLoop == NULL);

    m_customEventLoopTimeout = timeout;
    m_customEventLoop = eventLoop;
    m_customEventLoopStart = wxGetLocalTime();

    return true;
}
#endif


/// Returns the text control used for writing process output
#if wbUSE_STC_FOR_OUTPUT_WINDOW
wbCodeEditorCtrl*
#else
wxTextCtrl*
#endif
wbApp::GetOutputLogWindow()
{
    wbOutputWindow* outputWindow = wxDynamicCast(pmGetProjectManager().GetOutputWindow(), wbOutputWindow);
    if (outputWindow)
        return outputWindow->GetLogWindow();
    else
        return NULL;
}

/// Returns the output window
wbOutputWindow* wbApp::GetOutputWindow()
{
    wbOutputWindow* outputWindow = wxDynamicCast(pmGetProjectManager().GetOutputWindow(), wbOutputWindow);
    return outputWindow;
}

#endif

/*!
 * An output window class
 */

#if pmUSE_AUI

IMPLEMENT_CLASS(wbOutputWindow, wxAuiNotebook)

BEGIN_EVENT_TABLE(wbOutputWindow, wxAuiNotebook)
    EVT_LIST_ITEM_SELECTED(-1, wbOutputWindow::OnErrorClick)
END_EVENT_TABLE()

#else

IMPLEMENT_CLASS(wbOutputWindow, wxPanel)

BEGIN_EVENT_TABLE(wbOutputWindow, wxPanel)
    EVT_LIST_ITEM_SELECTED(-1, wbOutputWindow::OnErrorClick)
END_EVENT_TABLE()

#endif

wbOutputWindow::wbOutputWindow(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style):
#if pmUSE_AUI
  wxAuiNotebook(parent, id, pos, size, style)
#else
  wxPanel(parent, id, pos, size, style)
#endif
{
#if !pmUSE_AUI
    m_notebook = new wxNotebook(this, -1, wxDefaultPosition, wxSize(200, 200), wxSUNKEN_BORDER);
    wxWindow* childParent = m_notebook;
#else
    wxWindow* childParent = this;
#ifdef __WXMAC__
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    SetFont(normalFont);
#endif
#endif

#if wbUSE_STC_FOR_OUTPUT_WINDOW
    m_logWindow = new wbCodeEditorCtrl(wxT("Output"), childParent, -1, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER);
#if 0
    m_logWindow->SetWrapMode (wxSTC_WRAP_WORD); // wxSTC_WRAP_NONE
    m_logWindow->SetMarginWidth (0,0);
    m_logWindow->SetMarginWidth (1,0);
    m_logWindow->SetMarginWidth (2,0);
#endif
#if !wxCHECK_VERSION(2,9,0)
    m_logWindow->SetBackgroundStyle(wxBG_STYLE_CUSTOM);
#endif
#else
    m_logWindow = new wxTextCtrl(childParent, -1, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_RICH2|wxTE_MULTILINE|wxSUNKEN_BORDER);
#endif

    m_logWindow->SetHelpText(_("Shows compiler output."));

    m_errorWindow = new wxListCtrl(childParent, -1, wxDefaultPosition, wxDefaultSize, wxLC_REPORT/* |wxLC_NO_HEADER */);
    m_errorWindow->SetHelpText(_("Shows errors and warnings from a build."));

    m_warningColour = wxColour(173, 255, 173);
    m_errorColour = wxColour(255, 150, 150);

#if wbUSE_INTEGRATED_DEBUGGER
    m_debuggerWindow = new wbDebuggerWindow(childParent, -1, wxDefaultPosition, wxSize(200, 200)
#ifndef __WXMSW__
        , wxSUNKEN_BORDER
#else
        , wxNO_BORDER
#endif
        );
    m_debuggerWindow->SetHelpText(_("GDB debugger, for use with GCC."));
#endif

    wxListItem itemCol;
    itemCol.SetText(_("Errors and warnings"));
    itemCol.SetImage(-1);
    itemCol.SetWidth(2000); // -1 doesn't seem to work. Need to catch OnSize and size it manually.
    itemCol.SetColumn(0);
    itemCol.SetMask(wxLIST_MASK_WIDTH|wxLIST_MASK_TEXT);
    m_errorWindow->InsertColumn(0, itemCol);

#if pmUSE_AUI

    AddPage(m_logWindow, _("Output"), true /*, wxBitmap(scraps_24x24_xpm) */);
    AddPage(m_errorWindow, _("Errors"), false/*, wxBitmap(scraps_24x24_xpm) */);

#if wbUSE_INTEGRATED_DEBUGGER
    AddPage(m_debuggerWindow, _("Debugger"), false/*, wxBitmap(scraps_24x24_xpm) */);
#endif
#if wbUSE_INTEGRITY_CHECKER
    m_checkerWindow = new wbIntegrityCheckerPanel(this);
    AddPage(m_checkerWindow, _("Analysis"), false);
#endif

#else
    m_notebook->AddPage(m_logWindow, _("Output"), true);
    m_notebook->AddPage(m_errorWindow, _("Errors"), false);
#if wbUSE_INTEGRATED_DEBUGGER
    m_notebook->AddPage(m_debuggerWindow, _("Debugger"), false);
#endif

    wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(topSizer);
    topSizer->Add(m_notebook, 1, wxEXPAND|wxALL, 5);
#endif
}

#ifdef __WXDEBUG__
// set the window size and/or position
// For debugging purposes
void wbOutputWindow::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxAuiNotebook::DoSetSize(x, y, width, height, sizeFlags);
}
#endif

static wxString wbStripNewlines(const wxString& line)
{
    wxString l = line.BeforeFirst(wxT('\n'));
    l = l.BeforeFirst(wxT('\r'));
    return l;
}

/// Adds errors and warnings from the given list of output lines
bool wbOutputWindow::AddErrors(const wxArrayString& lines, int noErrors, int noWarnings, pmProject* project, const wxString& buildConfig)
{
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (!dialogModule)
        return false;

    wbConfigDataDocument* doc = wxDynamicCast(dialogModule->FindConfiguration(project, buildConfig), wbConfigDataDocument);
    if (!doc)
        return false;

    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
        return false;

    wxArrayString arrErrors;
    wxArrayString arrWarnings;
    size_t i;
    for (i = 0; i < lines.GetCount(); i++)
    {
        bool trueError = true;
        if (templ->RecogniseWarning(lines[i], trueError))
            arrWarnings.Add(wbStripNewlines(lines[i]));
        else if (templ->RecogniseError(lines[i], trueError))
            arrErrors.Add(wbStripNewlines(lines[i]));
    }

    // Add a line for number of errors and warnings
    wxString pluralErrors;
    wxString pluralWarnings;
    if (noErrors == 0 || noErrors > 1)
        pluralErrors = _("errors");
    else
        pluralErrors = _("error");
    if (noWarnings == 0 || noWarnings > 1)
        pluralWarnings = _("warnings");
    else
        pluralWarnings = _("warning");

    wxString msg;
    msg.Printf(wxT("%d %s, %d %s"), noErrors, (const wxChar*) pluralErrors, noWarnings, (const wxChar*) pluralWarnings);
    wxListItem initialItem;
    initialItem.SetId(m_errorWindow->GetItemCount());
    initialItem.SetColumn(0);
    initialItem.SetText(msg);
    m_errorWindow->InsertItem(initialItem);

    // Add errors first
    for (i = 0; i < arrErrors.GetCount(); i++)
    {
        wxListItem item;
        item.SetBackgroundColour(m_errorColour);
        item.SetId(m_errorWindow->GetItemCount());
        item.SetColumn(0);
        item.SetText(arrErrors[i]);
        m_errorWindow->InsertItem(item);
    }

    // Add warnings next
    for (i = 0; i < arrWarnings.GetCount(); i++)
    {
        wxListItem item;
        item.SetBackgroundColour(m_warningColour);
        item.SetId(m_errorWindow->GetItemCount());
        item.SetColumn(0);
        item.SetText(arrWarnings[i]);
        m_errorWindow->InsertItem(item);
    }

    return true;
}

/// Adds errors and warnings for one line
bool wbOutputWindow::AddErrorsLine(const wxString& line)
{
    pmProject* project = wxGetApp().GetBuildProject();
    wxString buildConfig = wxGetApp().GetBuildConfiguration();

    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (!dialogModule)
        return false;

    wbConfigDataDocument* doc = wxDynamicCast(dialogModule->FindConfiguration(project, buildConfig), wbConfigDataDocument);
    if (!doc)
        return false;

    wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());
    if (!templ)
        return false;

    // There may be more than one line in 'line', so break it up
    wxString l = line;
    wxString rest = l;
    bool iterate = true;
    while (iterate && !rest.IsEmpty())
    {
        l = rest.BeforeFirst(wxT('\n'));

        if (rest.Find(wxT("\n")) == wxNOT_FOUND)
            iterate = false;
        else
            rest = rest.AfterFirst(wxT('\n'));

        bool trueError = true;
        if (templ->RecogniseWarning(l, trueError))
        {
            wxListItem item;
            item.SetBackgroundColour(m_warningColour);
            item.SetId(m_errorWindow->GetItemCount());
            item.SetColumn(0);
            item.SetText(wbStripNewlines(l));
            m_errorWindow->InsertItem(item);
            return true;
        }
        else if (templ->RecogniseError(l, trueError))
        {
            wxListItem item;
            item.SetBackgroundColour(m_errorColour);
            item.SetId(m_errorWindow->GetItemCount());
            item.SetColumn(0);
            item.SetText(wbStripNewlines(l));
            m_errorWindow->InsertItem(item);
            return true;
        }
    }
    return false;
}

/// Adds a line to the output window (appends newline)
void wbOutputWindow::AddLine(const wxString& line, bool appendNewLine)
{
    wxString l = line;
    if (appendNewLine)
        l += wxT("\n");
#if wbUSE_STC_FOR_OUTPUT_WINDOW
#if wxCHECK_VERSION(2,6,0)
    m_logWindow->AppendText(l);
#else
    m_logWindow->AppendText(l.Length(), l);
#endif
    //m_logWindow->EnsureVisible(m_logWindow->GetLineCount());
    int pos = m_logWindow->PositionFromLine(m_logWindow->GetLineCount()-1);
    m_logWindow->SetSelectionStart(pos);
    m_logWindow->SetCurrentPos(pos);
    m_logWindow->EnsureCaretVisible();
#else
    m_logWindow->WriteText(l);
#endif
}

/// Shows the errors window
void wbOutputWindow::ShowErrorWindow()
{
#if pmUSE_AUI
    SetSelection(1);
#else
    m_notebook->SetSelection(1);
#endif
}

/// Shows the log window
void wbOutputWindow::ShowLogWindow()
{
#if pmUSE_AUI
    SetSelection(0);
#else
    m_notebook->SetSelection(0);
#endif
}

#if wbUSE_INTEGRATED_DEBUGGER
/// Shows the debug window
void wbOutputWindow::ShowDebugWindow()
{
#if pmUSE_AUI
    SetSelection(2);
#else
    m_notebook->SetSelection(2);
#endif
}
#endif

void wbOutputWindow::ShowAnalysisWindow()
{
#if pmUSE_AUI
    SetSelection(3);
#else
    m_notebook->SetSelection(3);
#endif
}

/// Adds errors and warnings from the given list of output lines
void wbOutputWindow::Clear()
{
    ClearLog();
    ClearErrors();
}

/// Clears output log, and errors and warnings.
void wbOutputWindow::ClearLog()
{
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    m_logWindow->ClearAll();
#else
    m_logWindow->Clear();
#endif
}

/// Clears errors and warnings.
void wbOutputWindow::ClearErrors()
{
    m_errorWindow->DeleteAllItems();
}

/// Gets the number of lines in the log window
size_t wbOutputWindow::GetLogLineCount()
{
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    return m_logWindow->GetLineCount();
#else
    return m_logWindow->GetNumberOfLines();
#endif
}

/// Gets the given line in the log window
wxString wbOutputWindow::GetLogLineText(size_t i)
{
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    return m_logWindow->GetLine(i);
#else
    return m_logWindow->GetLineText(i);
#endif
}

/// Gets the line of text at the current caret position
wxString wbOutputWindow::GetLineAtCaret()
{
#if wbUSE_STC_FOR_OUTPUT_WINDOW
    int l = m_logWindow->LineFromPosition(m_logWindow->GetCurrentPos());
    if (l >= 0)
    {
        wxString line = m_logWindow->GetLine(l);
        return line;
    }
#else
    long x, y;
    if (m_logWindow->PositionToXY(m_logWindow->GetInsertionPoint(), & x, & y) && y >= 0)
    {
        wxString line = m_logWindow->GetLineText(y);
        return line;
    }
#endif
    return wxEmptyString;
}


/// Handles a click on an error item
void wbOutputWindow::OnErrorClick(wxListEvent& event)
{
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (!dialogModule)
        return ;

    wxString line = m_errorWindow->GetItemText(event.GetIndex());

    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (currentProject)
    {
        wxString config = wxGetApp().GetBuildConfiguration();

        // TODO: check p is valid
        pmProject *p = wxGetApp().GetBuildProject();

        if (!config.IsEmpty() && p && p == currentProject)
        {
            dialogModule->GotoSourceLine(line, p, config);
        }
    }
}

// Rough code for association updating
bool wbApp::RegisterDialogBlocksAssociation(const wxString& programLocation)
{
#ifdef __WXMSW__
    wxString defaultIcon = programLocation + wxT("\\dialogblocks.exe,0");
    wxString programCmd = programLocation + wxT("\\dialogblocks.exe \"%1\"");

    // See wxMimeTypesManagerImpl::Associate in src/msw/mimetype.cpp

    wxRegKey extKey(wxRegKey::HKCR, wxT(".pjd"));
    if (!extKey.Exists() && !extKey.Create())
            return false;

    if (!extKey.SetValue(wxEmptyString, wxT("DialogBlocksFile")))
        return false;

    wxRegKey keyFT(wxRegKey::HKCR, wxT("DialogBlocksFile"));
    if (!keyFT.Exists() && !keyFT.Create())
        return false;

    if (!keyFT.SetValue(wxEmptyString, wxT("DialogBlocks Document File")))
        return false;

    {
        wxRegKey keyIcon(wxRegKey::HKCR, wxT("DialogBlocksFile\\DefaultIcon"));
        if (!keyIcon.Exists() && !keyIcon.Create())
            return false;

        if (!keyIcon.SetValue(wxEmptyString, defaultIcon))
            return false;
    }

    {
        wxRegKey keyCmd(wxRegKey::HKCR, wxT("DialogBlocksFile\\Shell\\Open\\Command"));
        if (!keyCmd.Exists() && !keyCmd.Create())
            return false;
        if (!keyCmd.SetValue(wxEmptyString, programCmd))
            return false;
    }

    // Windows also keeps track of recent apps here, which we need to override or it could use
    // the wrong version

    {
        wxRegKey keyCmd(wxRegKey::HKCR, wxT("Applications\\dialogblocks.exe\\shell\\open\\command"));
        if (!keyCmd.Exists() && !keyCmd.Create())
            return false;
        if (!keyCmd.SetValue(wxEmptyString, programCmd))
            return false;
    }

    // We also have HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\FileExts\.pjd:
    // Application=thing.exe
    // OpenWithList

#endif
    return true;
}
