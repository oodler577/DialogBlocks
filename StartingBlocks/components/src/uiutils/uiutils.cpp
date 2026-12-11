/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils.cpp
// Purpose:     General-purpose UI functions
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/notebook.h"
#include "wx/listctrl.h"
#include "wx/mimetype.h"
#include "wx/process.h"
#include "wx/filesys.h"
#include "wx/aui/aui.h"
//#include "wx/colordlg.h"
#include "wx/config.h"
#include "wx/filename.h"
#include "wx/artprov.h"
#include "wx/mstream.h"
#include "wx/arrimpl.cpp"
#include "wx/display.h"
#include "wx/srchctrl.h"
#include "wx/spinctrl.h"
#include "wx/combobox.h"
#include "wx/choice.h"
#include "wx/textctrl.h"
#include "wx/statline.h"

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#include "wx/msw/private.h"
#include "wx/msw/enhmeta.h"
#endif

#include "wx/sysopt.h"

#include "wx/clipbrd.h"

#include "core/wxcompat.h"

#ifdef __WXMAC__

#if wxCHECK_VERSION(2,9,0) && defined(__WXMAC__)
#include "wx/osx/private.h"
#else
#include "wx/mac/private.h"
#endif

#ifndef __DARWIN__
#include "InternetConfig.h"
#endif

#ifdef __DARWIN__
extern "C" {
#include <mach/mach.h>
}
#include <CoreFoundation/CFMachPort.h>
#include <CoreFoundation/CoreFoundation.h>
#endif

#endif

#include "uiutils/uiutils.h"
#include "uiutils/colordlgex.h"
#include "fileutils/fileutils.h"
#include "datautils/datautils.h"

#if !wxCHECK_VERSION(3,0,0) && defined(__WXMAC__)
#include "wx/richtext/richtextformatdlg.h"
#include "wx/fontdlg.h"
#endif

#if wxCHECK_VERSION(3,0,0)
#include "wx/dynlib.h"
#endif

// Make a function key accelerator on Mac and other platforms
wxString UIUtilities::MakeAccelerator(const wxString& label, const wxString& generalAcc, const wxString& macAcc)
{
#ifdef __WXMAC__
    wxString str = label;
    if (!macAcc.IsEmpty())
        str += wxT("\t") + macAcc;
#else
    wxUnusedVar(macAcc);
    wxString str = label;
    if (!generalAcc.IsEmpty())
        str += wxT("\t") + generalAcc;
#endif
    return str;
}

// Helper for stCreateAcceleratorTableForMenuBar
void UIUtilities::AddAccelerators(wxList& accelEntries, wxMenu* menu)
{
    size_t i;
    for (i = 0; i < menu->GetMenuItems().GetCount(); i++)
    {
        wxMenuItem* item = (wxMenuItem*) menu->GetMenuItems().Item(i)->GetData();
        if (item->GetSubMenu())
        {
            AddAccelerators(accelEntries, item->GetSubMenu());
        }
        else if (!item->GetItemLabel().IsEmpty())
        {
            wxAcceleratorEntry* entry = wxAcceleratorEntry::Create(item->GetItemLabel());
            if (entry)
            {
                int flags = entry->GetFlags();

                // Interpret wxACCEL_CTRL as wxACCEL_CMD on Mac
#ifdef __WXMAC__
                if (flags & wxACCEL_CTRL)
                {
                    flags &= ~wxACCEL_CTRL;
                    flags |= wxACCEL_CMD;
                }
#endif
                entry->Set(flags, entry->GetKeyCode(), item->GetId());
                accelEntries.Append((wxObject*) entry);
            }
        }
    }
}

// Create an accelerator table consisting of all the accelerators
// from the menubar in the given menus
wxAcceleratorTable UIUtilities::CreateAcceleratorTableForMenuBar(wxMenuBar* menuBar, const wxArrayString& menus)
{
    wxList accelEntries;

    size_t i;
    for (i = 0; i < menus.GetCount(); i++)
    {
        wxString menuTitle = menus[i];
        int idx = menuBar->FindMenu(menuTitle);
        if (idx == -1)
            idx = menuBar->FindMenu(wxGetTranslation(menuTitle));
        wxMenu* menu = idx == -1 ? NULL : menuBar->GetMenu(idx);
        if (!menu)
        {
#ifdef __WXDEBUG__
            wxLogError(wxT("No menu for %s"), menuTitle.c_str());
#endif
        }
        else
        {
            AddAccelerators(accelEntries, menu);
        }
    }

    size_t n = accelEntries.GetCount();

    if (n == 0)
        return wxAcceleratorTable();

    wxAcceleratorEntry* entries = new wxAcceleratorEntry[n];

    for (i = 0; i < accelEntries.GetCount(); i++)
    {
        wxAcceleratorEntry* entry = (wxAcceleratorEntry*) accelEntries.Item(i)->GetData();
        entries[i] = (*entry);
        delete entry;

    }

    wxAcceleratorTable table(n, entries);
    delete[] entries;

    return table;
}

/// Create an accelerator table consisting of all the accelerators
/// the given menu
wxAcceleratorTable UIUtilities::CreateAcceleratorTableForMenu(wxMenu* menu)
{
    wxList accelEntries;

    AddAccelerators(accelEntries, menu);

    size_t n = accelEntries.GetCount();

    if (n == 0)
        return wxAcceleratorTable();

    wxAcceleratorEntry* entries = new wxAcceleratorEntry[n];

    size_t i;
    for (i = 0; i < accelEntries.GetCount(); i++)
    {
        wxAcceleratorEntry* entry = (wxAcceleratorEntry*) accelEntries.Item(i)->GetData();
        entries[i] = (*entry);
        delete entry;

    }

    wxAcceleratorTable table(n, entries);
    delete[] entries;

    return table;
}

// Set a font for all menu items
void UIUtilities::SetMenuFont(wxMenuBar* menuBar, const wxFont& font)
{
    // wxMenuItem::SetFont only available on wxMSW
#ifdef __WXMSW__
    size_t i;
    for (i = 0; i < menuBar->GetMenuCount(); i++)
    {
        SetMenuFont(menuBar->GetMenu(i), font);
    }
#endif
}

void UIUtilities::SetMenuFont(wxMenu* menu, const wxFont& font)
{
    // wxMenuItem::SetFont only available on wxMSW
#ifdef __WXMSW__
    size_t i;
    for (i = 0; i < menu->GetMenuItemCount(); i++)
    {
        wxMenuItem* item = (wxMenuItem*) menu->GetMenuItems().Item(i)->GetData();
        item->SetFont(font);
        if (item->GetSubMenu())
        {
            SetMenuFont(item->GetSubMenu(), font);
        }
    }
#endif
}

// wxChildWindowFromPoint
//
// This is a routine derived from wxFindWindowAtPoint (the unexported variant thereof).
// It finds the child window of a window passed as a parameter, which contains the point
// passed in. It fill find the deepest such child window. If no child window contains the
// point passed in, it will return a pointer to the window itself, unless that also
// does not contain the point in question, in which case it will return NULL.
// The "hidden" flag determines whether or not it should examine windows which are
// hidden (i.e. for which IsShown() is false). The routine can be passed a depth
// to recurse to, negative depth being infinite recursion, zero meaning do not look at
// child windows, and positive meaning a limited depth.
//
// Inputs:
//   wxWindow * win       The window to examine, plus children thereof
//   const wxPoint& pt    The coordinate, in screen coords
//   bool hidden          Flag, true to examine hidden windows as well (defaults to true)
//   int depth            Depth of recursion; zero to not recurse, positive for that number
//                        of levels, negative for infinite recursion (defaults to 1)
// Returns:
//   wxWindow *           Pointer to the deepest window searched containing pt, or NULL

wxWindow* UIUtilities::ChildWindowFromPoint(wxWindow* win, const wxPoint& pt, bool hidden /* =true */, int depth /* =-1 */)
{
    bool shown = win->IsShown();
#if wxUSE_MDI
    if (win->IsKindOf(CLASSINFO(wxMDIChildFrame)))
    {
        wxWindow * pParent=win;
        // Look for a wxMDIParentFrame
        while ((pParent = /*assignment*/ pParent->GetParent()) && !(pParent->IsKindOf(CLASSINFO(wxMDIParentFrame)))) {}
        if (pParent)
        {
            // If this isn't the active child, then treat it as if it was hidden.
            if (((wxMDIParentFrame *)pParent)->GetActiveChild() != win)
                shown=FALSE;
        }
    }
#endif
    if (!(hidden || shown))
        return NULL;

    // Hack for wxNotebook case: at least in wxGTK, all pages
    // claim to be shown, so we must only deal with the selected one.
#if wxUSE_NOTEBOOK
    // If depth is >0, we want to descend as we have more searching to do. If depth
    // is negative, that means descend to infinite depth. So don't descend if depth
    // is exactly zero
    if (depth && (win->IsKindOf(CLASSINFO(wxNotebook))))
    {
      wxNotebook* nb = (wxNotebook*) win;
      int sel = nb->GetSelection();
      if (sel >= 0)
      {
        wxWindow* child = nb->GetPage(sel);
        wxWindow* foundWin = ChildWindowFromPoint(child, pt, hidden, (depth<0)?depth:depth-1);
        if (foundWin)
           return foundWin;
      }
    }
#endif

    // If depth is >0, we want to descend as we have more searching to do. If depth
    // is negative, that means descend to infinite depth. So don't descend if depth
    // is exactly zero
    if (depth)
    {
        wxWindowList::compatibility_iterator node = win->GetChildren().GetLast();
        while (node)
        {
            wxWindow* child = node->GetData();
            wxWindow* foundWin = ChildWindowFromPoint(child, pt, hidden, (depth<0)?depth:depth-1);
            if (foundWin)
              return foundWin;
            node = node->GetPrevious();
        }
    }

    wxPoint pos = win->GetPosition();
    wxSize sz = win->GetSize();
    if (win->GetParent() && !win->IsTopLevel()) // Do not translate coords in TLWs as they are already screen coords
    {
        pos = win->GetParent()->ClientToScreen(pos);
    }

    wxRect rect(pos, sz);
    if (rect.Contains(pt))
        return win;
    else
        return NULL;
}

// The same routine again but without the window hint

wxWindow* UIUtilities::ChildWindowFromPoint(const wxPoint& pt, bool hidden /* =true */, int depth /* =-1 */)
{
    // Go backwards through the list since windows
    // on top are likely to have been appended most
    // recently.
    wxWindowList::compatibility_iterator node = wxTopLevelWindows.GetLast();
    while (node)
    {
        wxWindow* win = node->GetData();
        wxWindow* found = UIUtilities::ChildWindowFromPoint(win, pt, hidden, depth);
        if (found)
            return found;
        node = node->GetPrevious();
    }
    return NULL;
}

/// Get an appropriate control border style
wxBorder UIUtilities::GetControlBorderStyle()
{
#if wxCHECK_VERSION(2,9,0)
    return wxBORDER_THEME;
#else
#ifdef __WXMSW__
#if defined(__POCKETPC__) || defined(__SMARTPHONE__)
    return wxBORDER_SIMPLE;
#elif wxUSE_UXTHEME
    if (wxUxThemeEngine::GetIfActive())
        return wxBORDER_THEME;
#endif
    return wxBORDER_SUNKEN;
#else
    return wxBORDER_SUNKEN;
#endif
#endif
}

// Get a reasonable themed border colour
wxColour UIUtilities::GetSuitableThemedBorderColour()
{
#if defined(__WXMSW__) && wxUSE_UXTHEME
    // If on Windows XP/Vista, use more appropriate colours.
#if wxCHECK_VERSION(3,0,0)
    if (wxUxThemeIsActive())
#else
    if (wxUxThemeEngine::GetIfActive())
#endif
    {
#if 0
        //  TODO: check Windows or Vista
        int majorVersion, minorVersion;
        wxGetOsVersion(& majorVersion, & minorVersion);
        if (majorVersion >= 6)
        {
            // Vista colour
        }
#endif
        // XP default theme colour
        return wxColour(49, 106, 197);
    }
#elif defined(__WXGTK__) || defined(__WXMAC__)
    return wxColour(170, 156, 143);
#endif
    return wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
}

// Get HTML background colours for system colours
wxString UIUtilities::GetHtmlSystemBackgroundColour()
{
    wxString col = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW).GetAsString(wxC2S_HTML_SYNTAX);
    return col;
}

// Get HTML text colour for system colours
wxString UIUtilities::GetHtmlSystemTextColour()
{
    wxString col = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT).GetAsString(wxC2S_HTML_SYNTAX);
    return col;
}

// Get background and text body colours
wxString UIUtilities::GetHtmlSystemBodyColours()
{
    wxString str;
    str << wxT("bgcolor=\"") << UIUtilities::GetHtmlSystemBackgroundColour() << wxT("\" text=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"");
    return str;
}

// Are there controls immediately on this window (not children) that could benefit from a
// high-contrast background? Especially on Liquid Glass on Mac.
bool UIUtilities::NeedsHighContrastBackground(wxWindow* win)
{
#if defined(__WXMAC__) // && !defined(__x86_64__)
    wxPlatformInfo info = wxPlatformInfo::Get();

    // Tahoe uses major version number 26
    int major = info.GetOSMajorVersion();        
    if (major >= 26)
    {
        wxWindowList::compatibility_iterator node;
        for (node = win->GetChildren().GetFirst(); node; node = node->GetNext())
        {
            wxWindow* child = node->GetData();

            if (wxDynamicCast(child, wxTextCtrl) || wxDynamicCast(child, wxComboBox) || wxDynamicCast(child, wxSpinCtrl))
                return true;

            wxPanel* panel = wxDynamicCast(child, wxPanel);
            if (panel && NeedsHighContrastBackground(panel))
                return true;
        }
    }
#endif
    return false;
}

// Set a suitable panel colour: window background colour (usually white) on Windows.
// Doesn't set it on other platforms since tends to be OK.
void UIUtilities::SetSuitablePanelBackgroundColour(wxWindow* win)
{
#if 0 // def __WXMSW__
    wxColour col = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    win->SetBackgroundColour(col);
#endif
#if defined(__WXMAC__) // && !defined(__x86_64__)
    // Try to improve the situation on Tahoe and above by using
    // a grey window
    wxPlatformInfo info = wxPlatformInfo::Get();

    // Tahoe uses major version number 26
    int major = info.GetOSMajorVersion();
    //wxMessageBox(wxString::Format("Major version: %d", major));
    if (major >= 26)
    {
        //wxMessageBox(wxT("Setting background colour"));
        wxColour baseBg = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
        if (!UsingDarkTheme())
            win->SetBackgroundColour(baseBg.ChangeLightness(97));
        else
        {
            win->SetBackgroundColour(baseBg.ChangeLightness(106));
        }
    }
#endif
}

// Detect whether a dark theme is deployed
// (actually, whether text is a light colour) so we can
// adapt accordingly.

/*

// AI suggests this for determining dark mode from Win32. However,
// code that uses wxSystemSettings::GetColour won't play well with it
// because these still return light-theme values for compatibility.

// Consider integrating code from wxWidgets 3.3.1: see src/msw/darkmode.cpp
// and settings.cpp.

bool IsWindowsDarkModeEnabled() {
    HKEY hKey;
    // Registry path holding the modern personalization themes
    LPCWSTR subkey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    
    if (RegOpenKeyExW(HKEY_CURRENT_USER, subkey, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD value = 1; // Default to 1 (Light mode)
        DWORD valueSize = sizeof(value);
        
        // "AppsUseLightTheme" equals 0 for dark mode, 1 for light mode
        if (RegQueryValueExW(hKey, L"AppsUseLightTheme", nullptr, nullptr, (LPBYTE)&value, &valueSize) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return (value == 0); 
        }
        RegCloseKey(hKey);
    }
    return false;
}

*/

bool UIUtilities::UsingDarkTheme()
{
#if 1
    // Test for dark background instead of light text, since it may be more significant
    // you can still have medium-light text on a dark background.
    wxColour col(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    int averageValue = (int(col.Red()) + int(col.Green()) + int(col.Blue())) / 3;
    return (averageValue < 80);
#else
    wxColour col(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    int averageValue = (int(col.Red()) + int(col.Green()) + int(col.Blue())) / 3;
    return (averageValue > 100);
#endif
}

// Adapt a background colour to light or dark mode, returning true if there was a change.
// Pass defaults for light and dark, and the current actual colour.
bool UIUtilities::AdaptColourToLightOrDarkMode(const wxColour& defColourLight, const wxColour& defColourDark, wxColour& currentColour)
{
    if (UIUtilities::UsingDarkTheme())
    {
        if (currentColour == defColourLight)
        {
            currentColour = defColourDark;
            return true;
        }
    }
    else
    {
        if (currentColour == defColourDark)
        {
            currentColour = defColourLight;
            return true;
        }
    }

    return false;
}


// Get secondary window text colour e.g. a description in a listbox, darker colour
wxColour UIUtilities::GetWindowText2()
{
    return wxColour(96, 96, 96); // #606060
}

wxColour UIUtilities::GetWindowText2DarkTheme()
{
    return wxColour(160, 160, 160);
}

// Get tertiary window text colour e.g. further details a listbox
wxColour UIUtilities::GetWindowText3()
{
    return wxColour(wxT("#C00000"));
}

wxColour UIUtilities::GetWindowText3DarkTheme()
{
    return wxColour(wxT("#C00000"));
}

// Get a grey selection back
wxColour UIUtilities::GetGreySelectionBackground()
{
    return wxColour(230, 230, 230);
}

wxColour UIUtilities::GetGreySelectionBackgroundDarkTheme()
{
    return wxColour(40, 40, 40);
}

// Get a grey selection outline
wxColour UIUtilities::GetGreySelectionOutline()
{
    return wxColour(200, 200, 200);
}

#define ADD_ENCODING(a, b) arr.Add(b);

/// Gets character set names
bool UIUtilities::GetCharacterSetNames(wxArrayString& arr)
{
    ADD_ENCODING(_T("Unicode UTF-8"),                   _T("utf-8"))
    ADD_ENCODING(_T("ISO Latin 1 (West European)"),     _T("iso-8859-1"))
    ADD_ENCODING(_T("ISO Latin 2 (East European)"),     _T("iso-8859-2"))
    ADD_ENCODING(_T("ISO Latin 3 (South European)"),    _T("iso-8859-3"))
    ADD_ENCODING(_T("ISO Latin 4 (North European)"),    _T("iso-8859-4"))
    ADD_ENCODING(_T("ISO Cyrillic"),                    _T("iso-8859-5"))
    ADD_ENCODING(_T("ISO Arabic"),                      _T("iso-8859-6"))
    ADD_ENCODING(_T("ISO Greek"),                       _T("iso-8859-7"))
    ADD_ENCODING(_T("ISO Hebrew"),                      _T("iso-8859-8"))
    ADD_ENCODING(_T("ISO Latin 5 (Turkish)"),           _T("iso-8859-9"))
    ADD_ENCODING(_T("ISO Latin 6 (Nordic)"),            _T("iso-8859-10"))
    ADD_ENCODING(_T("ISO Thai"),                        _T("iso-8859-11"))
    ADD_ENCODING(_T("ISO Latin 7 (Baltic)"),            _T("iso-8859-13"))
    ADD_ENCODING(_T("ISO Latin 8 (Celtic)"),            _T("iso-8859-14"))
    ADD_ENCODING(_T("ISO Latin 9"),                     _T("iso-8859-15"))

    ADD_ENCODING(_T("Windows 437 (Original)"),          _T("windows-437"))
    ADD_ENCODING(_T("Windows 850 (Latin 1)"),           _T("windows-850"))
    ADD_ENCODING(_T("Windows 852 (Latin 2)"),           _T("windows-852"))
    ADD_ENCODING(_T("Windows 855 (Cyrillic)"),          _T("windows-855"))
    ADD_ENCODING(_T("Windows 856 (Cyrillic)"),          _T("windows-856"))
    ADD_ENCODING(_T("Windows 874 (Thai)"),              _T("windows-874"))
    ADD_ENCODING(_T("Windows 932 (Japanese)"),          _T("windows-932"))
    ADD_ENCODING(_T("Windows 936 (Simplified Chinese)"),_T("windows-936"))
    ADD_ENCODING(_T("Windows 949 (Korean)"),            _T("windows-949"))
    ADD_ENCODING(_T("Windows 950 (Traditional Chinese)"),_T("windows-950"))

    ADD_ENCODING(_T("Windows 1250 (East European)"),    _T("windows-1250"))
    ADD_ENCODING(_T("Windows 1251 (Cyrillic)"),         _T("windows-1251"))
    ADD_ENCODING(_T("Windows 1252 (West European)"),    _T("windows-1252"))
    ADD_ENCODING(_T("Windows 1253 (Greek)"),            _T("windows-1253"))
    ADD_ENCODING(_T("Windows 1254 (Turkish)"),          _T("windows-1254"))
    ADD_ENCODING(_T("Windows 1255 (Hebrew)"),           _T("windows-1255"))
    ADD_ENCODING(_T("Windows 1256 (Arabic)"),           _T("windows-1256"))
    ADD_ENCODING(_T("Windows 1257 (Baltic)"),           _T("windows-1257"))
    ADD_ENCODING(_T("Windows 1258 (Vietnamese)"),       _T("windows-1258"))

    ADD_ENCODING(_T("US ASCII"),                        _T("us-ascii"))

    ADD_ENCODING(_T("KOI8 (Russian)"),                  _T("koi8-r"))
    ADD_ENCODING(_T("KOI8 (Ukrainian)"),                _T("koi8-r-u")) // ?

    return true;
}

#if defined(__WXMAC__)

#if 0
// Returns the native path for a file URL
static wxString URLToNativePath( const wxString& url ) 
{
    wxFileName filename = wxFileSystem::URLToFileName(url);
    return filename.GetFullPath();
}
#endif

// Returns the file URL for a native path
static wxString NativePathToURL( const wxString& path ) 
{
    return wxFileSystem::FileNameToURL(path);
}

#if !wxCHECK_VERSION(2,9,0)
/*
Below FinderLaunch function comes from:
http://developer.apple.com/technotes/tn/tn1002.html#fndrask
*/
    /* FinderLaunch converts a list of nTargets FSSpec records
    pointed to by the targetList parameter and converts the
    list to an Apple Event.  It then sends that event to the
    Finder.  The array of FSSpec records pointed to by the
    targetList parameter may contain references to files,
    folders, or applications.  The net effect of this command
    is equivalent to the user selecting an icon in one of the
    Finder's windows and then choosing the open command from
    the Finder's file menu. */
static OSErr FinderLaunch(long nTargets, FSSpec *targetList) {
    OSErr err;
    AppleEvent theAEvent, theReply;
    AEAddressDesc fndrAddress;
    AEDescList targetListDesc;
    OSType fndrCreator;
    Boolean wasChanged;
    AliasHandle targetAlias;
    long index;

        /* set up locals  */
    AECreateDesc(typeNull, NULL, 0, &theAEvent);
    AECreateDesc(typeNull, NULL, 0, &fndrAddress);
    AECreateDesc(typeNull, NULL, 0, &theReply);
    AECreateDesc(typeNull, NULL, 0, &targetListDesc);
    targetAlias = NULL;
    fndrCreator = 'MACS';

        /* verify parameters */
    if ((nTargets == 0) || (targetList == NULL)) {
        err = paramErr;
        goto bail;
    }

        /* create an open documents event targeting the
        finder */
    err = AECreateDesc(typeApplSignature, (Ptr) &fndrCreator,
        sizeof(fndrCreator), &fndrAddress);
    if (err != noErr) goto bail;
    err = AECreateAppleEvent(kCoreEventClass, kAEOpenDocuments,
        &fndrAddress, kAutoGenerateReturnID,
        kAnyTransactionID, &theAEvent);
    if (err != noErr) goto bail;

        /* create the list of files to open */
    err = AECreateList(NULL, 0, false, &targetListDesc);
    if (err != noErr) goto bail;
    for ( index=0; index < nTargets; index++) {
        if (targetAlias == NULL)
            err = NewAlias(NULL, (targetList + index),
                  &targetAlias);
        else err = UpdateAlias(NULL, (targetList + index),
                   targetAlias, &wasChanged);
        if (err != noErr) goto bail;
        HLock((Handle) targetAlias);
        err = AEPutPtr(&targetListDesc, (index + 1),
              typeAlias, *targetAlias,
              GetHandleSize((Handle) targetAlias));
        HUnlock((Handle) targetAlias);
        if (err != noErr) goto bail;
    }

        /* add the file list to the Apple Event */
    err = AEPutParamDesc(&theAEvent, keyDirectObject,
          &targetListDesc);
    if (err != noErr) goto bail;

        /* send the event to the Finder */
    err = AESend(&theAEvent, &theReply, kAENoReply,
        kAENormalPriority, kAEDefaultTimeout, NULL, NULL);

        /* clean up and leave */
bail:
    if (targetAlias != NULL) DisposeHandle((Handle) targetAlias);
    AEDisposeDesc(&targetListDesc);
    AEDisposeDesc(&theAEvent);
    AEDisposeDesc(&fndrAddress);
    AEDisposeDesc(&theReply);
    return err;
}
#endif
#endif

// Views an HTML URL
bool UIUtilities::ViewHTMLFile(const wxString& url)
{
#ifdef __WXMAC__
    wxString url1(url);
    if (url1.Lower().Find(wxT("://")) == wxNOT_FOUND) // url1.Left(5) != wxT("file:") && url1.Left(5) != wxT("http:"))
        url1 = NativePathToURL(url1);

    OSStatus err;
    ICInstance inst;
    //SInt32 startSel;
    //SInt32 endSel;
    long startSel, endSel;

    err = ICStart(&inst, 'STKA'); // put your app creator code here
    if (err == noErr) {
#if !TARGET_CARBON
        err = ICFindConfigFile(inst, 0, nil);
#endif
        if (err == noErr)
        {
            ConstStr255Param hint = 0;
            startSel = 0;
            endSel = url1.Length();
            err = ICLaunchURL(inst, hint, url1.fn_str(), endSel, &startSel, &endSel);
            
            if (err != noErr)
                wxLogDebug(wxT("ICLaunchURL error %d for %s"), (int) err, url1.c_str());
        }
        ICStop(inst);
        return true;
    }
    else
    {
        wxLogDebug(wxT("ICStart error %d"), (int) err);
        return false;
    }
#elif defined(__WXWINCE__)
    SHELLEXECUTEINFO shellInfo;
    shellInfo.cbSize = sizeof(SHELLEXECUTEINFO);
    shellInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
    shellInfo.hwnd = 0;
    shellInfo.lpVerb = wxT("Edit");
    shellInfo.lpFile = (const wxChar*) url;
    shellInfo.lpParameters = NULL;
    shellInfo.lpDirectory = NULL;
    shellInfo.nShow = SW_SHOW;
    shellInfo.hInstApp = wxGetInstance();
    shellInfo.lpIDList = 0;
    shellInfo.lpClass = 0;
    shellInfo.hkeyClass = 0;
    shellInfo.dwHotKey = 0;
    shellInfo.hIcon = 0;
    shellInfo.hProcess = 0;

    return ShellExecuteEx(& shellInfo) != 0;
#elif defined(__WXMSW__)
    ShellExecute((HWND) (wxTheApp->GetTopWindow() ? wxTheApp->GetTopWindow()->GetHWND() : NULL),
                 NULL, url.c_str(),NULL,wxT(""),SW_SHOWNORMAL);
    return true;
#else
    bool ok = false;

#ifdef __UNIX__
    // To override the browser used
    {
        wxString command = wxGetenv(wxT("BROWSERPRIORITY"));
        if (!command.IsEmpty())
        {
            wxString url2 = url;
            if (url2.Find(wxT("http://")) == -1 && url2.Find(wxT("file:")) == -1)
                url2 = wxT("file:") + url2;
            command = command + wxT(" \"") + url2 + wxT("\"");

            ok = (wxExecute(command, false) != 0);
            if (ok)
                return true;
        }
    }
#endif

    // First, try using xdg-open.
    wxString xdgOpen = wxT("/usr/bin/xdg-open");
    if (wxFileExists(xdgOpen))
    {
        wxString cmd = xdgOpen + wxT(" \"") + url + wxT("\"");
        ok = (wxExecute(cmd, false) != 0);
        if (ok)
            return true;
    }

    wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(wxT("html"));
    if ( ft )
    {
        wxString cmd;
        // NB: quotes are necessary or a URL with spaces will open multiple browsers.
        // Replacing with %20 doesn't work since it ends up with %5220 or something similar.
        wxString url2 = wxT("\"") + url + wxT("\"");
        ok = ft->GetOpenCommand(&cmd,
                                 wxFileType::MessageParameters(url2, _T("")));
        delete ft;

        if (ok)
        {
            // TODO: check this is correct.
            cmd.Replace(wxT("file://"), wxT(""));

#ifdef __UNIX__
            // First check if we can really find it in the path
            wxArrayString args = FileUtilities::SplitCommand(cmd);
            if (args.GetCount() > 0)
            {
                wxString actualCmd = args[0];
                wxString fullCmdPath = FileUtilities::FindInPath(actualCmd);
                if (fullCmdPath.IsEmpty())
                {
                    wxString msg(wxString::Format(_("Could not find command %s in PATH"), actualCmd.c_str()));
                    wxLogDebug(msg);
                    ok = false;
                }
                else
                {
                    ok = (wxExecute(cmd, false) != 0);
                    if (ok)
                        return true;
                }
            }
#else
            ok = (wxExecute(cmd, false) != 0);
            if (ok)
                return true;
#endif
        }
    }

    if (!ok)
    {
        wxLogDebug(wxT("Could not find browser from MIME types, looking at BROWSER variable and defaults."));
        wxString command = wxGetenv(wxT("BROWSER"));
        if (command.IsEmpty())
        {
            if (wxFileExists(wxT("/usr/bin/htmlview")))
                command = wxT("/usr/bin/htmlview");
        }
        if (!command.IsEmpty())
        {
            wxString url2 = url;
            if (url2.Find(wxT("http://")) == -1 && url2.Find(wxT("file:")) == -1)
                url2 = wxT("file:") + url2;
            command = command + wxT(" \"") + url2 + wxT("\"");

            ok = (wxExecute(command, false) != 0);
            if (ok)
                return true;
        }
    }

    if (!ok)
    {
        wxMessageBox(_("Could not determine the file type for extension html. Please edit your MIME types or set the BROWSER environment variable."), wxT("Browsing Problem"), wxOK|wxICON_EXCLAMATION);
    }
    return ok;
#endif
}

// Execute the command.
// 1. If HTML file, call ViewHTMLFile.
// 2. If there's an extension and an associated
//    application, run the app + document.
// 3. If the application exists, run the application.
bool UIUtilities::ExecuteFile(const wxString& command, const wxString& specificErrorMessage, bool failSilently)
{
    wxString path, file, ext;

    // Don't be misled by non-extension dots in command paths
    FileUtilities::SplitPath(command, & path, & file, & ext);

    wxString extLower(ext.Lower());
    if (extLower == wxT("html") || 
        extLower == wxT("htm") || 
        extLower == wxT("sgml"))
    {
        ViewHTMLFile(command);
        return true;
    }
#ifdef __WXMAC__
    else
    {
#if wxCHECK_VERSION(2,9,0) && !wxOSX_USE_CARBON
        return wxLaunchDefaultApplication(command);
#else
        wxFileName fn(command);
        fn.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_TILDE|wxPATH_NORM_ABSOLUTE);
        wxString cmd = fn.GetFullPath();
        wxSplitPath(command, & path, & file, & ext);

        if (ext.IsEmpty() || ext == wxT(".app"))
        {
              if (cmd.GetChar(0) != wxT('"'))
                  cmd = wxT("\"") + cmd + wxT("\"");
              return (wxExecute(cmd) != 0);
        }

        FSSpec fsSpec;
        wxMacFilename2FSSpec(command, &fsSpec);

        return ( FinderLaunch(1 /*one file*/, &fsSpec) == noErr ) ;
#endif
    }
#else
    else
    {
        bool isApp = false;
#ifdef __WXMSW__
        if (command.Lower().Find(wxT(".exe")) != wxNOT_FOUND ||
            command.Lower().Find(wxT(".com")) != wxNOT_FOUND ||
            command.Lower().Find(wxT(".cmd")) != wxNOT_FOUND ||
            command.Lower().Find(wxT(".bat")) != wxNOT_FOUND)
            isApp = true;
#endif
        if (ext.IsEmpty())
            isApp = true;

        if (isApp)
        {
#if 1
            long pid = wxExecute(command);

#ifdef __WXMSW__
            return (pid != 0);
#else
            // Unfortunately this still doesn't work on Linux: a valid PID
            // is still returned.
            bool success = wxProcess::Exists(pid);
            //wxPrintf(wxT("Process success: %d\n"), (int) success);
            return success;
#endif

#else
            wxString command2 = actualCommand ;
            if (command2.GetChar(0) != wxT('"'))
                command2 = wxT("\"") + actualCommand + wxT("\"");

            if (!arguments.IsEmpty())
            {
                command2 += wxT(" ");
                if (arguments.GetChar(0) != wxT('"'))
                    command2 += (wxT("\"") + arguments + wxT("\""));
                else
                    command2 += arguments;
            }
            //wxPrintf(wxT("Executing: %s\n"), command2.c_str());

            return (wxExecute(command2) != 0);
#endif
        }

        wxString msg;
        wxString errMsg = specificErrorMessage;
        if (errMsg.IsEmpty())
        {
#ifdef __WXMSW__
            errMsg = _("Please install a suitable application.");
#else
            errMsg = _("Please install a suitable application and/or edit your MIME types.");
#endif
        }

#if defined(__UNIX__)
        // First, try using xdg-open.
        wxString xdgOpen = wxT("/usr/bin/xdg-open");
        if (wxFileExists(xdgOpen))
        {
            wxString cmd;
            if (command.GetChar(0) != wxT('"'))
                cmd = xdgOpen + wxT(" \"") + command + wxT("\"");
            else
                cmd = xdgOpen + wxT(" ") + command;
            bool ok = (wxExecute(cmd, false) != 0);
            if (ok)
                return true;
        }
#endif

        if (!ext.IsEmpty())
        {
            wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(ext);
            if ( !ft )
            {
                if (!failSilently)
                {
                    wxString msg;
                    msg.Printf(_("Could not determine the application for extension %s.\n%s"), ext.c_str(), errMsg.c_str());
                    wxMessageBox(msg, wxT("Run command"), wxOK|wxICON_EXCLAMATION);
                }
                return false;
            }
            
            wxString cmd;
            wxString params = command;
#ifdef __UNIX__
            if (params.GetChar(0) != wxT('"'))
                params = wxT("\"") + params + wxT("\"");
#endif
            bool ok = ft->GetOpenCommand(&cmd,
                wxFileType::MessageParameters(params));
#ifdef __UNIX__
            // Just in case we accidentally have double-quotes
            cmd.Replace(wxT("\"\""), wxT("\""));
#endif
            delete ft;
            
            if (!ok)
            {
                // TODO: some kind of configuration dialog here.
                if (!failSilently)
                {
                    wxString msg;
                    msg.Printf(wxT("Could not determine the command for running %s.\n%s"), command.c_str(), errMsg.c_str());
                    
                    wxMessageBox(msg, wxT("Run command"), wxOK|wxICON_EXCLAMATION);
                }
                return false;
            }

            wxLogDebug(cmd);
            ok = (wxExecute(cmd, false) != 0);
            return ok;
        }
        return false;
    }
#endif
    return true;
}

/// Execute a command and record the output. Pass an error string to be recorded if the command fails.
bool UIUtilities::ExecuteCommand(const wxString& cmd, const wxString& errorStr, wxString& log, wxArrayString* lines)
{
    wxArrayString output, errors;
    wxLogNull logNull;
    wxBusyCursor busy;
    
    int ret = wxExecute(cmd, output, errors);
    
    size_t i;
    for (i = 0; i < errors.GetCount(); i++)
    {
        log << errors[i] << wxT("\n");
        if (lines)
            lines->Add(errors[i]);
    }
    
    for (i = 0; i < output.GetCount(); i++)
    {
        log << output[i] << wxT("\n");
        if (lines)
            lines->Add(output[i]);
    }
    
    if (ret == -1 /* && !errorStr.IsEmpty() */)
    {
        if (!errorStr.IsEmpty())
            log << errorStr << wxT("\n");
        return false;
    }
    
    return true;
}

/// Views a PDF
bool UIUtilities::ViewPDFFile(const wxString& pdfFile)
{
#ifdef __WXMAC__
    return ExecuteFile(pdfFile);
#elif defined(__WXMSW__)
    return ExecuteFile(pdfFile, _("Please download and install a suitable PDF viewer, such as Adobe Acrobat Reader."));
#else
    bool ok = ExecuteFile(pdfFile, wxEmptyString, true /* fail silently */);
    if (!ok)
    {
        wxLogDebug(wxT("Could not find PDF viewer from MIME types, looking at PDFVIEWER variable and defaults."));
        wxString command = wxGetenv(wxT("PDFVIEWER"));
        if (command.IsEmpty())
        {
            if (wxFileExists(wxT("/usr/bin/xpdf")))
                command = wxT("/usr/bin/xpdf");
        }
        if (!command.IsEmpty())
        {
            command = command + wxT(" \"") + pdfFile + wxT("\"");

            ok = (wxExecute(command, false) != 0);
            if (ok)
                return true;
        }
    }

    if (!ok)
    {
        wxMessageBox(_("Could not determine the file type for extension pdf. Please edit your MIME types, or set the PDFVIEWER environment variable."), wxT("PDF Viewing Problem"), wxOK|wxICON_EXCLAMATION);
    }
    return ok;
#endif
}

/// Is child a descendant of parent?
bool UIUtilities::IsDescendant(wxWindow* parent, wxWindow* child)
{
    wxWindow* p = child;
    while (p)
    {
        if (p == parent)
            return true;
        p = p->GetParent();
    }
    return false;
}

// Get the index of the given named wxNotebook page
int UIUtilities::FindNotebookPage(wxBookCtrlBase* notebook, const wxString& name)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (name == notebook->GetPageText(i))
            return i;
    return -1;
}

// Get the index of the given wxNotebook page, by window id
int UIUtilities::FindNotebookPage(wxBookCtrlBase* notebook, long windowId)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (windowId == notebook->GetPage(i)->GetId())
            return i;
    return -1;
}

#if wxCHECK_VERSION(2,7,2)
int UIUtilities::FindNotebookPage(wxAuiNotebook* notebook, const wxString& name)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (name == notebook->GetPageText(i))
            return i;
    return -1;
}
#endif

// Get the index of the page, by window
int UIUtilities::FindNotebookPage(wxBookCtrlBase* notebook, wxWindow* window)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (window == notebook->GetPage(i))
            return i;
    return -1;
}

#if wxCHECK_VERSION(2,7,2)
int UIUtilities::FindNotebookPage(wxAuiNotebook* notebook, wxWindow* window)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (window == notebook->GetPage(i))
            return i;
    return -1;
}
#endif

// Find the first ancestor that's a notebook
wxNotebook* UIUtilities::FindNotebookAncestor(wxWindow* win)
{
    wxWindow* p = win;
    while (p && !p->IsKindOf(CLASSINFO(wxNotebook)))
        p = p->GetParent();
    return wxDynamicCast(p, wxNotebook);
}

// Find the first ancestor that's an AUI notebook
wxAuiNotebook* UIUtilities::FindAuiNotebookAncestor(wxWindow* win)
{
    wxWindow* p = win;
    while (p && !p->IsKindOf(CLASSINFO(wxAuiNotebook)))
        p = p->GetParent();
    return wxDynamicCast(p, wxAuiNotebook);
}

// Make sure that the parent AUI notebooks are all selected to
// reflect that editing is going on in the child
void UIUtilities::EnsureParentAuiTabSelected(wxWindow* child)
{
    wxWindow* p = child;
    while (p && !p->IsTopLevel())
    {
        if (p->GetParent())
        {
            wxAuiNotebook* notebookParent = wxDynamicCast(p->GetParent(), wxAuiNotebook);
            if (notebookParent)
            {
                int idx = FindNotebookPage(notebookParent, p);
                if (idx != -1 && (notebookParent->GetSelection() != idx))
                {
                    notebookParent->SetSelection(idx);
                }
            }
        }
        p = p->GetParent();
    }
}

// Is parent really the ancestor of child?
bool UIUtilities::HasDescendant(wxWindow* parent, wxWindow* child)
{
    wxWindow* p = child;
    while (p)
    {
        if (p == parent)
            return true;
        p = p->GetParent();
    }
    return false;
}

/// Find a descendant window of this class
wxWindow* UIUtilities::FindDescendantOfClass(wxWindow* win, wxClassInfo* classInfo)
{
    if (win->IsShownOnScreen() && win->IsKindOf(classInfo))
        return win;

    wxWindowList::compatibility_iterator node;
    for (node = win->GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wxWindow* child = node->GetData();

        wxWindow* w = FindDescendantOfClass(child, classInfo);
        if (w)
            return w;
    }
    return NULL;
}

// Find a descendant window of this class at the shallowest level in the sizer hierarchy.
// Also returns the parent sizer of the window.
wxWindow* UIUtilities::FindDescendantOfClassForSizer(wxSizer* sizer, wxClassInfo* classInfo, wxSizer** parentSizer)
{
    for (wxSizerItemList::compatibility_iterator node = sizer->GetChildren().GetFirst();
          node; node = node->GetNext())
    {
        wxSizerItem *item = node->GetData();
        wxSizer *childSizer = item->GetSizer();
        wxWindow *childWindow = item->GetWindow();

        if (childWindow && childWindow->IsKindOf(classInfo))
        {
            * parentSizer = sizer;
            return childWindow;
        }

        if (childSizer)
        {
            wxWindow* win = FindDescendantOfClassForSizer(childSizer, classInfo, parentSizer);
            if (win)
                return win;
        }
    }

    return NULL;
}


// Find an hrule that appears just before the standard button sizer.
wxWindow* UIUtilities::FindHRuleBeforeStandardButtons(wxSizer* sizer, wxSizer** parentSizer)
{
    for (wxSizerItemList::compatibility_iterator node = sizer->GetChildren().GetFirst();
          node; node = node->GetNext())
    {
        wxSizerItem *item = node->GetData();
        wxSizer *childSizer = item->GetSizer();
        wxWindow *childWindow = item->GetWindow();

        if (childWindow && childWindow->IsKindOf(CLASSINFO(wxStaticLine)) && ((childWindow->GetWindowStyle() & wxLI_HORIZONTAL) == wxLI_HORIZONTAL))
        {
            if (node->GetNext())
            {
                wxSizerItem *nextItem = node->GetNext()->GetData();
                wxSizer *nextChildSizer = nextItem->GetSizer();

                if (nextChildSizer && SizerContainsStandardButtons(nextChildSizer))
                {
                    * parentSizer = sizer;
                    return childWindow;
                }
            }
        }

        if (childSizer)
        {
            wxWindow* win = FindHRuleBeforeStandardButtons(childSizer, parentSizer);
            if (win)
                return win;
        }
    }

    return NULL;
}

// Does this sizer or its descendant contain standard buttons e.g. OK, Cancel?
bool UIUtilities::SizerContainsStandardButtons(wxSizer* sizer)
{
    if (sizer->IsKindOf(CLASSINFO(wxStdDialogButtonSizer)))
        return true;

    int stdButtonCount = 0;
    for (wxSizerItemList::compatibility_iterator node = sizer->GetChildren().GetFirst();
          node; node = node->GetNext())
    {
        wxSizerItem *item = node->GetData();
        wxWindow *childWindow = item->GetWindow();
        wxSizer *childSizer = item->GetSizer();
        if (childWindow &&
            ((childWindow->GetId() == wxID_OK) || (childWindow->GetId() == wxID_APPLY) ||
            (childWindow->GetId() == wxID_CANCEL)))
            stdButtonCount ++;

        if (childSizer)
        {
            if (SizerContainsStandardButtons(childSizer))
                return true;
        }
    }

    return stdButtonCount > 0;
}

// Copy wxMenu, except those items specified.
wxMenu* UIUtilities::CopyMenu(wxMenu* menu, const wxArrayInt& exceptThese)
{
    wxASSERT(menu != NULL);
    if (!menu)
        return NULL;

    wxMenu* newMenu = new wxMenu;
    for (size_t i = 0; i < menu->GetMenuItems().GetCount(); i++)
    {
        wxMenuItem* item = (wxMenuItem*) menu->GetMenuItems().Item(i)->GetData();
        if (item->GetSubMenu())
        {
            newMenu->Append(item->GetId(), item->GetItemLabel(), CopyMenu(item->GetSubMenu(), exceptThese));
        }
        else
        {
            if (exceptThese.Index(item->GetId()) == wxNOT_FOUND)
                newMenu->Append(item->GetId(), item->GetItemLabel(), item->GetHelp(), item->GetKind());
        }
    }

    return newMenu;
}

// Creates a menu from the menubar
wxMenu* UIUtilities::CreateContextMenu(wxMenuBar* menuBar, const wxArrayString menuTitles,
                                       const wxString& fallbackTitle, wxMenu* fallbackMenu)
{
    wxArrayInt exceptThese;

    wxMenu* contextMoreMenu = new wxMenu;
    size_t i;
    for (i = 0; i < menuTitles.GetCount(); i++)
    {
        wxString menuTitle = menuTitles[i];
        int idx = menuBar->FindMenu(wxGetTranslation(menuTitle));
        wxMenu* menu = idx == -1 ? NULL : menuBar->GetMenu(idx);
        if (!menu)
        {
            if (menuTitle == fallbackTitle)
                menu = fallbackMenu;
#ifdef __WXDEBUG__
            if (!menu)
                wxLogError(wxT("No menu for %s"), menuTitle.c_str());
#endif
        }
        if (menu)
        {
            contextMoreMenu->Append(wxID_ANY, wxGetTranslation(menuTitle), CopyMenu(menu, exceptThese));
        }
    }
    return contextMoreMenu;
}

// Format a string to a list of strings that fit in the given box.
// Interpret %n and 10 or 13 as a new line.

/*
#define FORMAT_TEXT_ALIGN_LEFT    1
#define FORMAT_TEXT_ALIGN_RIGHT   2
#define FORMAT_TEXT_ALIGN_HCENTRE 4
#define FORMAT_TEXT_ALIGN_TOP     8
#define FORMAT_TEXT_ALIGN_BOTTOM  16
#define FORMAT_TEXT_ALIGN_VCENTRE 32
*/

bool UIUtilities::FormatText(wxDC& dc, const wxString& text2, const wxRect& rect, int style, bool measureOnly, int* totalHeight)
{
    wxString text(text2);
    text.Replace(wxT("\r\n"), wxT("\n"));

    int width = rect.GetWidth();
    //int height = rect.GetHeight();

    // First, parse the string into a list of words
    wxArrayString word_list;

    // Make new lines into NULL strings at this point
    size_t i = 0; int j = 0; size_t len = text.Length();

    wxString word;
    // word.Alloc(30); // Seems to be a bug in string allocation that causes assertion when first appending
    bool end_word = false; bool new_line = false;
    while (i < len)
    {
        switch ((long) text[i])
        {
        case wxT('%'):
            {
                i ++;
                if (i == len)
                { word += wxT('%'); j ++; }
                else
                {
                    if (text[i] == wxT('n'))
                    { new_line = true; end_word = true; i++; }
                    else
                    { word += wxT('%'); word += text[i]; i ++; }
                }
                break;
            }
        case 10:
            {
                new_line = true; end_word = true; i++;
                break;
            }
        case 13:
            {
                new_line = true; end_word = true; i++;
            }
        case wxT(' '):
            {
                end_word = true;
                i ++;
                break;
            }
        default:
            {
                word += text[i];
                i ++;
                break;
            }
        }
        if (i == len) end_word = true;
        if (end_word)
        {
            if (!word.IsEmpty())
                word_list.Add(word);

            word.Empty();
            end_word = false;
        }
        if (new_line)
        {
            word_list.Add(wxEmptyString);
            new_line = false;
        }
    }
    // Now, make a list of strings which can fit in the box
    wxArrayString string_list;

    wxString buffer;
    wxCoord x, y;
    for (i = 0; i < word_list.GetCount(); i++)
    {
        wxString oldBuffer(buffer);

        wxString s = word_list[i];
        if (s.IsEmpty())
        {
            // FORCE NEW LINE
            // if (buffer.Length() > 0) // Allow blank lines
                string_list.Add(buffer);

            buffer.Empty();
        }
        else
        {
            if (buffer.Length() != 0)
                buffer += wxT(" ");

            buffer += s;
            dc.GetTextExtent(buffer, &x, &y);

            if (x > width)
            {
                dc.GetTextExtent(s, &x, &y);
                if (x > width)
                {
                    // The word itself is also wider than the box.
                    // Split.
                    buffer = oldBuffer;
                    if (buffer.Length() > 0)
                        buffer += wxT(" ");

                    int pos = 0;
                    while (pos < (int) s.Length())
                    {
                        wxChar ch = s[pos];
                        wxString temp = buffer;
                        temp += ch;
                        dc.GetTextExtent(temp, &x, &y);
                        if (x > width)
                        {
                            string_list.Add(buffer);
                            buffer = wxEmptyString;
                            buffer += ch;
                        }
                        else
                            buffer += ch;

                        pos ++;
                    }
                }
                else
                {
                    // Start a new line
                    if (oldBuffer.Length() > 0)
                        string_list.Add(oldBuffer);

                    buffer.Empty();
                    buffer += s;
                }
            }
        }
    }
    if (buffer.Length() != 0)
        string_list.Add(buffer);

    // Now draw the lines

    if (!measureOnly)
        dc.SetClippingRegion(rect);

    wxCoord textWidth, textHeight;
    dc.GetTextExtent(wxT("X"), &textWidth, &textHeight);

    int posY = rect.y ;

    if (style & FORMAT_TEXT_ALIGN_BOTTOM)
    {
        posY = rect.y + rect.height - string_list.GetCount() * textHeight;
    }
    else if (style & FORMAT_TEXT_ALIGN_VCENTRE)
    {
        posY = wxMax(rect.y, (int) (rect.y + (rect.height - int(string_list.GetCount()) * textHeight)/2));
    }

    for (i = 0; i < string_list.GetCount(); i++)
    {
        wxString str(string_list[i]);

        x = rect.x;

        if (style & FORMAT_TEXT_ALIGN_RIGHT)
        {
            int lineWidth, lineHeight;
            dc.GetTextExtent(str, &lineWidth, &lineHeight);
            x = wxMax(rect.x, rect.x + rect.width - lineWidth);
        }
        else if (style & FORMAT_TEXT_ALIGN_HCENTRE)
        {
            int lineWidth, lineHeight;
            dc.GetTextExtent(str, &lineWidth, &lineHeight);
            x = wxMax(rect.x, rect.x + (rect.width - lineWidth) / 2);
        }

        if (!measureOnly)
            dc.DrawText(str, x, posY);
        posY += textHeight;
    }

    if (!measureOnly)
        dc.DestroyClippingRegion();

    if (totalHeight)
        *totalHeight = (posY - rect.y);

    return true;
}

wxColour UIUtilities::GetColourFromUserEx(wxWindow *parent, const wxColour& colInit, const wxString& caption)
{
    wxColourData data;
    data.SetChooseFull(true);
    if ( colInit.Ok() )
    {
        data.SetColour((wxColour &)colInit); // const_cast
    }

    wxColour colRet;
    wxColourDialogEx dialog(parent, &data);
    if (!caption.IsEmpty())
        dialog.SetTitle(caption);
    if ( dialog.ShowModal() == wxID_OK )
    {
        colRet = dialog.GetColourData().GetColour();
    }
    //else: leave it invalid

    return colRet;
}

#ifdef __WXMSW__
wxString UIUtilities::GetFontName(const wxString& filename)
{
    // Doesn't seem to work unfortunately.
    // From http://read.pudn.com/downloads94/sourcecode/windows/bitmap/378545/fontview/fontview.c__.htm
    // See also http://www.codeproject.com/Articles/4190/XFont-Get-font-name-and-file-information
    typedef BOOL (WINAPI *PGFRI)(LPCWSTR, DWORD *, LPVOID, DWORD);

    HINSTANCE hDLL = ::LoadLibraryW(L"GDI32.DLL");
    if (hDLL != 0)
    {
        PGFRI GetFontResourceInfoW = (PGFRI)GetProcAddress(hDLL, "GetFontResourceInfoW");
        if (GetFontResourceInfoW)
        {
            WCHAR typeFaceName[1024];
            memset(typeFaceName, (int) '\0', sizeof(typeFaceName));

            /* Get the font name */   
            DWORD dwSize = 1024;
            if (!GetFontResourceInfoW(filename.c_str(), &dwSize, typeFaceName, 1))   
            {
                return wxEmptyString;
            }

            wxString fontName = wxConvCurrent->cWC2WX(typeFaceName);
            return fontName;
        }
    }
    return wxEmptyString;
}
#else
wxString UIUtilities::GetFontName(const wxString& WXUNUSED(filename))
{
    return wxEmptyString;
}
#endif

// Fix static headings with a bold font since DialogBlocks generates code that
// wxOSX doesn't like (creates the wrong font family when using the font ctor)
void UIUtilities::FixBoldHeadings(wxWindow* win, bool recurse)
{
    wxWindowList::compatibility_iterator node = win->GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = node->GetData();
        wxStaticText* staticText = wxDynamicCast(child, wxStaticText);
        if (staticText && staticText->GetFont().IsOk() && staticText->GetFont().GetWeight() == wxFONTWEIGHT_BOLD)
        {
            wxFont boldFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
#if wxCHECK_VERSION(3,1,0)
            boldFont.MakeBold(); // Not available in wxWidgets 2.8
#else
            boldFont.SetWeight(wxFONTWEIGHT_BOLD);
#endif
            staticText->SetFont(boldFont);

            // So we know where we've applied it
#if 0 // def __WXDEBUG__
            staticText->SetForegroundColour(*wxRED);
#endif
        }

        if (recurse && child && child->GetChildren().GetCount() > 0)
        {
            FixBoldHeadings(child, recurse);
        }

#ifdef __WXDEBUG__
        wxCheckBox* checkBoxCtrl = wxDynamicCast(child, wxCheckBox);
        if (checkBoxCtrl && checkBoxCtrl->GetFont().IsOk() && checkBoxCtrl->GetFont().GetWeight() == wxFONTWEIGHT_BOLD)
        {
            wxASSERT_MSG(false, wxT("Bold checkbox detected"));
        }
#endif

        node = node->GetNext();
    }
}

// Returns the text control for a combobox for focusing purposes,
// on relevant platforms. If no text control, returns the control itself.
wxWindow* UIUtilities::GetTextFocusWindow(wxComboBox* comboBox)
{
#ifdef __WXMAC__
    wxWindow* win = FindDescendantOfClass(comboBox, CLASSINFO(wxTextCtrl));
    if (!win)
        win = comboBox;
    return win;
#else
    return comboBox;
#endif
}

// Is a modal dialog showing?
bool UIUtilities::IsModalDialogShowing()
{
    for ( wxWindowList::compatibility_iterator node = wxTopLevelWindows.GetFirst();
    node;
    node = node->GetNext() )
    {
        wxWindow *win = node->GetData();
        wxDialog* dialog = wxDynamicCast(win, wxDialog);
        if (dialog && dialog->IsModal())
        {
            return true;
        }
    }
    return false;
}

// Restrict window rect to an available display
bool UIUtilities::FixWindowRectForAvailableDisplays(wxRect& rect)
{
    if (rect.GetPosition() == wxDefaultPosition || rect.GetSize() == wxDefaultSize)
        return true;

#ifdef __WXDEBUG__
    // For debugging purposes
    wxRect oldRect(rect);
    wxUnusedVar(oldRect);
#endif

    wxRect primaryDisplayRect(-1, -1, -1, -1);
    size_t n = wxDisplay::GetCount();
    size_t i = 0;
    for (i = 0; i < n; i++)
    {
        wxDisplay display(i);
        wxRect r = display.GetClientArea();
        if (i == 0)
            primaryDisplayRect = r;
        if (r.Contains(rect.GetPosition()))
        {
            if (rect.GetRight() > r.GetRight())
            {
                if (rect.GetWidth() <= r.GetWidth())
                    rect.SetX(r.GetX() + (r.GetWidth() - rect.GetWidth()));
                else
                {
                    rect.SetX(r.GetX());
                    rect.SetWidth(r.GetWidth());
                }
            }
            if (rect.GetBottom() > r.GetBottom())
            {
                if (rect.GetHeight() <= r.GetHeight())
                    rect.SetY(r.GetY() + (r.GetHeight() - rect.GetHeight()));
                else
                {
                    rect.SetY(r.GetY());
                    rect.SetHeight(r.GetHeight());
                }
            }

            wxASSERT(!(rect.GetWidth() < 100 || rect.GetHeight() < 100));

            return true;
        }
    }

    // No display contained the top-left position of the window,
    // so force it to be the top left of the primary display.
    if (primaryDisplayRect != wxRect(-1, -1, -1, -1))
    {
        rect.SetPosition(primaryDisplayRect.GetPosition());
        if (rect.GetRight() > primaryDisplayRect.GetRight())
            rect.SetRight(primaryDisplayRect.GetRight());
        if (rect.GetBottom() > primaryDisplayRect.GetBottom())
            rect.SetBottom(primaryDisplayRect.GetBottom());

        wxASSERT(!(rect.GetWidth() < 100 || rect.GetHeight() < 100));
    }
    return true;
}

// Restrict window position to an available display
bool UIUtilities::FixWindowPositionForAvailableDisplays(wxPoint& pt)
{
    if (pt == wxDefaultPosition)
        return true;

    wxRect primaryDisplayRect(-1, -1, -1, -1);
    size_t n = wxDisplay::GetCount();
    size_t i = 0;
    for (i = 0; i < n; i++)
    {
        wxDisplay display(i);
        wxRect r = display.GetClientArea();
        if (i == 0)
            primaryDisplayRect = r;
        if (r.Contains(pt))
        {
            return true;
        }
    }

    // No display contained the top-left position of the window,
    // so force it to be the top left of the primary display.
    if (primaryDisplayRect != wxRect(-1, -1, -1, -1))
    {
        pt = primaryDisplayRect.GetPosition();
    }
    return true;
}

// Restrict window position to an available display
bool UIUtilities::IsWhollyOnOneDisplay(const wxRect& rect)
{
    if (rect.GetPosition() == wxDefaultPosition || rect.GetSize() == wxDefaultSize)
        return true;

    wxRect primaryDisplayRect(-1, -1, -1, -1);
    size_t n = wxDisplay::GetCount();
    size_t i = 0;
    for (i = 0; i < n; i++)
    {
        wxDisplay display(i);
        wxRect r = display.GetClientArea();
        if (i == 0)
            primaryDisplayRect = r;
        if (r.Contains(rect.GetPosition()))
        {
            if ((rect.GetRight() > r.GetRight()) || (rect.GetBottom() > r.GetBottom()))
                return false;
            else
                return true;
        }
    }

    // No display contained the top-left position of the window,
    return false;
}

// Safer way to add data to try to avoid clipboard open error if the clipboard is busy
bool UIUtilities::AddData(wxClipboard* clipboard, wxDataObject* obj)
{
#ifdef __WXMSW__
    {
        const int maxLoops = 10;
        wxLogNull noError;
        int i;
        for (i = 0; i < maxLoops; i++)
        {
            bool success = clipboard->AddData(obj);
            if (success)
                return true;
            else if (i < (maxLoops - 1))
            {
                wxMilliSleep(10);
            }
        }
    }

    // If we got here, we did not successfully add the data.
    // Use wxGetTranslation since wxWidgets will translate it, but our tools may not
    // know this.
    wxLogError(wxGetTranslation(wxT("Failed to put data on the clipboard")));
    return false;
#else
    return clipboard->AddData(obj);
#endif
}

// Safer way to set data to try to avoid clipboard open error if the clipboard is busy
bool UIUtilities::SetData(wxClipboard* clipboard, wxDataObject* obj)
{
#ifdef __WXMSW__
    {
        const int maxLoops = 10;
        wxLogNull noError;
        int i;
        for (i = 0; i < maxLoops; i++)
        {
            bool success = clipboard->SetData(obj);
            if (success)
                return true;
            else if (i < (maxLoops - 1))
            {
                wxMilliSleep(10);
            }
        }
    }

    // If we got here, we did not successfully add the data.
    // Use wxGetTranslation since wxWidgets will translate it, but our tools may not
    // know this.
    wxLogError(wxGetTranslation(wxT("Failed to put data on the clipboard")));
    return false;
#else
    return clipboard->SetData(obj);
#endif
}

// Moves a menu to a position where it won't jump to the top of the screen
bool UIUtilities::EnsureMenuPositionValid(wxWindow* win, wxPoint& pos, int margin)
{
    // Only necessary on Mac
#ifdef __WXMAC__
    // The bottom of the main window is an indication of the menu boundary.
    wxWindow* topLevelWindow = wxGetTopLevelParent(win);
    if (topLevelWindow)
    {
        if (pos == wxDefaultPosition)
            pos = win->ScreenToClient(wxGetMousePosition());

        wxPoint screenBasedPos = win->ClientToScreen(pos);
        wxRect rect = topLevelWindow->GetRect();

        if ((screenBasedPos.y + margin) > rect.GetBottom())
        {
            wxPoint newScreenBasedPos = wxPoint(screenBasedPos.x, rect.GetBottom() - margin);
            pos = win->ScreenToClient(newScreenBasedPos);
        }
    }
#endif
    return true;
}

bool UIUtilities::EnsureMenuPositionValid(wxWindow* win, wxPoint& pos, wxMenu* menu)
{
    // Only necessary on Mac
#ifdef __WXMAC__
    int normalItemSize = 20;
    int separatorSize = 8;
    int sizeEstimate = 0;
    size_t i;
    for (i = 0; i < menu->GetMenuItemCount(); i++)
    {
        if (menu->GetMenuItems().Item(i)->GetData()->IsSeparator())
            sizeEstimate += separatorSize;
        else
            sizeEstimate += normalItemSize;
    }
    return UIUtilities::EnsureMenuPositionValid(win, pos, sizeEstimate);
#endif
    return true;
}

// Sets the window variant according to a system option, if present.
// If not present, uses wxWINDOW_VARIANT_SMALL on Mac
bool UIUtilities::SetStandardWindowVariant(wxWindow* win)
{
#if defined(__WXMAC__)
    if (wxSystemOptions::HasOption(wxT("WindowVariant")))
        win->SetWindowVariant((wxWindowVariant) wxSystemOptions::GetOptionInt(wxT("WindowVariant")));
    else
        win->SetWindowVariant(wxWINDOW_VARIANT_SMALL);        
#endif
    return true;
}

// Does the system use Wayland? If so, we need to work around some bugs.
bool UIUtilities::DisplayUsesWayland()
{
#ifdef __WXGTK__
    static int cacheUsesWayland = -1;
    if (cacheUsesWayland == -1)
    {
        cacheUsesWayland = 0;

        wxChar* envStr = wxGetenv(wxT("XDG_SESSION_TYPE"));
        if (envStr)
        {
            wxString env(envStr);
            env.MakeLower();
            if (env.Find(wxT("wayland")) != wxNOT_FOUND)
                cacheUsesWayland = 1;
        }
    }
    return (cacheUsesWayland == 1);
#endif
    return false;
}

/// wxWidgets version-independent functions that use GetScaledWidth/GetScaledHeight
/// on 3+.
int wxBitmapGetScaledWidth(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,0,0)
    return bitmap.GetScaledWidth();
#else
    return bitmap.GetWidth();
#endif
}

int wxBitmapGetScaledHeight(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,0,0)
    return bitmap.GetScaledHeight();
#else
    return bitmap.GetHeight();
#endif
}

wxSize wxBitmapGetScaledSize(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,0,0)
    return wxSize(bitmap.GetScaledWidth(), bitmap.GetScaledHeight());
#else
    return wxSize(bitmap.GetWidth(), bitmap.GetHeight());
#endif
}

// Find the text of the list control item at the given column
wxString ListCtrlUtilities::GetItemTextColumn(wxListCtrl& listCtrl, long item, int col)
{
    wxListItem listItem;
    listItem.m_mask = wxLIST_MASK_TEXT;
    listItem.m_itemId = item;
    listItem.m_col = col;

    if (listCtrl.GetItem(listItem))
        return listItem.m_text;
    else
        return wxEmptyString;
}

// Select the given item
void ListCtrlUtilities::SelectItem(wxListCtrl& listCtrl, long sel, bool deselectOthers)
{
    long n = listCtrl.GetItemCount();
    long i;
    if (deselectOthers)
    {
        for (i = 0; i < n; i++)
        {
            if (listCtrl.GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)
            {
                listCtrl.SetItemState(i, 0, wxLIST_STATE_SELECTED);
            }
        }
    }
    listCtrl.SetItemState(sel, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
}

// Find the selection
long ListCtrlUtilities::GetSelection(wxListCtrl& listCtrl)
{
    long n = listCtrl.GetItemCount();
    long i;
    for (i = 0; i < n; i++)
    {
        if (listCtrl.GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)
        {
            return i;
        }
    }
    return -1;
}

// Find which column the cursor is on
int ListCtrlUtilities::FindColumn(wxListCtrl& listCtrl, int noCols, int x)
{
    int col = 0;
    
    // Find which column we're on
    int width = 0;
    int i;
    for (i = 0; i < noCols; i++)
    {
        width += listCtrl.GetColumnWidth(i);
        if (x <= width)
        {
            col = i;
            break;
        }
    }
    return col;
}

// Wildcard helper

bool wxWildcardHelper::AddWildcard(const wxString& text, const wxString& wildcards, int flags)
{
    m_descriptions.Add(text);
    m_wildcards.Add(wildcards);
    m_itemFlags.Add(flags);

    return true;
}

wxString wxWildcardHelper::GetWildcards(const wxString& overallText, int overallFlags)
{
    wxString wildcards;
    wxString overall;

    if (!overallText.IsEmpty())
    {
        overall = overallText;
        wxString allWildcards;
        int i;
        for (i = 0; i < GetCount(); i++)
        {
            if (!allWildcards.IsEmpty())
                allWildcards += wxT(";");
            allWildcards += m_wildcards[i];
        }
        if ((overallFlags & OVERALL_WILDCARD_TEXT_ONLY) == 0)
        {
            overall += wxT(" (");
            overall += allWildcards;
            overall += wxT(")");
        }
        overall += wxT("|");
        overall += allWildcards;
    }

    int i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!wildcards.IsEmpty())
            wildcards += wxT("|");
        wildcards += m_descriptions[i];
        if ((m_itemFlags[i] & TEXT_ONLY) == 0)
        {
            wildcards += wxT(" (");
            wildcards += m_wildcards[i];
            wildcards += wxT(")");
        }
        wildcards += wxT("|");
        wildcards += m_wildcards[i];
    }

    if (!overall.IsEmpty())
    {
        if (overallFlags & OVERALL_WILDCARD_AT_START)
            wildcards = overall + wxT("|") + wildcards;
        else
            wildcards = wildcards + wxT("|") + overall;
    }

    return wildcards;
}

// Is this extension allowed?
bool wxWildcardHelper::IsExtensionValid(const wxString& ext) const
{
    wxString filename = wxT("dummy.") + ext.Lower();
    size_t i;
    for (i = 0; i < m_wildcards.GetCount(); i++)
    {
        wxArrayString wildcards = DataUtilities::StringToArray(m_wildcards[i], wxT(";"));
        size_t j;
        for (j = 0; j < wildcards.GetCount(); j++)
        {
            wxString pattern = wildcards[j].Lower();
            if (pattern != wxT("*.*") && pattern != wxT("*"))
            {
                if (filename.Matches(pattern))
                    return true;
            }
        }
    }
    return false;
}

// Get filter given name and array of extensions
wxString wxWildcardHelper::MakeFilter(const wxString& name, const wxArrayString& extensions)
{
    wxString f;
    size_t i;
    for (i = 0; i < extensions.GetCount(); i++)
    {
        if (i > 0)
            f << wxT(";");
        f << wxT("*.") << extensions[i];
    }
    wxString filter;
    filter << name << wxT(" (") << f << wxT(")|") << f;
    return filter;
}

int OSUtilities::m_majorVersion = -1;
int OSUtilities::m_minorVersion = -1;
wxOperatingSystemId OSUtilities::m_osId;

// Similar to wxGetOsVersion, but corrects the Mac implementation and
// caches the result for speed.
wxOperatingSystemId OSUtilities::GetOsVersion(int* majorVersion, int* minorVersion)
{
    if (m_majorVersion == -1)
    {
#if defined(__WXMAC__) || defined(__WXOSX__)
        SInt32 maj, min;
        Gestalt(gestaltSystemVersionMajor, &maj);
        Gestalt(gestaltSystemVersionMinor, &min);

        m_majorVersion = maj;
        m_minorVersion = min;
        m_osId = wxOS_MAC_OSX_DARWIN;
#else
        m_osId = wxGetOsVersion(& m_majorVersion, & m_minorVersion);
#endif
    }

    if (majorVersion)
        (*majorVersion) = m_majorVersion;
    if (minorVersion)
        (*minorVersion) = m_minorVersion;
    return m_osId;
}

// Returns a string describing the architecture
wxString OSUtilities::GetArchitecture()
{
#if (defined(__arm64__) && defined(__APPLE__)) || defined(__aarch64__)
    return wxString(wxT("ARM 64-bit"));
#elif defined(__arm__)
    return wxString(wxT("ARM 32-bit"));
#elif defined(__WIN64__) || defined(__LP64__) || (SIZEOF_VOID_P == 8)
    return wxString(wxT("Intel 64-bit"));
#elif defined(__WXMAC__) && !wxCHECK_VERSION(3,0,0) && !__BIG_ENDIAN__
    return wxString(wxT("PowerPC 32-bit"));
#else
    return wxString(wxT("Intel 32-bit"));
#endif
}

// Are we running under Wine?
bool OSUtilities::IsRunningOnWine()
{
#ifdef __WXMSW__
    wxRegKey wineKey(wxRegKey::HKLM, wxString(wxT("Software\\Wine")));
    return wineKey.Exists();
#else
    return false;
#endif
}

// Are we running under Wine or other Unix-like OS?
bool OSUtilities::IsRunningOnWineOrUnix()
{
#if (defined(__WXGTK__) || defined(__WXMAC__))
    return true;
#endif

#ifdef __WXMSW__
    return IsRunningOnWine();
#else
    return false;
#endif
}

#if wxUSE_HTML
IMPLEMENT_DYNAMIC_CLASS(wxHtmlFilterEncrypted, wxHtmlFilter)

bool wxHtmlFilterEncrypted::CanRead(const wxFSFile& file) const
{
    // Use the extension.
    wxString location = file.GetLocation();

    wxString path, name, ext;
    wxFileName::SplitPath(location, & path, & name, & ext);
    if (ext.Lower() == wxT("hte"))
        return true;
    else
        return false;
}

// utility function: read a wxString from a wxInputStream
static void Private_ReadString(wxString& str, wxInputStream* s)
{
    size_t streamSize = s->GetSize();

    if(streamSize == ~(size_t)0)
    {
        const size_t bufSize = 4095;
        char buffer[bufSize+1];
        size_t lastRead;

        do
        {
            s->Read(buffer, bufSize);
            lastRead = s->LastRead();
            buffer[lastRead] = 0;
            str.Append(wxString::FromAscii(buffer));
        }
        while(lastRead == bufSize);
    }
    else
    {
        char* src = new char[streamSize+1];
        s->Read(src, streamSize);
        src[streamSize] = 0;
        str = wxString::FromAscii(src);
        delete [] src;
    }
}

wxString wxHtmlFilterEncrypted::ReadFile(const wxFSFile& file) const
{
    wxInputStream *s = file.GetStream();
    wxString doc;

    if (s == NULL)
    {
        wxLogError(_("Cannot open HTML document: %s"), file.GetLocation().c_str());
        return wxEmptyString;
    }
    Private_ReadString(doc, s);

    // Unscramble
    size_t len = doc.Length();
    size_t i = 0;
    while (i < len)
    {
        if ((i + 1) < len)
        {
            // Don't do the swap if newlines are involved
            wxChar ch1 = doc[i];
            if (ch1 == 10 || ch1 == 13)
            {
                i ++;
            }
            else
            {
                wxChar ch2 = doc[i+1];
                if (ch2 == 10 || ch2 == 13)
                {
                    // Don't do the swap if newlines are involved
                }
                else
                {
                    doc[i] = ch2;
                    doc[i+1] = ch1;
                }
                i += 2;
            }
        }
        else
            break;
    }

    // add meta tag if we obtained this through http:
    if (file.GetMimeType().Find(_T("; charset=")) == 0)
    {
        wxString s(_T("<meta http-equiv=\"Content-Type\" content=\""));
        s << file.GetMimeType() <<  _T("\">");
        return s+doc;
    }

    return doc;
}
#endif

// An event handler to redirect editing commands to another handler

BEGIN_EVENT_TABLE(wxEditRedirectionEvtHandler, wxEvtHandler)
    EVT_MENU(wxID_CUT, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_COPY, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_PASTE, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_CLEAR, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_SELECTALL, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_UNDO, wxEditRedirectionEvtHandler::OnCommand)
    EVT_MENU(wxID_REDO, wxEditRedirectionEvtHandler::OnCommand)

    EVT_UPDATE_UI(wxID_CUT, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_COPY, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_PASTE, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_CLEAR, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_SELECTALL, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_UNDO, wxEditRedirectionEvtHandler::OnUpdate)
    EVT_UPDATE_UI(wxID_REDO, wxEditRedirectionEvtHandler::OnUpdate)
END_EVENT_TABLE()

void wxEditRedirectionEvtHandler::OnCommand(wxCommandEvent& event)
{
    if (m_evtHandler && m_evtHandler->ProcessEvent(event))
        return;

    event.Skip();
}

void wxEditRedirectionEvtHandler::OnUpdate(wxUpdateUIEvent& event)
{
    if (m_evtHandler && m_evtHandler->ProcessEvent(event))
        return;

    event.Skip();
}

ColourTable::ColourDesc ColourTable::sm_colourTable[] =
    {
        {wxT("AQUAMARINE"),112, 219, 147},
        {wxT("BLACK"),0, 0, 0},
        {wxT("BLUE"), 0, 0, 255},
        {wxT("BLUE VIOLET"), 159, 95, 159},
        {wxT("BROWN"), 165, 42, 42},
        {wxT("CADET BLUE"), 95, 159, 159},
        {wxT("CORAL"), 255, 127, 0},
        {wxT("CORNFLOWER BLUE"), 66, 66, 111},
        {wxT("CYAN"), 0, 255, 255},
        {wxT("DARK GREY"), 47, 47, 47},   // ?

        {wxT("DARK GREEN"), 47, 79, 47},
        {wxT("DARK OLIVE GREEN"), 79, 79, 47},
        {wxT("DARK ORCHID"), 153, 50, 204},
        {wxT("DARK SLATE BLUE"), 107, 35, 142},
        {wxT("DARK SLATE GREY"), 47, 79, 79},
        {wxT("DARK TURQUOISE"), 112, 147, 219},
        {wxT("DIM GREY"), 84, 84, 84},
        {wxT("FIREBRICK"), 142, 35, 35},
        {wxT("FOREST GREEN"), 35, 142, 35},
        {wxT("GOLD"), 204, 127, 50},
        {wxT("GOLDENROD"), 219, 219, 112},
        {wxT("GREY"), 128, 128, 128},
        {wxT("GREEN"), 0, 255, 0},
        {wxT("GREEN YELLOW"), 147, 219, 112},
        {wxT("INDIAN RED"), 79, 47, 47},
        {wxT("KHAKI"), 159, 159, 95},
        {wxT("LIGHT BLUE"), 191, 216, 216},
        {wxT("LIGHT GREY"), 192, 192, 192},
        {wxT("LIGHT STEEL BLUE"), 143, 143, 188},
        {wxT("LIME GREEN"), 50, 204, 50},
        {wxT("LIGHT MAGENTA"), 255, 0, 255},
        {wxT("MAGENTA"), 255, 0, 255},
        {wxT("MAROON"), 142, 35, 107},
        {wxT("MEDIUM AQUAMARINE"), 50, 204, 153},
        {wxT("MEDIUM GREY"), 100, 100, 100},
        {wxT("MEDIUM BLUE"), 50, 50, 204},
        {wxT("MEDIUM FOREST GREEN"), 107, 142, 35},
        {wxT("MEDIUM GOLDENROD"), 234, 234, 173},
        {wxT("MEDIUM ORCHID"), 147, 112, 219},
        {wxT("MEDIUM SEA GREEN"), 66, 111, 66},
        {wxT("MEDIUM SLATE BLUE"), 127, 0, 255},
        {wxT("MEDIUM SPRING GREEN"), 127, 255, 0},
        {wxT("MEDIUM TURQUOISE"), 112, 219, 219},
        {wxT("MEDIUM VIOLET RED"), 219, 112, 147},
        {wxT("MIDNIGHT BLUE"), 47, 47, 79},
        {wxT("NAVY"), 35, 35, 142},
        {wxT("ORANGE"), 204, 50, 50},
        {wxT("ORANGE RED"), 255, 0, 127},
        {wxT("ORCHID"), 219, 112, 219},
        {wxT("PALE GREEN"), 143, 188, 143},
        {wxT("PINK"), 188, 143, 234},
        {wxT("PLUM"), 234, 173, 234},
        {wxT("PURPLE"), 176, 0, 255},
        {wxT("RED"), 255, 0, 0},
        {wxT("SALMON"), 111, 66, 66},
        {wxT("SEA GREEN"), 35, 142, 107},
        {wxT("SIENNA"), 142, 107, 35},
        {wxT("SKY BLUE"), 50, 153, 204},
        {wxT("SLATE BLUE"), 0, 127, 255},
        {wxT("SPRING GREEN"), 0, 255, 127},
        {wxT("STEEL BLUE"), 35, 107, 142},
        {wxT("TAN"), 219, 147, 112},
        {wxT("THISTLE"), 216, 191, 216},
        {wxT("TURQUOISE"), 173, 234, 234},
        {wxT("VIOLET"), 79, 47, 79},
        {wxT("VIOLET RED"), 204, 50, 153},
        {wxT("WHEAT"), 216, 216, 191},
        {wxT("WHITE"), 255, 255, 255},
        {wxT("YELLOW"), 255, 255, 0},
        {wxT("YELLOW GREEN"), 153, 204, 50},
    };

int ColourTable::GetCount()
{
    int sz = sizeof(sm_colourTable)/
        sizeof(ColourTable::ColourDesc);
    return sz;
}

const ColourTable::ColourDesc& ColourTable::GetColour(int i)
{
    return sm_colourTable[i];
}

#ifdef __WXMSW__

// ============================================================================
// implementation
// ============================================================================

IMPLEMENT_DYNAMIC_CLASS(wxGenericFindReplaceDialog, wxDialog)

BEGIN_EVENT_TABLE(wxGenericFindReplaceDialog, wxDialog)
    EVT_BUTTON(wxID_FIND, wxGenericFindReplaceDialog::OnFind)
    EVT_BUTTON(wxID_REPLACE, wxGenericFindReplaceDialog::OnReplace)
    EVT_BUTTON(wxID_REPLACE_ALL, wxGenericFindReplaceDialog::OnReplaceAll)
    EVT_BUTTON(wxID_CANCEL, wxGenericFindReplaceDialog::OnCancel)

    EVT_UPDATE_UI(wxID_FIND, wxGenericFindReplaceDialog::OnUpdateFindUI)
    EVT_UPDATE_UI(wxID_REPLACE, wxGenericFindReplaceDialog::OnUpdateFindUI)
    EVT_UPDATE_UI(wxID_REPLACE_ALL, wxGenericFindReplaceDialog::OnUpdateFindUI)

    EVT_CLOSE(wxGenericFindReplaceDialog::OnCloseWindow)
END_EVENT_TABLE()

// ----------------------------------------------------------------------------
// wxGenericFindReplaceDialog
// ----------------------------------------------------------------------------

void wxGenericFindReplaceDialog::Init()
{
    m_FindReplaceData = NULL;

    m_chkWord =
    m_chkCase = NULL;

    m_radioDir = NULL;

    m_textFind =
    m_textRepl = NULL;
}

bool wxGenericFindReplaceDialog::Create(wxWindow *parent,
                                        wxFindReplaceData *data,
                                        const wxString& title,
                                        int style)
{
    if ( !wxDialog::Create(parent, wxID_ANY, title,
                           wxDefaultPosition, wxDefaultSize,
                           wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER
                           | style) )
    {
        return false;
    }

    SetData(data);

    wxCHECK_MSG( m_FindReplaceData, false,
                 _T("can't create dialog without data") );

    bool isPda = (wxSystemSettings::GetScreenType() <= wxSYS_SCREEN_PDA);

#ifdef __WXMAC__
    SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif

    wxBoxSizer *leftsizer = new wxBoxSizer( wxVERTICAL );

    // 3 columns because there is a spacer in the middle
    wxFlexGridSizer *sizer2Col = new wxFlexGridSizer(3);
    sizer2Col->AddGrowableCol(2);

    sizer2Col->Add(new wxStaticText(this, wxID_ANY, _("Search for:"),
                                    wxDefaultPosition, wxSize(80, wxDefaultCoord)),
                                    0,
                                    wxALIGN_CENTRE_VERTICAL | wxALIGN_RIGHT);

    sizer2Col->Add(10, 0);

    m_textFind = new wxTextCtrl(this, wxID_ANY, m_FindReplaceData->GetFindString());
    sizer2Col->Add(m_textFind, 1, wxALIGN_CENTRE_VERTICAL | wxEXPAND);

    if ( style & wxFR_REPLACEDIALOG )
    {
        sizer2Col->Add(new wxStaticText(this, wxID_ANY, _("Replace with:"),
                                        wxDefaultPosition, wxSize(80, wxDefaultCoord)),
                                        0,
                                        wxALIGN_CENTRE_VERTICAL |
                                        wxALIGN_RIGHT | wxTOP, 5);

        sizer2Col->Add(isPda ? 2 : 10, 0);

        m_textRepl = new wxTextCtrl(this, wxID_ANY,
                                    m_FindReplaceData->GetReplaceString());
        sizer2Col->Add(m_textRepl, 1,
                       wxALIGN_CENTRE_VERTICAL | wxEXPAND | wxTOP, 5);
    }

    leftsizer->Add(sizer2Col, 0, wxEXPAND | wxALL, 5);

    wxBoxSizer *optsizer = new wxBoxSizer( isPda ? wxVERTICAL : wxHORIZONTAL );

    wxBoxSizer *chksizer = new wxBoxSizer( wxVERTICAL);

    m_chkWord = new wxCheckBox(this, wxID_ANY, _("Whole word"));
    chksizer->Add(m_chkWord, 0, wxALL, 3);

    m_chkCase = new wxCheckBox(this, wxID_ANY, _("Match case"));
    chksizer->Add(m_chkCase, 0, wxALL, 3);

    optsizer->Add(chksizer, 0, wxALL, 10);

    static const wxString searchDirections[] = {_("Up"), _("Down")};
    int majorDimension = 0;
    int rbStyle ;
    if (isPda)
        rbStyle = wxRA_SPECIFY_ROWS;
    else
        rbStyle = wxRA_SPECIFY_COLS;

    m_radioDir = new wxRadioBox(this, wxID_ANY, _("Search direction"),
                                wxDefaultPosition, wxDefaultSize,
                                WXSIZEOF(searchDirections), searchDirections,
                                majorDimension, rbStyle);

    optsizer->Add(m_radioDir, 0, wxALL, isPda ? 5 : 10);

    leftsizer->Add(optsizer);

    wxBoxSizer *bttnsizer = new wxBoxSizer(wxVERTICAL);

    wxButton* btn = new wxButton(this, wxID_FIND);
    btn->SetDefault();
    bttnsizer->Add(btn, 0, wxALL, 3);

    bttnsizer->Add(new wxButton(this, wxID_CANCEL), 0, wxALL, 3);

    if ( style & wxFR_REPLACEDIALOG )
    {
        bttnsizer->Add(new wxButton(this, wxID_REPLACE, _("&Replace")),
                                    0, wxALL, 3);

        bttnsizer->Add(new wxButton(this, wxID_REPLACE_ALL, _("Replace &all")),
                                    0, wxALL, 3);
    }

    wxBoxSizer *topsizer = new wxBoxSizer( wxHORIZONTAL );

    topsizer->Add(leftsizer, 1, wxALL, isPda ? 0 : 5);
    topsizer->Add(bttnsizer, 0, wxALL, isPda ? 0 : 5);

    int flags = m_FindReplaceData->GetFlags();

    if ( flags & wxFR_MATCHCASE )
        m_chkCase->SetValue(true);

    if ( flags & wxFR_WHOLEWORD )
        m_chkWord->SetValue(true);

    m_radioDir->SetSelection( flags & wxFR_DOWN );

    if ( style & wxFR_NOMATCHCASE )
        m_chkCase->Enable(false);

    if ( style & wxFR_NOWHOLEWORD )
        m_chkWord->Enable(false);

    if ( style & wxFR_NOUPDOWN)
        m_radioDir->Enable(false);

    SetAutoLayout( true );
    SetSizer( topsizer );

    topsizer->SetSizeHints( this );
    topsizer->Fit( this );

    Centre( wxBOTH );

    m_textFind->SetFocus();

    return true;
}

// ----------------------------------------------------------------------------
// send the notification event
// ----------------------------------------------------------------------------

void wxGenericFindReplaceDialog::SendEvent(const wxEventType& evtType)
{
    wxFindDialogEvent event(evtType, GetId());
    event.SetEventObject(this);
    event.SetFindString(m_textFind->GetValue());
    if ( HasFlag(wxFR_REPLACEDIALOG) )
    {
        event.SetReplaceString(m_textRepl->GetValue());
    }

    int flags = 0;

    if ( m_chkCase->GetValue() )
        flags |= wxFR_MATCHCASE;

    if ( m_chkWord->GetValue() )
        flags |= wxFR_WHOLEWORD;

    if ( !m_radioDir || m_radioDir->GetSelection() == 1 )
    {
        flags |= wxFR_DOWN;
    }

    event.SetFlags(flags);

    wxFindReplaceDialogBase::Send(event);
}

// ----------------------------------------------------------------------------
// event handlers
// ----------------------------------------------------------------------------

void wxGenericFindReplaceDialog::OnFind(wxCommandEvent& WXUNUSED(event))
{
    SendEvent(wxEVT_COMMAND_FIND_NEXT);
}

void wxGenericFindReplaceDialog::OnReplace(wxCommandEvent& WXUNUSED(event))
{
    SendEvent(wxEVT_COMMAND_FIND_REPLACE);
}

void wxGenericFindReplaceDialog::OnReplaceAll(wxCommandEvent& WXUNUSED(event))
{
    SendEvent(wxEVT_COMMAND_FIND_REPLACE_ALL);
}

void wxGenericFindReplaceDialog::OnCancel(wxCommandEvent& WXUNUSED(event))
{
    SendEvent(wxEVT_COMMAND_FIND_CLOSE);

    Show(false);
}

void wxGenericFindReplaceDialog::OnUpdateFindUI(wxUpdateUIEvent &event)
{
    // we can't search for empty strings
    event.Enable( !m_textFind->GetValue().empty() );
}

void wxGenericFindReplaceDialog::OnCloseWindow(wxCloseEvent &)
{
    SendEvent(wxEVT_COMMAND_FIND_CLOSE);
}

#endif
    // __WXMSW__

void wxOptionalDialogSettings::Init()
{
    m_config = NULL;
    m_configGroup = wxT("General");
}

/// Returns the status using the config object
bool wxOptionalDialogSettings::GetOption(const wxString& name) const
{
    wxASSERT(m_config != NULL);

    if (m_config)
    {
        int idx = FindOption(name);
        wxUnusedVar(idx);
        wxASSERT_MSG(idx != wxNOT_FOUND, wxString::Format(wxT("%s not initialised"), name.c_str()));
        bool b = true;
        m_config->Read(m_configGroup + wxT("/") + name, & b);
        return b;        
    }
    else
        return true;
}

/// Set the status for this dialog
void wxOptionalDialogSettings::SetOption(const wxString& name, bool value)
{
    wxASSERT(m_config != NULL);
    if (m_config)
    {
        int idx = FindOption(name);
        wxUnusedVar(idx);
        wxASSERT_MSG(idx != wxNOT_FOUND, wxString::Format(wxT("%s not initialised"), name.c_str()));

        m_config->Write(m_configGroup + wxT("/") + name, value);
    }
}

/// Finds the index for the item
int wxOptionalDialogSettings::FindOption(const wxString& name) const
{
    return m_optionNames.Index(name);
}

/// Restore all status values to true
void wxOptionalDialogSettings::Reset(bool value)
{
    wxASSERT(m_config != NULL);

    if (m_config)
    {
        size_t i;
        for (i = 0; i < m_optionNames.GetCount(); i++)
        {
            wxString name = m_optionNames[i];
            m_config->Write(m_configGroup + wxT("/") + name, value);
        }
    }
}

void wxMetaFileUtils::Init()
{
}

// Draw the metafile into a bitmap on Windows
bool wxMetaFileUtils::CreateBitmapFromMetafile(const wxString& filename, wxBitmap& bitmap, int vectorScaleFactor)
{
#ifdef __WXMSW__
    if (wxFileExists(filename))
    {
        wxLogNull log;
        wxEnhMetaFile* enhMetafile = new wxEnhMetaFile(filename);
        wxRect rect;
        if (!enhMetafile->IsOk())
        {
            delete enhMetafile;
            enhMetafile = NULL;

            wxString metafilename;
            int twipsPerInch = 1440;
            if (CopyPlaceableToMetafile(filename, rect, twipsPerInch, metafilename))
            {
                HMETAFILE mf = ::GetMetaFile(metafilename);

                int widthInTenthsMM = (int) ((rect.GetWidth() * (1440.0 / twipsPerInch)) * (254.1/1440.0)) + 0.5;
                int heightInTenthsMM = (int) ((rect.GetHeight() * (1440.0 / twipsPerInch)) * (254.1/1440.0)) + 0.5;

                // There are ppi pixels in 254.1 "1/10 mm"
                int ppi = 72;

                int widthInPixels = (int) ((widthInTenthsMM * (double(ppi)/254.1)) + 0.5);
                int heightInPixels = (int) ((heightInTenthsMM * (double(ppi)/254.1)) + 0.5);

                if (vectorScaleFactor != 100)
                {
                    widthInPixels = (int) ((double(widthInPixels) * (double(vectorScaleFactor)/100.0)) + 0.5);
                    heightInPixels = (int) ((double(heightInPixels) * (double(vectorScaleFactor)/100.0)) + 0.5);
                }

                bitmap.Create(widthInPixels, heightInPixels);

                bool success = false;

                if (bitmap.IsOk())
                {
                    wxMemoryDC dc;
                    dc.SelectObject(bitmap);
                    dc.SetBackground(*wxWHITE_BRUSH);
                    dc.Clear();

                    {
                        ::SetMapMode((HDC) dc.GetHDC(), MM_ANISOTROPIC);
                        ::SetWindowOrgEx((HDC) dc.GetHDC(), 0, 0, NULL);
                        ::SetViewportOrgEx((HDC) dc.GetHDC(), 0, 0, NULL);
                        ::SetWindowExtEx((HDC) dc.GetHDC(), rect.GetWidth(), rect.GetHeight(), NULL);
                        ::SetViewportExtEx((HDC) dc.GetHDC(), widthInPixels, heightInPixels, NULL);
                        success = (::PlayMetaFile((HDC) dc.GetHDC(), mf) != 0);
                    }
                }

                ::DeleteMetaFile(mf);
                wxRemoveFile(metafilename);

                if (success)
                {
                    return true;
                }
            }
        }
        else if (enhMetafile && enhMetafile->IsOk())
        {
            //wxSize sz = enhMetafile->GetSize();
            wxSize sz = EnhMetaFileGetSize(*enhMetafile);

            if (sz.x != 0 && sz.y != 0)
            {
                if (vectorScaleFactor != 100)
                {
                    sz.x = (int) ((double(sz.x) * (double(vectorScaleFactor)/100.0)) + 0.5);
                    sz.y = (int) ((double(sz.y) * (double(vectorScaleFactor)/100.0)) + 0.5);
                }
                wxRect rect(0, 0, sz.x, sz.y);

                bitmap.Create(sz.x, sz.y);
                wxMemoryDC dc;
                dc.SelectObject(bitmap);
                dc.SetBackground(*wxWHITE_BRUSH);
                dc.Clear();

                if (enhMetafile->Play(& dc, & rect))
                {
                    dc.SelectObject(wxNullBitmap);

                    if (bitmap.IsOk())
                    {
                        delete enhMetafile;
                        return true;
                    }
                }
            }
        }
        delete enhMetafile;
    }
#endif
    return false;
}

// Paste the enhanced metafile on the clipboard to a bitmap
bool wxMetaFileUtils::PasteToBitmap(wxBitmap& bitmap, int vectorScaleFactor)
{
#ifdef __WXMSW__
    bool enhMetafileAvailable = false;
    HENHMETAFILE hMetaFile = 0;
    wxOpenClipboard();
    if (wxIsClipboardFormatAvailable(wxDF_ENHMETAFILE))
    {
        hMetaFile = (HENHMETAFILE) ::GetClipboardData(wxDF_ENHMETAFILE);
    }
    wxCloseClipboard();

    if (hMetaFile)
    {
        wxString tempFilename = FileUtilities::GetTempDirectory() + wxFILE_SEP_PATH + wxT("temp.wmf");
        HENHMETAFILE hMetaFile2 = ::CopyEnhMetaFile(hMetaFile, tempFilename);
        if (hMetaFile2)
        {
            DeleteEnhMetaFile(hMetaFile2);

            // Try to read WMF
            bool success = CreateBitmapFromMetafile(tempFilename, bitmap, vectorScaleFactor) && bitmap.IsOk();
            wxRemoveFile(tempFilename);
            return success;
        }
    }
#endif
    return false;
}

// 16-bit unsigned integer
static unsigned int getshort(FILE *fp)
{
  int c, c1;
  c = getc(fp);  c1 = getc(fp);
  unsigned int res = ((unsigned int) c) + (((unsigned int) c1) << 8);
  return res;
}

// 16-bit signed integer
static int getsignedshort(FILE *fp)
{
  int c, c1;
  c = getc(fp);  c1 = getc(fp);
#if 0
   // this is not used value, no need to execute it
  int testRes = ((unsigned int) c) + (((unsigned int) c1) << 8);
#endif
  unsigned long res1 = ((unsigned int) c) + (((unsigned int) c1) << 8);
  int res;
  if (res1 > 32767)
    res = (int)(res1 - 65536);
  else
    res = (int)(res1);
  return res;
}

// 32-bit integer
static long getint(FILE *fp)
{
  int c, c1, c2, c3;
  c = getc(fp);  c1 = getc(fp);  c2 = getc(fp);  c3 = getc(fp);
  long res = (long)((long) c) +
         (((long) c1) << 8) +
         (((long) c2) << 16) +
         (((long) c3) << 24);
  return res;
}

/* Placeable metafile header
struct mfPLACEABLEHEADER {
    DWORD  key;         // 32-bit
    HANDLE hmf;         // 16-bit
    RECT   bbox;        // 4x16 bit
    WORD   inch;        // 16-bit
    DWORD  reserved;    // 32-bit
    WORD   checksum;    // 16-bit
};
*/

// See: http://msdn.microsoft.com/en-us/library/windows/desktop/ms534075%28v=vs.85%29.aspx

bool wxMetaFileUtils::CopyPlaceableToMetafile(const wxString& placeableFilename, wxRect& rect, int& twipsPerInch, wxString& metafilename)
{
    FILE *handle = wxFopen(placeableFilename.c_str(), wxT("rb"));
    if (!handle) return false;

    // Read placeable metafile header, if any
    long key = getint(handle);

    if (key == (long) 0x9AC6CDD7)
    {
        /* long hmf = */ getshort(handle);
        int iLeft, iTop, iRight, iBottom;

        // The bounding rect is in twips
        iLeft = getsignedshort(handle);
        iTop = getsignedshort(handle);
        iRight = getsignedshort(handle);
        iBottom = getsignedshort(handle);

        rect.x = iLeft;
        rect.y = iTop;
        rect.SetRight(iRight);
        rect.SetBottom(iBottom);

        // Number of twips per inch used to represent the image
        // Usually 1440 twips per inch.
        // 720 means 'twice its normal size'
        twipsPerInch = getshort(handle);

        /* long reserved = */ getint(handle);
        /* int checksum = */ getshort(handle);
        /*
        double widthInUnits = (double)right - left;
        double heightInUnits = (double)bottom - top;
        *width = (int)((widthInUnits*1440.0)/inch);
        *height = (int)((heightInUnits*1440.0)/inch);
        */

        metafilename = placeableFilename + wxT(".mf");
        if (wxFileExists(metafilename))
            wxRemoveFile(metafilename);
        FILE* handle2 = wxFopen(metafilename.c_str(), wxT("wb"));
        if (handle2)
        {
            while (!feof(handle))
            {
                putc(getc(handle), handle2);
            }
            fclose(handle);
            fclose(handle2);

            return true;
        }
        else
        {
            fclose(handle);
            return false;
        }
    }
    else
        return false;
}

// Slightly better result than the usual GetSize
#ifdef __WXMSW__
static void wxHIMETRICToPixel(LONG *x, LONG *y)
{
    *x = (*x) * 96 / 2540;
    *y = (*y) * 96 / 2540;
}

// This function is more accurate and consistent than the wxWidgets one
wxSize wxMetaFileUtils::EnhMetaFileGetSize(wxEnhMetaFile& mf)
{
    wxSize size = wxDefaultSize;

    if ( mf.Ok() )
    {
        ENHMETAHEADER hdr;
        if ( !::GetEnhMetaFileHeader(((HENHMETAFILE)mf.GetHENHMETAFILE()), sizeof(hdr), &hdr) )
        {
            wxLogLastError(_T("GetEnhMetaFileHeader"));
        }
        else
        {
            // the width and height are in HIMETRIC (0.01mm) units, transform
            // them to pixels
            LONG w = hdr.rclFrame.right,
                 h = hdr.rclFrame.bottom;

            wxHIMETRICToPixel(&w, &h);

            size.x = w;
            size.y = h;
        }
    }
    return size;
}

// Convert EMF to a WMF file
bool wxMetaFileUtils::ConvertEnhMetaFileToWMF(const wxString& enhFilename, const wxString& wmfFilename)
{
    wxEnhMetaFile enhMetafile(enhFilename);
    if (enhMetafile.IsOk())
    {
        // TODO
        return false;
    }
    else
        return false;
}

#endif

// Convert metafile to SVG
bool wxMetaFileUtils::ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename, const wxString& wmfToSVGConverter, wxString& log)
{
    if (!wmfToSVGConverter.IsEmpty())
    {
        svgFilename = FileUtilities::GetTempDirectory();
        svgFilename += wxFILE_SEP_PATH;
        svgFilename += wxT("_tmp_");
        svgFilename += wxFileNameFromPath(wmfFilename);
        FileUtilities::StripExtension(svgFilename);
        svgFilename += wxT(".svg");
        if (wxFileExists(svgFilename))
            wxRemoveFile(svgFilename);

        wxString cmd = wmfToSVGConverter;
        cmd << wxT(" \"") << wmfFilename << wxT("\" \"") << svgFilename << wxT("\"");

        wxArrayString lines;

        wxString errorStr;

        if (UIUtilities::ExecuteCommand(cmd, errorStr, log, & lines))
        {
            if (!log.IsEmpty())
            {
                log.Replace(wxT("\n\n\n"), wxT("\n"));
                log.Replace(wxT("\n\n"), wxT("\n"));
            }
            if (wxFileExists(svgFilename))
                return true;
        }
        else
        {
            wxString msg;
            msg << _("There was a problem executing");
            msg << wxT(" ");
            msg << cmd;
            msg << wxT(". ");
            msg << _("Please check your WMF2SVG and Java settings.");
            log = msg;
        }
    }

    svgFilename = wxEmptyString;

    return false;
}

#if wxCHECK_VERSION(2,9,0)

/*
 * wxEffects: various 3D effects
 */

IMPLEMENT_CLASS(wxEffects, wxObject)

// Assume system colours
wxEffects::wxEffects()
{
    m_highlightColour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DHILIGHT) ;
    m_lightShadow = wxSystemSettings::GetColour(wxSYS_COLOUR_3DLIGHT) ;
    m_faceColour = wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE) ;
    m_mediumShadow = wxSystemSettings::GetColour(wxSYS_COLOUR_3DSHADOW) ;
    m_darkShadow = wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW) ;
}

// Going from lightest to darkest
wxEffects::wxEffects(const wxColour& highlightColour, const wxColour& lightShadow,
                const wxColour& faceColour, const wxColour& mediumShadow, const wxColour& darkShadow)
{
    m_highlightColour = highlightColour;
    m_lightShadow = lightShadow;
    m_faceColour = faceColour;
    m_mediumShadow = mediumShadow;
    m_darkShadow = darkShadow;
}

// Draw a sunken edge
void wxEffects::DrawSunkenEdge(wxDC& dc, const wxRect& rect, int WXUNUSED(borderSize))
{
    wxPen highlightPen(m_highlightColour, 1, wxPENSTYLE_SOLID);
    wxPen lightShadowPen(m_lightShadow, 1, wxPENSTYLE_SOLID);
    wxPen facePen(m_faceColour, 1, wxPENSTYLE_SOLID);
    wxPen mediumShadowPen(m_mediumShadow, 1, wxPENSTYLE_SOLID);
    wxPen darkShadowPen(m_darkShadow, 1, wxPENSTYLE_SOLID);

    //// LEFT AND TOP
    // Draw a medium shadow pen on left and top, followed by dark shadow line to
    // right and below of these lines

    dc.SetPen(mediumShadowPen);
    dc.DrawLine(rect.x, rect.y, rect.x+rect.width-1, rect.y); // Top
    dc.DrawLine(rect.x, rect.y, rect.x, rect.y+rect.height-1); // Left

    dc.SetPen(darkShadowPen);
    dc.DrawLine(rect.x+1, rect.y+1, rect.x+rect.width-2, rect.y+1); // Top
    dc.DrawLine(rect.x+1, rect.y+1, rect.x+1, rect.y+rect.height-1); // Left

    //// RIGHT AND BOTTOM

    dc.SetPen(highlightPen);
    dc.DrawLine(rect.x+rect.width-1, rect.y, rect.x+rect.width-1, rect.y+rect.height-1); // Right
    dc.DrawLine(rect.x, rect.y+rect.height-1, rect.x+rect.width, rect.y+rect.height-1); // Bottom

    dc.SetPen(lightShadowPen);
    dc.DrawLine(rect.x+rect.width-2, rect.y+1, rect.x+rect.width-2, rect.y+rect.height-2); // Right
    dc.DrawLine(rect.x+1, rect.y+rect.height-2, rect.x+rect.width-1, rect.y+rect.height-2); // Bottom

    dc.SetPen(wxNullPen);
}

bool wxEffects::TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap)
{
    int w = bitmap.GetWidth();
    int h = bitmap.GetHeight();

    wxMemoryDC dcMem;

#if wxUSE_PALETTE
    static bool hiColour = (wxDisplayDepth() >= 16) ;
    if (bitmap.GetPalette() && !hiColour)
    {
        dc.SetPalette(* bitmap.GetPalette());
        dcMem.SetPalette(* bitmap.GetPalette());
    }
#endif // wxUSE_PALETTE

    dcMem.SelectObjectAsSource(bitmap);

    int i, j;
    for (i = rect.x; i < rect.x + rect.width; i += w)
    {
        for (j = rect.y; j < rect.y + rect.height; j+= h)
            dc.Blit(i, j, bitmap.GetWidth(), bitmap.GetHeight(), & dcMem, 0, 0);
    }
    dcMem.SelectObject(wxNullBitmap);

#if wxUSE_PALETTE
    if (bitmap.GetPalette() && !hiColour)
    {
        dc.SetPalette(wxNullPalette);
        dcMem.SetPalette(wxNullPalette);
    }
#endif // wxUSE_PALETTE

    return true;
}

#endif
    // 2.9.0+

/*
 * Builds an HTML string suitable for setting as help text
 */

wxHelpTopic::wxHelpTopic(const wxString& title, int flags)
{
    m_topicTitle = title;
    m_flags = flags;
    m_textSize = -1;
}

// Returns the complete HTML string
wxString wxHelpTopic::GetHtml()
{
    wxString html;
    wxColour colour(255, 255, 225);
    wxColour fgColour(*wxBLACK);
    wxString textSize;
    if (m_textSize == 0)
        textSize = wxT("+0");
    else
        textSize = wxString::Format(wxT("%d"), m_textSize);
    html << wxT("<html><body");
    html << wxT(" bgcolor=\"") << colour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
    html << wxT(" text=\"") << fgColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"><font size=") << textSize << wxT(">\n");

    wxString title(m_topicTitle);
    DataUtilities::ConvertTextToHTML(title);

    if (!m_topicTitle.IsEmpty())
    {
        if (m_flags & wxHELP_TOPIC_FLAGS_CLOSE_BOX)
        {
            html << wxT("<table border=0 cellpadding=0 cellspacing=0 width=100%><tr><td><b>") << title << wxT("</b></td><td align=right><a href=\"cancel\"><b>X</b></a></td></tr></table><p>\n");
        }
        else
        {
            html << wxT("<b>") << title << wxT("</b><p>");
        }
    }

    html << m_topicBody << wxT("\n");

    if (m_linkTitles.GetCount() > 0)
    {
        html << wxT("<p><b>") << _("See also:") << wxT("</b><p>");
        size_t i;
        for (i = 0; i < m_linkTitles.GetCount(); i++)
        {
            html << wxT("<a href=\"") << m_linkTargets[i] << wxT("\">") << m_linkTitles[i] << wxT("</a>\n");
            if (i < (m_linkTitles.GetCount() - 1))
                html << wxT("<br>");
        }
    }

    html << wxT("</font></body></html>");

    return html;
}

// Sets text size
wxHelpTopic& wxHelpTopic::TextSize(int textSize)
{
    m_textSize = textSize;
    return *this;
}


// Adds a link to the manual
wxHelpTopic& wxHelpTopic::HelpLink(const wxString& linkTarget, const wxString& linkTitle)
{
    m_linkTargets.Add(wxT("help:") + linkTarget);

    if (!linkTitle.IsEmpty())
        m_linkTitles.Add(linkTitle);
    else
        m_linkTitles.Add(wxString(_("More on")) + wxT(" ") + linkTarget);

    return *this;
}

// Adds a link to the manual
wxHelpTopic& wxHelpTopic::HelpLink(int topicId, const wxString& linkTitle)
{
    m_linkTargets.Add(wxString::Format(wxT("helpid:%d"), topicId));

    if (!linkTitle.IsEmpty())
        m_linkTitles.Add(linkTitle);
    else
        m_linkTitles.Add(wxString(_("More on")) + wxT(" ") + m_topicTitle);

    return *this;
}

// wxFilterLog

wxFilterLog::wxFilterLog(const wxArrayString& patterns)
{
    m_logOld = wxLog::GetActiveTarget();
    m_patterns = patterns;
}

wxFilterLog::~wxFilterLog()
{
}

// Does this error match a pattern?
bool wxFilterLog::MatchError(const wxString& err) const
{
    size_t i;
    for (i = 0; i < m_patterns.GetCount(); i++)
    {
        if (err.Matches(m_patterns[i]))
            return true;
    }
    return false;
}

// Flush the old log
void wxFilterLog::Flush()
{
    if (m_logOld)
        m_logOld->Flush();
}

#if wxCHECK_VERSION(3,0,0)
void wxFilterLog::DoLogText(const wxString& msg)
#else
void wxFilterLog::DoLog(wxLogLevel level, const wxChar *msg, time_t t)
#endif
{
    // Allow the application to respond
    MessageTrigger(msg);

    // Filter out certain errors
    if (MatchError(msg))
        return;

    if ( m_logOld )
    {
#if wxCHECK_VERSION(3,0,0)
        ((wxFilterLog*) m_logOld)->DoLogText(msg);
#else
        // Cast required to access protected member
        ((wxFilterLog*) m_logOld)->DoLog(level, msg, t);
#endif
    }
}

#if wxCHECK_VERSION(3,0,0)
void wxFilterLog::DoLogRecord(wxLogLevel level,
                             const wxString& msg,
                             const wxLogRecordInfo& info)
{
    // Allow the application to respond
    MessageTrigger(msg);

    // Filter out certain errors
    if (MatchError(msg))
        return;

    if ( m_logOld )
    {
        ((wxFilterLog*) m_logOld)->DoLogRecord(level, msg, info);
    }
}
#endif

bool    HiDPI::sm_hiDPIModeWindows = false;
double  HiDPI::sm_scaleEmulation = 1.0;
int     HiDPI::sm_bitmapScaleMode = HiDPI::ScaleBitmapsNever;
int     HiDPI::sm_bitmapScaleThreshold = 25; // Percent difference between target and actual size before scaling happens
bool    HiDPI::sm_bitmapChooseSmaller = false;
bool    HiDPI::sm_hqArtwork = false;
bool    HiDPI::sm_useScaling = true;
int     HiDPI::sm_retinaBitmapMode = HiDPI::RetinaBitmapsAuto;
int     HiDPI::sm_standardDPI = 96;

#if defined(__WXMSW__) /* && wxCHECK_VERSION(3,1,0) */
bool HiDPI::SetProcessDPIAware()
{
#if wxUSE_DYNLIB_CLASS
    typedef BOOL (WINAPI *SetProcessDPIAware_t)(void);
    wxDynamicLibrary dllUser32(wxT("user32.dll"));
    SetProcessDPIAware_t pfnSetProcessDPIAware =
        (SetProcessDPIAware_t)dllUser32.RawGetSymbol(wxT("SetProcessDPIAware"));

    if ( pfnSetProcessDPIAware )
    {
        return pfnSetProcessDPIAware() == TRUE ? true : false;
    }
#endif // wxUSE_DYNLIB_CLASS
    return false;
}
#endif

void HiDPI::SetWindowsHiDPIMode(bool b)
{
    sm_hiDPIModeWindows = b;
    // Don't call this here because we need to call it earlier,
    // in Initialize. Hm, maybe still call it here.
#if defined(__WXMSW__) /* && wxCHECK_VERSION(3,1,0) */
    if (b)
        sm_hiDPIModeWindows = SetProcessDPIAware();
#endif
}

void HiDPI::SetHQArtwork(bool b)
{
    sm_hqArtwork = b;
}

#if wxCHECK_VERSION(3,1,0) && defined(__WXOSX_COCOA__)
// From include/wx/osx/core/private.h
extern WXDLLIMPEXP_CORE double wxOSXGetMainScreenContentScaleFactor();
#endif

// OSX content scale factor without window
double HiDPI::OSXGetContentScaleFactor()
{
#if defined(__WXOSX_COCOA__)
    return wxOSXGetMainScreenContentScaleFactor();
#else
    return 1.0;
#endif
}

double HiDPI::GetContentScaleFactor(const wxWindow* win)
{
    if (!UsingScaling())
        return 1.0;

#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
    if (GetRetinaBitmapMode() == RetinaBitmapsNever)
        return 1.0;
    else if (GetRetinaBitmapMode() == RetinaBitmapsAlways)
        return 2.0;
#endif

#if wxCHECK_VERSION(3,1,0)
    if (win)
        return sm_scaleEmulation * win->GetContentScaleFactor();
    else if (wxTheApp && wxTheApp->GetTopWindow())
        return sm_scaleEmulation * wxTheApp->GetTopWindow()->GetContentScaleFactor();
#if defined(__WXOSX_COCOA__)
    else
        return wxOSXGetMainScreenContentScaleFactor();
#else
    else
        return sm_scaleEmulation * double(wxScreenDC().GetPPI().y) / GetStandardDPI();
#endif
#else
    // Currently we don't support per-monitor DPI, so it's useless to construct
    // a DC associated with this window, just use the global value.
    //
    // We also use just the vertical component of the DPI because it's the one
    // that counts most and, in practice, it's equal to the horizontal one
    // anyhow.
    return sm_scaleEmulation * double(wxScreenDC().GetPPI().y) / GetStandardDPI();
#endif
}

// Returns the content scale factor for coordinates, not bitmaps. So this
// always returns 1.0 on Mac (although we could conceivably implement
// Windows-style scaling in a Carbon app).
double HiDPI::GetContentScaleFactorXY(const wxWindow* win)
{
#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
        return 1.0;
#endif

#if defined(__WXMSW__) || defined(__WXGTK__)
    return GetContentScaleFactor(win);
#else
    return 1.0;
#endif
}

// Returns the scale factor that can be used for bitmaps, may be > 1.0 on Mac
double HiDPI::GetBitmapScale(const wxWindow* win)
{
    if (!UsingScaling())
        return 1.0;

#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
    if (GetRetinaBitmapMode() == RetinaBitmapsNever)
        return 1.0;
    else if (GetRetinaBitmapMode() == RetinaBitmapsAlways)
        return 2.0;
#endif

    // TODO: check GTK+3
#if wxCHECK_VERSION(3,1,0) && (defined(__WXOSX_COCOA__) || defined(__WXGTK3__))
    if (win)
        return win->GetContentScaleFactor();
    else if (wxTheApp && wxTheApp->GetTopWindow())
        return wxTheApp->GetTopWindow()->GetContentScaleFactor();
#if defined(__WXOSX_COCOA__)
    return wxOSXGetMainScreenContentScaleFactor();
#endif
#endif
    return 1.0;
}

int HiDPI::Scale(int x, const wxWindow* win)
{
    return wxRound(GetContentScaleFactorXY(win)*x);
}

wxSize HiDPI::Scale(const wxSize& sz, const wxWindow* win)
{
    wxSize sz2(sz);
    if (sz2.x != -1)
        sz2.x = Scale(sz2.x, win);
    if (sz2.y != -1)
        sz2.y = Scale(sz2.y, win);

    return sz2;
}

// Scale an HTML dimension for wxHTML. This depends on DPI, custom scale factor,
// and wxWidgets version.
int HiDPI::ScaleHtmlDimension(int value, const wxWindow* win)
{
    int newValue = value;
#if !wxCHECK_VERSION(3,1,0)
    // In 3.1, a scaling value is already applied to the dimension.
    newValue = Scale(newValue, win);
#endif
#if wxCHECK_VERSION(3,1,0)
    // In 3.1, we only scaled automatically accord to DPI.
    // So apply the emulated scale too.
    if (Emulating())
        newValue = wxRound(double(newValue) * GetScaleEmulation());
#endif
    return newValue;
}

// Platform-independent code for getting scaled bitmap width and height.
// Only scaled on Mac.
int HiDPI::GetScaledBitmapWidth(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,1,0)
    return bitmap.GetScaledWidth();
#else
    return bitmap.GetWidth();
#endif
}

int HiDPI::GetScaledBitmapHeight(const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,1,0)
    return bitmap.GetScaledHeight();
#else
    return bitmap.GetHeight();
#endif
}

// Finds the widths of the nearest bitmaps with percentage difference from target
bool HiDPI::FindNearestWidths(const wxArrayInt& widths, int targetWidth, int& smaller, int& smallerDiff, int& larger, int& largerDiff)
{
    smaller = -1;
    smallerDiff = 0;
    larger = -1;
    largerDiff = 0;

    if (targetWidth == 0)
        return false;

    int smallerWidth = -1;
    int largerWidth = -1;

    // For now, ignore Mac bitmap scaling.

    size_t i;
    for (i = 0; i < widths.GetCount(); i++)
    {
        int w = widths[i];
        if (w <= targetWidth)
        {
            if ((smaller == -1) || ((targetWidth - w) < (targetWidth - smallerWidth)))
            {
                smallerWidth = w;
                smaller = smallerWidth;
                smallerDiff = wxRound(100.0*(targetWidth - smallerWidth)/double(targetWidth));
            }
        }

        if (w >= targetWidth)
        {
            if ((larger == -1) || ((w - targetWidth) < (largerWidth - targetWidth)))
            {
                largerWidth = w;
                larger = largerWidth;
                largerDiff = wxRound(100.0*(largerWidth - targetWidth)/double(targetWidth));
            }
        }
    }

    return largerWidth != -1 || smallerWidth != -1;
}

// Returns the nearest matching size. If the result is the same as the target width,
// either there was an exact match, or we need to scale, according to the current settings.
wxSize HiDPI::FindNearestSize(const wxSize& sz, const wxArrayInt& widths)
{
    if (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsAlways)
        return sz;

    int targetWidth = sz.x;

    int smaller, smallerDiff, larger, largerDiff;

    // Finds the indexes of the nearest bitmaps with percentage difference from target
    if (FindNearestWidths(widths, targetWidth, smaller, smallerDiff, larger, largerDiff))
    {
        if (smaller != -1 && larger != -1 && smallerDiff == largerDiff)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                if (HiDPI::GetBitmapChooseSmaller())
                    return wxSize(smaller, smaller);
                else
                    return wxSize(larger, larger);
            }
        }
        else if (smaller != -1 && larger != -1 && smallerDiff != largerDiff)
        {
            if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) &&
                HiDPI::GetBitmapChooseSmaller())
            {
                return wxSize(smaller, smaller);
            }
            else if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) &&
                !HiDPI::GetBitmapChooseSmaller())
            {
                return wxSize(larger, larger);
            }
            else if (smallerDiff < largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsAuto))
                {
                    return wxSize(smaller, smaller);
                }
            }
            else if (smallerDiff > largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsAuto))
                {
                    return wxSize(larger, larger);
                }
            }
        }
        else if (smaller != -1)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return wxSize(smaller, smaller);
            }
        }
        else if (larger != -1)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return wxSize(larger, larger);
            }
        }
    }

    return sz;
}

wxSize HiDPI::FindNearestStandardSize(const wxSize& sz)
{
    wxArrayInt widths;
    // The standard bitmap widths likely to be available
    widths.Add(16); widths.Add(24); widths.Add(32); widths.Add(48); widths.Add(64); widths.Add(128);
    return FindNearestSize(sz, widths);
}

// Convert image name such as image.png to image@2.png if the bitmap is scaled
wxString HiDPI::MakeScaledBitmapName(const wxString& name, const wxBitmap& bitmap)
{
#if wxCHECK_VERSION(3,0,0)
    if (bitmap.GetWidth() != bitmap.GetScaledWidth())
    {
        wxString ext = name.AfterFirst('.');
        wxString rest = name.BeforeFirst('.');
        wxString newName = rest + "@2x." + ext;
        return newName;
    }
#endif
    return name;
}

// Does this platform have scaled bitmap support?
bool HiDPI::HasScaledBitmapSupport()
{
#if defined(__WXOSX_COCOA__) || defined(__WXGTK3__)
    return true;
#else
    return false;
#endif
}

// Can this window benefit from the specified bitmap scale?
// Always false on Windows, may be true on GTK+3 or Mac depending on
// backing scale factor. Note this tests the 'optimal' scaling factor
// for a bitmap, though it may very well be that 2x bitmaps could be created
// even if the display is at 1x or less. But then the windowing system itself
// would need to scale the bitmaps, with less reliable results.
// Hence 'BenefitsFrom' wording.
bool HiDPI::BenefitsFromBitmapScaling(wxWindow* win, double scale)
{
    if (HasScaledBitmapSupport())
    {
        double currentScale = GetBitmapScale(win);
        if (currentScale <= 1.0)
            return false;
        else if (scale == 2.0 && currentScale > 1.9)
            return true;
        else if (scale > 2.0 && currentScale >= scale)
            return true;
        else
            return false;
    }
    else
        return false;
}

WX_DEFINE_OBJARRAY(wxBundleBitmapArray)
WX_DEFINE_OBJARRAY(wxBitmapPackItemArray)

wxBitmapPackItem::wxBitmapPackItem(const wxBitmap& bitmap)
{
    Init();
    m_type = Type_Bitmap;
    m_bitmap = bitmap;
    if (bitmap.IsOk())
#if wxCHECK_VERSION(3,1,0)
        m_size = wxSize(bitmap.GetScaledWidth(), bitmap.GetScaledHeight());
#else
        m_size = wxSize(bitmap.GetWidth(), bitmap.GetHeight());
#endif
}

void wxBitmapPackItem::Init()
{
    m_size = wxDefaultSize;
    m_type = Type_Unknown;
    m_bitmapData = NULL;
    m_bitmapDataSize = 0;
}

void wxBitmapPackItem::Copy(const wxBitmapPackItem& item)
{
    m_size = item.m_size;
    m_name = item.m_name;
    m_bitmap = item.m_bitmap;
    m_type = item.m_type;
    m_bitmapData = item.m_bitmapData;
    m_bitmapDataSize = item.m_bitmapDataSize;
}

void wxBitmapPack::Copy(const wxBitmapPack& bundle)
{
    m_bitmaps = bundle.m_bitmaps;
    m_name = bundle.m_name;
}

// Add by art/resource/file name and sizes
wxBitmapPack::wxBitmapPack(const wxString& name, int type, int w1, int w2, int w3, int w4, int w5, int w6)
{
    Add(name, type, w1, w2, w3, w4, w5, w6);
}

wxBitmapPack::wxBitmapPack(const wxString& bundleName, const wxString& name, int type, int w1, int w2, int w3, int w4, int w5, int w6)
{
    Add(bundleName, name, type, w1, w2, w3, w4, w5, w6);
}

void wxBitmapPack::Add(const wxString& name, int type, int w1, int w2, int w3, int w4, int w5, int w6)
{
    Add(name, name, type, w1, w2, w3, w4, w5, w6);
}

void wxBitmapPack::Add(const wxString& bundleName, const wxString& name, int type, int w1, int w2, int w3, int w4, int w5, int w6)
{
    m_name = bundleName;
    if (w1 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w1,w1)));
    if (w2 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w2,w2)));
    if (w3 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w3,w3)));
    if (w4 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w4,w4)));
    if (w5 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w5,w5)));
    if (w6 > 0)
        AddBitmap(wxBitmapPackItem(name, type, wxSize(w6,w6)));
}

wxBitmapPack::wxBitmapPack(const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2, const wxSize& sz3, const wxSize& sz4, const wxSize& sz5, const wxSize& sz6)
{
    Add(resourceName, type, sz1, sz2, sz3, sz4, sz5, sz6);
}

wxBitmapPack::wxBitmapPack(const wxString& bundleName, const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2, const wxSize& sz3, const wxSize& sz4, const wxSize& sz5, const wxSize& sz6)
{
    Add(bundleName, resourceName, type, sz1, sz2, sz3, sz4, sz5, sz6);
}

void wxBitmapPack::Add(const wxString& name, int type, const wxSize& sz1, const wxSize& sz2, const wxSize& sz3, const wxSize& sz4, const wxSize& sz5, const wxSize& sz6)
{
    Add(name, name, type, sz1, sz2, sz3, sz4, sz5, sz6);
}

void wxBitmapPack::Add(const wxString& bundleName, const wxString& name, int type, const wxSize& sz1, const wxSize& sz2, const wxSize& sz3, const wxSize& sz4, const wxSize& sz5, const wxSize& sz6)
{
    m_name = bundleName;
    if (sz1 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz1));
    if (sz2 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz2));
    if (sz3 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz3));
    if (sz4 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz4));
    if (sz5 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz5));
    if (sz6 != wxDefaultSize)
        AddBitmap(wxBitmapPackItem(name, type, sz6));
}

wxBitmap& wxBitmapPack::GetBitmap(size_t i)
{
    LoadIfNecessary(m_bitmaps[i]);
    return m_bitmaps[i].m_bitmap;
}

// Finds a bitmap at this size
int wxBitmapPack::FindBitmap(const wxSize& sz) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxBitmapPackItem& item = m_bitmaps[i];
        if (item.GetSize().x == sz.x)
            return (int) i;
    }
    return -1;
}

// Finds the largest bitmap
int wxBitmapPack::FindLargestBitmap() const
{
    int maxWidth = -1;
    int maxIdx = -1;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        int w = m_bitmaps[i].GetSize().x;
        if (w > maxWidth)
        {
            maxWidth = w;
            maxIdx = (int) i;
        }
    }

    return maxIdx;
}

// Gets the first bitmap, if any
wxBitmap* wxBitmapPack::GetFirstBitmap()
{
    if (m_bitmaps.GetCount() == 0)
        return NULL;
    else
    {
        LoadIfNecessary(m_bitmaps[0]);
        return & m_bitmaps[0].m_bitmap;
    }
}

// Loads the bitmap from art, resource or file if necessary
bool wxBitmapPack::LoadIfNecessary(wxBitmapPackItem& item)
{
    if (item.GetBitmap().IsOk())
        return true;

    if (item.GetType() == wxBitmapPackItem::Type_Art)
    {
        item.m_bitmap = wxArtProvider::GetBitmap(item.m_name, wxART_OTHER, item.GetSize());
        if (item.m_bitmap.IsOk())
        {
#if wxCHECK_VERSION(3,1,0)
            item.m_size = wxSize(item.m_bitmap.GetScaledWidth(), item.m_bitmap.GetScaledHeight());
#else
            item.m_size = wxSize(item.m_bitmap.GetWidth(), item.m_bitmap.GetHeight());
#endif
            return true;
        }
        else
            return false;
    }
    else if (item.GetType() == wxBitmapPackItem::Type_Data)
    {
        if (item.m_bitmapData != NULL && item.m_bitmapDataSize > 0)
        {
            wxMemoryInputStream is(item.m_bitmapData, item.m_bitmapDataSize);
            wxImage image(is, wxBITMAP_TYPE_PNG);
            if (image.IsOk())
                item.m_bitmap = wxBitmap(image);
            return item.m_bitmap.IsOk();
        }
    }
    else if (item.GetType() == wxBitmapPackItem::Type_Resource)
    {
        // TODO
    }
    else if (item.GetType() == wxBitmapPackItem::Type_File)
    {
        // TODO
    }
    return false;
}

// Gets the bitmap for the target size, scaled if window is present.
wxBitmap wxBitmapPack::GetBitmap(const wxSize& sizeInDIP)
{
    wxSize sz(sizeInDIP);
    wxBitmap bitmap = FindOrCreateBitmap(sz);
    wxASSERT(bitmap.IsOk());
    return bitmap;
}


// Gets the bitmap for the target size, scaled if window is present.
wxBitmap wxBitmapPack::GetBitmap(const wxSize& sizeInDIP, wxWindow* win)
{
    wxSize sz(sizeInDIP);
    sz = HiDPI::Scale(sz, win);
    wxBitmap bitmap = FindOrCreateBitmap(sz);
    //wxASSERT(bitmap.IsOk());
    return bitmap;
}

// Gets the icon for the target size, scaled if window is present.
wxIcon wxBitmapPack::GetIcon(const wxSize& sizeInDIP, wxWindow* win)
{
    wxBitmap bitmap(GetBitmap(sizeInDIP, win));
    if (bitmap.IsOk())
    {
        wxIcon icon;
        icon.CopyFromBitmap(bitmap);
        return icon;
    }
    else
        return wxIcon();
}

wxIcon wxBitmapPack::GetIcon(const wxSize& sizeInDIP)
{
    wxBitmap bitmap(GetBitmap(sizeInDIP));
    if (bitmap.IsOk())
    {
        wxIcon icon;
        icon.CopyFromBitmap(bitmap);
        return icon;
    }
    else
        return wxIcon();
}

// Finds or creates a bitmap at or near this size
wxBitmap wxBitmapPack::FindOrCreateBitmap(const wxSize& sz)
{
    int idx = FindOrCreateBitmapIndex(sz);
    if (idx == -1)
        return wxBitmap();
    else
        return GetBitmap(idx);
}

// Finds or creates a bitmap at or near this size
int wxBitmapPack::FindOrCreateBitmapIndex(const wxSize& sz)
{
    int idx = -1;

    if (idx == -1)
        idx = FindBitmap(sz);

#if wxCHECK_VERSION(3,1,0)
    // If we have a bitmap which is double the size, add it as a scaled (double-size) image
    // and use in preference to the original.
    if (HiDPI::GetBitmapScale(NULL) > 1.0)
    {
        int scaledIdx = FindBitmap(wxSize(sz.x*2, sz.y*2));

        // If we already have the scaled bitmap, don't need to do anything
        if (idx != -1 && m_bitmaps[idx].GetBitmap().IsOk() &&
                          // scale factor found in m_bitmaps[idx]
                          (m_bitmaps[idx].m_bitmap.GetScaledWidth() != m_bitmaps[idx].m_bitmap.GetWidth()))
        {
            // Don't do anything; we have the scaled bitmap.
        }
        else if (scaledIdx != -1)
        {
            LoadIfNecessary(m_bitmaps[scaledIdx]);

            if (m_bitmaps[scaledIdx].m_bitmap.IsOk())
            {
                // Need to add ctor to wxWidgets taking wxBitmap, scale factor to avoid this
                // conversion. OTOH, we need to create a wxImage anyway if we have to shrink the bitmap.
                wxImage image(m_bitmaps[scaledIdx].m_bitmap.ConvertToImage());

                if (m_bitmaps[scaledIdx].m_bitmap.GetScaledWidth() != m_bitmaps[scaledIdx].m_bitmap.GetWidth())
                {
                    // Use wxImage::InitAlpha to convert a mask to an alpha channel. This can then
                    // be scaled.
                    if (image.HasMask())
                        image.InitAlpha();

                    // We have a scaled bitmap as the bitmap to use as our 2x image.
                    // So we need to shrink it down to be 2x of sz.
                    image.Rescale(2*sz.x, 2*sz.y, wxIMAGE_QUALITY_HIGH);
                }

                wxBitmap newBitmap(image, -1, 2.0);
                if (idx != -1)
                {
                    // Replace the original with the double-size image.
                    m_bitmaps[idx].SetBitmap(newBitmap);
                    return idx;
                }
                else
                {
                    AddBitmap(newBitmap);
                    return (int) (m_bitmaps.GetCount()-1);
                }
            }
        }
    }
#endif

    if (idx != -1)
        LoadIfNecessary(m_bitmaps[idx]);

    if (idx != -1)
        return idx;

    // For now, only look at the width.
    // Find the nearest bitmap taking into account HiDPI functions GetBitmapScaleThreshold, GetBitmapScaleMode.

    idx = FindIndexOfNearestSize(sz);
    if (idx != -1)
        return idx;

    // Finds the largest bitmap
    wxBitmap* maxWidthBmp = NULL;
    int idx2 = FindLargestBitmap();
    if (idx2 != -1)
    {
        LoadIfNecessary(m_bitmaps[idx2]);
        maxWidthBmp = & m_bitmaps[idx2].m_bitmap;
    }
    else
        return -1;

    int maxWidth = maxWidthBmp->GetWidth();

    // If the bitmap is scaled, does this affect the new image?
    // No, just the raw bitmap is used, regardless of scaling.
    wxImage image = maxWidthBmp->ConvertToImage();

    // Use wxImage::InitAlpha to convert a mask to an alpha channel. This can then
    // be scaled.
    if (image.HasMask())
        image.InitAlpha();

    // Consider adding a margin around the edge because otherwise antialising doesn't work well when image is close to edge.
    // Only need to do it for small images, which are likely to be toolbar images.
    // Scale a couple of pixels less, and then place on a transparent image.
    // Or, just make sure we have a higher quality large image that has margins or is better in the first place.

    double scaleFactor = 1.0;

#if wxCHECK_VERSION(3,1,0)
    // On Mac, if we have a hi-res display, make it a scaled bitmap with twice the size.
    if (HiDPI::GetBitmapScale(NULL) > 1.0)
        scaleFactor = 2.0;
#endif
    int newWidth = sz.x * scaleFactor;
    int newHeight = (int) (float(image.GetHeight()) * (float(newWidth) / float(maxWidth)) + 0.5);

    image.Rescale(newWidth, newHeight, wxIMAGE_QUALITY_HIGH);

#if wxCHECK_VERSION(3,1,0)
    wxBitmap bitmap(image, -1, scaleFactor);
#else
    wxBitmap bitmap(image);
#endif

    AddBitmap(bitmap);

    return (int) (m_bitmaps.GetCount()-1);
}

// Finds the indexes of the nearest bitmaps with percentage difference from target
bool wxBitmapPack::FindNearestBitmaps(int targetWidth, int& smaller, int& smallerDiff, int& larger, int& largerDiff) const
{
    smaller = -1;
    smallerDiff = 0;
    larger = -1;
    largerDiff = 0;

    if (targetWidth == 0)
        return false;

    int smallerWidth = -1;
    int largerWidth = -1;

    // For now, ignore Mac bitmap scaling.

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        int w = m_bitmaps[i].GetSize().x;
        if (w <= targetWidth)
        {
            if ((smaller == -1) || ((targetWidth - w) < (targetWidth - smallerWidth)))
            {
                smallerWidth = w;
                smaller = i;
                smallerDiff = wxRound(100.0*(targetWidth - smallerWidth)/double(targetWidth));
            }
        }

        if (w >= targetWidth)
        {
            if ((larger == -1) || ((w - targetWidth) < (largerWidth - targetWidth)))
            {
                largerWidth = w;
                larger = i;
                largerDiff = wxRound(100.0*(largerWidth - targetWidth)/double(targetWidth));
            }
        }
    }

    return largerWidth != -1 || smallerWidth != -1;
}

// Returns the index of a bitmap that matches the size and options,
// or -1 if no criteria matched (and therefore should use scaled size)
int wxBitmapPack::FindIndexOfNearestSize(const wxSize& targetSize) const
{
    int smaller, smallerDiff, larger, largerDiff;

    // Finds the indexes of the nearest bitmaps with percentage difference from target
    if ((HiDPI::GetBitmapScaleMode() != HiDPI::ScaleBitmapsAlways) && FindNearestBitmaps(targetSize.x, smaller, smallerDiff, larger, largerDiff))
    {
        if (smaller != -1 && larger != -1 && smallerDiff == largerDiff)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                if (HiDPI::GetBitmapChooseSmaller())
                    return smaller;
                else
                    return larger;
            }
        }
        else if (smaller != -1 && larger != -1 && smallerDiff != largerDiff)
        {
            if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) &&
                HiDPI::GetBitmapChooseSmaller())
            {
                return smaller;
            }
            else if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) &&
                !HiDPI::GetBitmapChooseSmaller())
            {
                return larger;
            }
            else if (smallerDiff < largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsAuto))
                {
                    return smaller;
                }
            }
            else if (smallerDiff > largerDiff)
            {
                if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) ||
                    (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsAuto))
                {
                    return larger;
                }
            }
        }
        else if (smaller != -1)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= smallerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return smaller;
            }
        }
        else if (larger != -1)
        {
            if ((HiDPI::GetBitmapScaleThreshold() >= largerDiff) || (HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever))
            {
                return larger;
            }
        }

        // Still no joy? If we really don't want to scale bitmaps, just find the first one.
        if ((HiDPI::GetBitmapScaleMode() == HiDPI::ScaleBitmapsNever) && (GetCount() > 0))
            return 0;
    }

    return -1;
}

// Sorts in ascending order of width
void wxBitmapPack::Sort()
{
    m_bitmaps.Sort(CmpFunc);
}

// Sorting helper
int wxBitmapPack::CmpFunc(wxBitmapPackItem** bitmap1, wxBitmapPackItem** bitmap2)
{
    if ((*bitmap1)->GetSize().x < (*bitmap2)->GetSize().x)
        return -1;
    else if ((*bitmap1)->GetSize().x > (*bitmap2)->GetSize().x)
        return 1;
    else
        return 0;
}

void wxBitmapPack::AddBitmap(const wxBitmap& bitmap)
{
    wxASSERT(bitmap.IsOk());

    m_bitmaps.Add(wxBitmapPackItem(bitmap));
}

#if !wxCHECK_VERSION(3,0,0) && defined(__WXMAC__)
// A workaround for a buggy native wxFontDialog on wxMac 2.8.12.
// Has to be implemented outside wxWidgets because version of wxRTC
// differs between applications.
int wxFontDialog_ShowModal(wxFontData* fontData, wxWindow* parent)
{
    int pages = wxRICHTEXT_FORMAT_FONT;
    wxTextAttrEx attr;

    if (fontData->m_initialFont.Ok())
    {
        attr.SetFont(fontData->m_initialFont);
        attr.SetFlags(wxTEXT_ATTR_FONT_FACE|wxTEXT_ATTR_FONT_SIZE|wxTEXT_ATTR_FONT_WEIGHT|wxTEXT_ATTR_FONT_ITALIC|wxTEXT_ATTR_FONT_UNDERLINE);
    }

    if (fontData->m_fontColour.IsOk())
    {
        attr.SetTextColour(fontData->m_fontColour);
    }
    
    wxRichTextFormattingDialog dialog(pages, parent);
    dialog.SetAttributes(wxRichTextAttr(attr));
    
    if (dialog.ShowModal() == wxID_OK)
    {
        attr = dialog.GetAttributes();
        if (attr.HasFont())
        {
            fontData->m_chosenFont = attr.GetFont();
        }

        if (attr.HasTextColour())
        {
            fontData->m_fontColour = attr.GetTextColour();
        }
        
        return wxID_OK;
    }
    else
        return wxID_CANCEL;    
}
#endif


#ifdef __WXMSW__

#ifndef CSIDL_PROGRAM_FILES
    #define CSIDL_PROGRAM_FILES   0x0026
#endif

wxString wxStandardPathsEx::GetSystemDir(int id)
{
    return DoGetDirectory(id);
}

wxString wxStandardPathsEx::GetProgramFilesDir()
{
    return GetSystemDir(CSIDL_PROGRAM_FILES);
}
#endif

// wxListSearchHelper

// Performs the search with the current search text
void wxListSearchHelper::Search()
{
    if (GetSearchCtrl() && m_window)
    {
        wxString text = GetSearchCtrl()->GetValue();
        PerformSearch(m_window, text);
    }
}

void wxListSearchHelper::SetSearchResults(const wxArrayString& results, bool update)
{
    m_searchResults = results;
    if (m_searchResults.GetCount() > 0)
    {
        m_currentSearchIndex = 0;
        if (update)
            HighlightMatch(m_window, m_searchResults[m_currentSearchIndex]);
    }
    else
    {
        m_currentSearchIndex = -1;
    }
}

void wxListSearchHelper::Previous()
{
    if (CanGoPrevious())
    {
        m_currentSearchIndex --;
        HighlightMatch(m_window, m_searchResults[m_currentSearchIndex]);
    }
}

void wxListSearchHelper::Next()
{
    if (CanGoNext())
    {
        m_currentSearchIndex ++;
        HighlightMatch(m_window, m_searchResults[m_currentSearchIndex]);
    }
}

void wxListSearchHelper::First()
{
    if (m_searchResults.GetCount() > 0)
    {
        m_currentSearchIndex = 0;
        HighlightMatch(m_window, m_searchResults[m_currentSearchIndex]);
    }
}

bool wxListSearchHelper::CanGoPrevious() const
{
    return (m_window && m_currentSearchIndex > 0);
}

bool wxListSearchHelper::CanGoNext() const
{
    return (m_window && m_currentSearchIndex < int(m_searchResults.GetCount()-1));
}

bool wxListSearchHelper::IsAtEnd() const
{
    return (m_window && m_currentSearchIndex != -1 && m_currentSearchIndex == int(m_searchResults.GetCount()-1));
}

void wxListSearchHelper::OnUpdatePrevious(wxUpdateUIEvent& event)
{
    event.Enable(m_window && m_currentSearchIndex > 0);
}

void wxListSearchHelper::OnUpdateNext(wxUpdateUIEvent& event)
{
    event.Enable(m_window && m_currentSearchIndex != -1 && m_currentSearchIndex < int(m_searchResults.GetCount()-1));
}

void wxListSearchHelper::OnTextEnter(wxCommandEvent& event)
{
    if (HasMatches())
    {
        if (IsAtEnd())
            First();
        else
            Next();
    }
}

void wxListSearchHelper::OnTextUpdated(wxCommandEvent& event)
{
    Search();
}

IMPLEMENT_CLASS(wxAuiNotebookEnh, wxAuiNotebook)

wxAuiNotebookEnh::wxAuiNotebookEnh(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz,
        long flags): wxAuiNotebook(parent, id, pos, sz, flags)
{
    m_mgr.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
}

bool wxAuiNotebookEnh::IsSplit()
{
    // return m_mgr.GetAllPanes().GetCount() > 1;
    size_t i;
    wxAuiTabCtrl *lastTabCtrl = NULL;
    for (i = 0; i < GetPageCount(); i++)
    {
        int src_idx = -1;
        wxAuiTabCtrl *thisTabCtrl = NULL;
        if (FindTab(GetPage(i), &thisTabCtrl, &src_idx))
        {
            if (lastTabCtrl && thisTabCtrl != lastTabCtrl)
                return true;

            lastTabCtrl = thisTabCtrl;
        }
    }
    return false;
}

// wxPersistentStringChoiceHelper

void wxPersistentStringChoiceHelper::Copy(const wxPersistentStringChoiceHelper& helper)
{
    m_options = helper.m_options;
    m_obsolete = helper.m_obsolete;

    m_defaultOption = helper.m_defaultOption;
}

/// Add an option
void wxPersistentStringChoiceHelper::AddOption(const wxString& option, bool obsolete)
{
    m_options.Add(option);
    m_obsolete.Add(obsolete ? 1 : 0);
}

/// Get all the translated strings for putting into a UI control, except for obsolete strings.
wxArrayString wxPersistentStringChoiceHelper::GetTranslatedChoices() const
{
    wxArrayString choices;
    size_t i;
    for (i = 0; i < m_options.GetCount(); i++)
    {
        if (m_obsolete[i] == 0)
            choices.Add(wxGetTranslation(m_options[i]));
    }
    return choices;
}

/// Gets the untranslated choice for the string or position in the list.
/// Assumes translations have been used in the UI control.
wxString wxPersistentStringChoiceHelper::GetUntranslatedChoice(const wxString& translatedChoice) const
{
    size_t i;
    for (i = 0; i < m_options.GetCount(); i++)
    {
        if (m_obsolete[i] == 0)
            if (wxGetTranslation(m_options[i]) == translatedChoice)
                return m_options[i];
    }
    return wxEmptyString;
}

wxString wxPersistentStringChoiceHelper::GetUntranslatedChoice(int pos) const
{
    wxArrayString arr = GetTranslatedChoices();

    wxASSERT(pos >= 0 && pos < (int) arr.GetCount());

    if (pos >= 0 && pos < (int) arr.GetCount())
        return GetUntranslatedChoice(arr[pos]);
    return wxEmptyString;
}

/// Gets a suitable translated choice to use as the initial setting, even
/// if an obsolete or unknown choice was passed.
wxString wxPersistentStringChoiceHelper::GetInitialChoice(const wxString& untranslatedChoice) const
{
    size_t i;
    for (i = 0; i < m_options.GetCount(); i++)
    {
        if (m_obsolete[i] == 0)
        {
            if (m_options[i] == untranslatedChoice)
                return wxGetTranslation(m_options[i]);
        }
    }
    if (!m_defaultOption.IsEmpty())
        return wxGetTranslation(m_defaultOption);

    // No default, so pick the first in the choices
    wxArrayString arr(GetTranslatedChoices());
    if (arr.GetCount() > 0)
        return arr[0];

    // Shouldn't get here
    return wxEmptyString;
}

int wxPersistentStringChoiceHelper::GetInitialChoiceIndex(const wxString& untranslatedChoice) const
{
    wxString initialTranslatedChoice(GetInitialChoice(untranslatedChoice));
    if (initialTranslatedChoice.IsEmpty())
        return 0;
    wxArrayString arr(GetTranslatedChoices());
    int idx = arr.Index(initialTranslatedChoice);
    if (idx >= 0)
        return idx;
    return 0;
}

// Available on this platform?
bool wxFontFileEnumerator::IsEnabled()
{
#ifdef __WXMSW__
    return true;
#else
    return false;
#endif
}

// Get the font files for the given family name, e.g. "Times New Roman". The files are
// places in filenames, with corresponding style names in fontStyles.
bool wxFontFileEnumerator::GetFontFiles(const wxString& fontName, wxArrayString& filenames, wxArrayInt& fontStyles)
{
#ifdef __WXMSW__
    wxString windowsFolder;

    //wxGetEnv(wxT("SystemRoot"), & windowsFolder);

    if (!::GetWindowsDirectory(wxStringBuffer(windowsFolder, MAX_PATH), MAX_PATH))
        return false;

    if (windowsFolder.IsEmpty())
        return false;

    wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Fonts"));
    if (regKey.Exists())
    {
        wxArrayString names;
        wxArrayInt styles;

        names.Add(fontName); styles.Add(wxFontFileEnumerator::Normal);
        names.Add(fontName + wxT(" Bold")); styles.Add(wxFontFileEnumerator::Bold);
        names.Add(fontName + wxT(" Italic")); styles.Add(wxFontFileEnumerator::Italic);
        names.Add(fontName + wxT(" Bold Italic")); styles.Add(wxFontFileEnumerator::BoldItalic);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString filename;
            if (regKey.QueryValue(names[i] + wxT(" (TrueType)"), filename))
            {
                filename = windowsFolder + wxT("\\Fonts\\") + filename;
                if (wxFileExists(filename))
                {
                    filenames.Add(filename);
                    fontStyles.Add(styles[i]);
                }
            }
        }
    }
        
    return filenames.GetCount() > 0;
#else
    return false;
#endif
}

BEGIN_EVENT_TABLE(wxStatusBarHelper, wxEvtHandler)
    EVT_TIMER(-1, wxStatusBarHelper::Notify)
END_EVENT_TABLE()

wxStatusBarHelper::~wxStatusBarHelper()
{
    delete m_timer;
}

void wxStatusBarHelper::Init()
{
    m_frame = NULL;
    m_statusBarPane = 0;
    m_transientMessageDelay = 10;
    m_timer = new wxTimer;
    m_timer->SetOwner(this);
}

void wxStatusBarHelper::Start()
{
    if (m_timer)
        m_timer->Start(m_transientMessageDelay * 1000, true /* one shot */);
}

void wxStatusBarHelper::Stop()
{
    if (m_timer && m_timer->IsRunning())
        m_timer->Stop();
}

void wxStatusBarHelper::SetTransientMessage(const wxString& msg)
{
    if (m_frame && m_frame->GetStatusBar() && m_frame->GetStatusBar()->IsShown())
    {
        if (m_timer->IsRunning())
            m_timer->Stop();

        if (!msg.IsEmpty())
        {
            m_frame->SetStatusText(msg, m_statusBarPane);

            if (!m_persistentMessage.IsEmpty())
                Start();
        }
        else
        {
            // Empty message: restore persistent message,
            // or set empty string.
            SetPersistentMessage(m_persistentMessage);
        }

        m_frame->GetStatusBar()->Update();
    }
}

void wxStatusBarHelper::SetPersistentMessage(const wxString& msg)
{
    m_persistentMessage = msg;
    if (!m_timer->IsRunning() && m_frame && m_frame->GetStatusBar() && m_frame->GetStatusBar()->IsShown())
    {
        m_frame->SetStatusText(m_persistentMessage, m_statusBarPane);
        m_frame->GetStatusBar()->Update();
    }
}

void wxStatusBarHelper::Notify(wxTimerEvent& event)
{
    if (!m_persistentMessage.IsEmpty() && m_frame->GetStatusBar() && m_frame->GetStatusBar()->IsShown())
    {
        m_frame->SetStatusText(m_persistentMessage, m_statusBarPane);
        m_frame->GetStatusBar()->Update();
    }
}

// Modal menu

BEGIN_EVENT_TABLE(wxModalMenu, wxEvtHandler)
    EVT_MENU(-1, wxModalMenu::OnCommand)
END_EVENT_TABLE()

wxModalMenu::wxModalMenu(wxWindow* win, wxMenu* menu)
{
    m_cmd = -1;
    wxPoint pos = wxDefaultPosition;
    UIUtilities::EnsureMenuPositionValid(win, pos, menu);

    win->PushEventHandler(this);
    win->PopupMenu(menu, pos);
    win->PopEventHandler();
    delete menu;
}

// For optimum size on Mac
wxBitmapButtonEx::wxBitmapButtonEx(wxWindow* parent, wxWindowID id, const wxBitmap& bmp, const wxPoint& pos, const wxSize& sz, long flags, const wxValidator& validator, const wxString& windowName)
{
#if defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
    // Avoid clipping when we're using a small variant
    if (bmp.GetScaledSize().x < 20 && parent->GetWindowVariant() == wxWINDOW_VARIANT_SMALL)
        parent->SetWindowVariant(wxWINDOW_VARIANT_NORMAL);
#endif
    wxBitmapButton::Create(parent, id, bmp, pos, sz, flags, validator, windowName);

    UIUtilities::SetStandardWindowVariant(parent);
}
