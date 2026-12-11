/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils.h
// Purpose:     General-purpose UI functions
// Author:      Julian Smart
// Modified by:
// Created:     2006-02-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License, wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _UIUTILS_H_
#define _UIUTILS_H_

#include "wx/html/htmlfilt.h"
#include "wx/accel.h"
#include "wx/utils.h"
#include "wx/dynarray.h"
#include "wx/artprov.h"
#include "wx/stdpaths.h"
#include "wx/aui/auibook.h"

class wxMenuBar;
class wxBookCtrlBase;
class wxNotebook;
class wxClipboard;
class wxDataObject;

//class WXDLLIMPEXP_AUI wxAuiNotebook;

#if wxCHECK_VERSION(3,1,2)
WX_DEFINE_EXPORTED_ARRAY_PTR(wxWindow *, wxArrayPages);
#endif

/*
 * UI utilities
 */

class UIUtilities
{
public:
    enum FormatTextType {
        FORMAT_TEXT_ALIGN_LEFT=1,
        FORMAT_TEXT_ALIGN_RIGHT=2,
        FORMAT_TEXT_ALIGN_HCENTRE=4,
        FORMAT_TEXT_ALIGN_TOP=8,
        FORMAT_TEXT_ALIGN_BOTTOM=16,
        FORMAT_TEXT_ALIGN_VCENTRE=32
    };

    /// Make a function key accelerator on Mac and other platforms
    static wxString MakeAccelerator(const wxString& label, const wxString& generalAcc, const wxString& macAcc);

    /// Create an accelerator table consisting of all the accelerators
    /// from the menubar in the given menus
    static wxAcceleratorTable CreateAcceleratorTableForMenuBar(wxMenuBar* menuBar, const wxArrayString& menus);

    /// Create an accelerator table consisting of all the accelerators
    /// the given menu
    static wxAcceleratorTable CreateAcceleratorTableForMenu(wxMenu* menu);

    /// Helper for stCreateAcceleratorTableForMenuBar
    static void AddAccelerators(wxList& accelEntries, wxMenu* menu);

    /// Set a font for all menu items
    static void SetMenuFont(wxMenuBar* menuBar, const wxFont& font);
    static void SetMenuFont(wxMenu* menu, const wxFont& font);

    // Creates a menu from the menubar. If a menu isn't found, check the fallback
    // in case it wasn't in the menubar, but is important.
    static wxMenu* CreateContextMenu(wxMenuBar* menuBar, const wxArrayString menuTitles,
        const wxString& fallbackTitle = wxEmptyString, wxMenu* fallbackMenu = NULL);

    // Copy wxMenu, not repeating items found in wholeMenu if wholeMenu is non-NULL
    static wxMenu* CopyMenu(wxMenu* menu, const wxArrayInt& exceptThese);

    /// Gets a child window under the given point
    static wxWindow* ChildWindowFromPoint(wxWindow* win, const wxPoint& pt, bool hidden = true, int depth = -1);
    static wxWindow* ChildWindowFromPoint(const wxPoint& pt, bool hidden = true, int depth = -1);

    /// Gets an appropriate control border style
    static wxBorder GetControlBorderStyle();
    static wxBorder GetSuitableThemedBorderStyle() { return GetControlBorderStyle(); }

    /// Get a reasonable themed border colour
    static wxColour GetSuitableThemedBorderColour();

    /// Get HTML background colours for system colours
    static wxString GetHtmlSystemBackgroundColour();

    /// Get HTML text colour for system colours
    static wxString GetHtmlSystemTextColour();

    /// Get background and text body colours
    static wxString GetHtmlSystemBodyColours();

    /// Detect whether a dark theme is deployed
    /// (actually, whether text is a light colour) so we can
    /// adapt accordingly.
    static bool UsingDarkTheme();

    /// Adapt a background colour to light or dark mode, returning true if there was a change.
    /// Pass defaults for light and dark, and the current actual colour.
    static bool AdaptColourToLightOrDarkMode(const wxColour& defColourLight, const wxColour& defColourDark, wxColour& currentColour);

    /// Get secondary window text colour e.g. a description in a listbox, darker colour
    static wxColour GetWindowText2();
    static wxColour GetWindowText2DarkTheme();

    /// Get tertiary window text colour e.g. further details a listbox
    static wxColour GetWindowText3();
    static wxColour GetWindowText3DarkTheme();

    /// Get a grey selection back
    static wxColour GetGreySelectionBackground();
    static wxColour GetGreySelectionBackgroundDarkTheme();

    /// Get a grey selection outline
    static wxColour GetGreySelectionOutline();

    /// Are there controls immediately on this window (not children) that could benefit from a
    /// high-contrast background? Especially on Liquid Glass on Mac.
    static bool NeedsHighContrastBackground(wxWindow* win);

    /// Set a suitable panel colour: window background colour (usually white) on Windows.
    /// Doesn't set it on other platforms since tends to be OK.
    static void SetSuitablePanelBackgroundColour(wxWindow* win);

    /// Restrict window rect to an available display
    static bool FixWindowRectForAvailableDisplays(wxRect& rect);

    /// Restrict window position to an available display
    static bool FixWindowPositionForAvailableDisplays(wxPoint& pt);

    /// Restrict window position to an available display
    static bool IsWhollyOnOneDisplay(const wxRect& rect);

    /// Gets character set names
    static bool GetCharacterSetNames(wxArrayString& arr);

    /// Views an HTML URL
    static bool ViewHTMLFile(const wxString& url);

    /// Views a PDF
    static bool ViewPDFFile(const wxString& pdfFile);

    // Execute the command.
    // 1. If HTML file, call stViewHTMLFile.
    // 2. If there's an extension and an associated
    //    application, run the app + document.
    // 3. If the application exists, run the application.
    static bool ExecuteFile(const wxString& command, const wxString& specificErrorMessage = wxEmptyString, bool failSilently = false);

    /// Execute a command and record the output. Pass an error string to be recorded if the command fails.
    static bool ExecuteCommand(const wxString& cmd, const wxString& errorStr, wxString& log, wxArrayString* lines);

    /// Is child a descendant of parent?
    static bool IsDescendant(wxWindow* parent, wxWindow* child);

    /// Is parent really the ancestor of child?
    static bool HasDescendant(wxWindow* parent, wxWindow* child);

    /// Find a descendant window of this class
    static wxWindow* FindDescendantOfClass(wxWindow* win, wxClassInfo* classInfo);

    /// Find a descendant window of this class at the shallowest level in the sizer hierarchy.
    /// Also returns the parent sizer of the window.
    static wxWindow* FindDescendantOfClassForSizer(wxSizer* sizer, wxClassInfo* classInfo, wxSizer** parentSizer);

    /// Find an hrule that appears just before the standard button sizer.
    static wxWindow* FindHRuleBeforeStandardButtons(wxSizer* sizer, wxSizer** parentSizer);

    /// Does this sizer contain standard buttons e.g. OK, Cancel?
    static bool SizerContainsStandardButtons(wxSizer* sizer);

    // Get the index of the given named wxNotebook page
    static int FindNotebookPage(wxBookCtrlBase* notebook, const wxString& name);

#if wxCHECK_VERSION(2,7,2)
    static int FindNotebookPage(wxAuiNotebook* notebook, const wxString& name);
#endif

    /// Get the index of the page, by window
    static int FindNotebookPage(wxBookCtrlBase* notebook, wxWindow* window);

#if wxCHECK_VERSION(2,7,2)
    static int FindNotebookPage(wxAuiNotebook* notebook, wxWindow* window);
#endif

    /// Get the index of the given wxNotebook page, by window id
    static int FindNotebookPage(wxBookCtrlBase* notebook, long windowId);

    /// Find the first ancestor that's a notebook
    static wxNotebook* FindNotebookAncestor(wxWindow* win);

    /// Find the first ancestor that's an AUI notebook
    static wxAuiNotebook* FindAuiNotebookAncestor(wxWindow* win);

    /// Make sure that the parent AUI notebooks are all selected to
    /// reflect that editing is going on in the child
    static void EnsureParentAuiTabSelected(wxWindow* child);

    /// Format a string to a list of strings that fit in the given box.
    /// Interpret %n and 10 or 13 as a new line.
    static bool FormatText(wxDC& dc, const wxString& text, const wxRect& rect,
                  int style = FORMAT_TEXT_ALIGN_LEFT|FORMAT_TEXT_ALIGN_TOP, bool measureOnly = false, int* totalHeight = NULL);

    /// Get the colour from user and return it. Also allows a caption.
    static wxColour GetColourFromUserEx(wxWindow *parent = NULL,
                    const wxColour& colInit = wxNullColour, const wxString& caption = wxEmptyString);
    
    /// Returns the font family name for the given font file - wxMSW only.
    static wxString GetFontName(const wxString& filename);

    /// Fix static headings with a bold font since DialogBlocks generates code that
    /// wxOSX doesn't like (creates the wrong font family when using the font ctor)
    static void FixBoldHeadings(wxWindow* win, bool recurse = false);

    /// Returns the text control for a combobox for focusing purposes,
    /// on relevant platforms. If no text control, returns the control itself.
    static wxWindow* GetTextFocusWindow(wxComboBox* comboBox);

    /// Is a modal dialog showing?
    static bool IsModalDialogShowing();

    /// Safer way to add data to try to avoid clipboard open error if the clipboard is busy
    static bool AddData(wxClipboard* clipboard, wxDataObject* obj);

    /// Safer way to set data to try to avoid clipboard open error if the clipboard is busy
    static bool SetData(wxClipboard* clipboard, wxDataObject* obj);

    /// Moves a menu to a position where it won't jump to the top of the screen
    static bool EnsureMenuPositionValid(wxWindow* win, wxPoint& pos, int margin = 150);
    static bool EnsureMenuPositionValid(wxWindow* win, wxPoint& pos, wxMenu* menu);

    /// Sets the window variant according to a system option, if present
    static bool SetStandardWindowVariant(wxWindow* win);

    /// Does the system use Wayland? If so, we need to work around some bugs,
    /// mainly avoiding the use of wxPENSTYLE_DOT.
    static bool DisplayUsesWayland();
};

/// wxWidgets version-independent functions that use GetScaledWidth/GetScaledHeight
/// on 3+.
int wxBitmapGetScaledWidth(const wxBitmap& bitmap);
int wxBitmapGetScaledHeight(const wxBitmap& bitmap);
wxSize wxBitmapGetScaledSize(const wxBitmap& bitmap);

class WXDLLEXPORT wxListCtrl;

class ListCtrlUtilities
{
public:
    // Select the given item
    static void SelectItem(wxListCtrl& listCtrl, long sel, bool deselectOther = TRUE);

    // Find the selection
    static long GetSelection(wxListCtrl& listCtrl);

    // Find which column the cursor is on
    static int FindColumn(wxListCtrl& listCtrl, int noCols, int x);

    // Find the text of the list control item at the given column
    static wxString GetItemTextColumn(wxListCtrl& listCtrl, long item, int col);
};

/*!
    @class OSUtilities
    Operating system utilities.
 */

class OSUtilities: public wxObject
{
public:

    /// Similar to wxGetOsVersion, but corrects the Mac implementation and
    /// caches the result for speed.
    static wxOperatingSystemId GetOsVersion(int* majorVersion, int* minorVersion);

    /// Returns a string describing the architecture
    static wxString GetArchitecture();

    /// Are we running under Wine?
    static bool IsRunningOnWine();

    /// Are we running under Wine or other Unix-like OS?
    static bool IsRunningOnWineOrUnix();

protected:
    static int m_majorVersion;
    static int m_minorVersion;
    static wxOperatingSystemId m_osId;
};

/*!
    @class wxWildcardHelper
    Helps construct wildcard specifications for wxFileDialog and other purposes.
 */

class wxWildcardHelper: public wxObject
{
public:
    wxWildcardHelper() {}

    enum { TEXT_ONLY=0x01,
           OVERALL_WILDCARD_AT_START=0x02,
           OVERALL_WILDCARD_AT_END=0x04,
           OVERALL_WILDCARD_TEXT_ONLY=0x08 };

    /// Add a wildcard, e.g. "Text files", "*.txt;*.text"
    bool AddWildcard(const wxString& text, const wxString& wildcards, int flags = 0);

    /// Get all wildcards. If overallText is not empty, it will be used for
    /// a filter that includes all wildcards.
    wxString GetWildcards(const wxString& overallText = wxEmptyString, int overallFlags = OVERALL_WILDCARD_AT_START);

    wxArrayString& GetDescriptions() { return m_descriptions; }
    wxArrayString& GetItemWildcards() { return m_wildcards; }
    wxArrayInt& GetItemFlags() { return m_itemFlags; }

    int GetCount() const { return (int) m_descriptions.GetCount(); }

    /// Is this extension allowed?
    bool IsExtensionValid(const wxString& ext) const;

    /// Get filter given name and array of extensions
    static wxString MakeFilter(const wxString& name, const wxArrayString& extensions);

protected:
    wxArrayString   m_descriptions;
    wxArrayString   m_wildcards;
    wxArrayInt      m_itemFlags;
};

//--------------------------------------------------------------------------------
// wxHtmlFilterEncrypted
//          filter for encrypted HTML
//--------------------------------------------------------------------------------

#if wxUSE_HTML
class wxHtmlFilterEncrypted : public wxHtmlFilter
{
    DECLARE_DYNAMIC_CLASS(wxHtmlFilterEncrypted)

    public:
        virtual bool CanRead(const wxFSFile& file) const;
        virtual wxString ReadFile(const wxFSFile& file) const;
};
#endif

// An event handler to redirect editing commands to another handler
class wxEditRedirectionEvtHandler: public wxEvtHandler
{
public:
    wxEditRedirectionEvtHandler()
    {
        m_evtHandler = NULL;
    }

    void SetHandler(wxEvtHandler* handler) { m_evtHandler = handler; }
    wxEvtHandler* GetHandler() const { return m_evtHandler; }

    void OnCommand(wxCommandEvent& event);
    void OnUpdate(wxUpdateUIEvent& event);

    DECLARE_EVENT_TABLE()

    wxEvtHandler* m_evtHandler;
};

class ColourTable
{
public:

    struct ColourDesc
    {
        const wxChar *name;
        int r,g,b;
    };

    static ColourDesc sm_colourTable[];

    static int GetCount();
    static const ColourTable::ColourDesc& GetColour(int i);
};

#ifdef __WXMSW__
// Generic find/replace dialog for wxMSW
class WXDLLEXPORT wxCheckBox;
class WXDLLEXPORT wxRadioBox;
class WXDLLEXPORT wxTextCtrl;

#include "wx/fdrepdlg.h"

// ----------------------------------------------------------------------------
// wxGenericFindReplaceDialog: dialog for searching / replacing text
// ----------------------------------------------------------------------------

class WXDLLEXPORT wxGenericFindReplaceDialog : public wxFindReplaceDialogBase
{
public:
    wxGenericFindReplaceDialog() { Init(); }

    wxGenericFindReplaceDialog(wxWindow *parent,
                               wxFindReplaceData *data,
                               const wxString& title,
                               int style = 0)
    {
        Init();

        (void)Create(parent, data, title, style);
    }

    bool Create(wxWindow *parent,
                wxFindReplaceData *data,
                const wxString& title,
                int style = 0);

protected:
    void Init();

    void SendEvent(const wxEventType& evtType);

    void OnFind(wxCommandEvent& event);
    void OnReplace(wxCommandEvent& event);
    void OnReplaceAll(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);

    void OnUpdateFindUI(wxUpdateUIEvent& event);

    void OnCloseWindow(wxCloseEvent& event);

    wxCheckBox *m_chkCase,
               *m_chkWord;

    wxRadioBox *m_radioDir;

    wxTextCtrl *m_textFind,
               *m_textRepl;

private:
    DECLARE_DYNAMIC_CLASS(wxGenericFindReplaceDialog)

    DECLARE_EVENT_TABLE()
};
#endif

/**
  @class wxOptionalDialogSettings

  A class for handling optional dialog settings.
  Set the config object, so it can save and load settings.
  Initialise all the possible dialog settings with AddOption.
  Have a button in your preferences for calling Reset, so
  all optional dialogs are shown again.

  Optional enhancement: provide a description for each, and allow them to
  be set individually.
 */

class wxConfigBase;

class wxOptionalDialogSettings
{
public:
    wxOptionalDialogSettings() { Init(); }

    void Init();

    wxConfigBase* GetConfig() const { return m_config; }
    void SetConfig(wxConfigBase* config) { m_config = config; }

    /// Assume all optional dialogs start off true (i.e. show initially)
    void AddOption(const wxString& name) { m_optionNames.Add(name); }

    /// Returns the status using the config object
    bool GetOption(const wxString& name) const;

    /// Set the status for this dialog
    void SetOption(const wxString& name, bool value);

    /// Finds the index for the item
    int FindOption(const wxString& name) const;

    /// Restore all status values to true
    void Reset(bool value = true);

    /// Returns an array of option names
    const wxArrayString& GetOptionNames() const { return m_optionNames; }
    wxArrayString& GetOptionNames() { return m_optionNames; }

protected:
    wxConfigBase*   m_config;
    wxArrayString   m_optionNames;
    //wxArrayInt      m_optionStatus;
    wxString        m_configGroup; // by default, "General"
};

// Miscellaneous metafile utilities

#ifdef __WXMSW__
class wxEnhMetaFile;
#endif

class wxMetaFileUtils
{
public:
    wxMetaFileUtils() { Init(); }

    void Init();

    /// Draw the metafile into a bitmap on Windows
    static bool CreateBitmapFromMetafile(const wxString& filename, wxBitmap& bitmap, int vectorScaleFactor = 100);

    /// Make a regular metafile from a placeable metafile
    static bool CopyPlaceableToMetafile(const wxString& placeableFilename, wxRect& rect, int& twipsPerInch, wxString& metafilename);

    /// Paste the enhanced metafile on the clipboard to a bitmap
    static bool PasteToBitmap(wxBitmap& bitmap, int vectorScaleFactor = 100);

    /// Convert metafile to SVG
    static bool ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename, const wxString& wmfToSVGConverter, wxString& log);

#ifdef __WXMSW__
    /// This function is more accurate and consistent than the wxWidgets one
    static wxSize EnhMetaFileGetSize(wxEnhMetaFile& mf);

    /// Convert to a WMF file
    static bool ConvertEnhMetaFileToWMF(const wxString& enhFilename, const wxString& wmfFilename);
#endif
};

#if wxCHECK_VERSION(2,9,0)
class wxEffects: public wxObject
{
DECLARE_CLASS(wxEffects)

public:
    // Assume system colours
    wxEffects() ;
    // Going from lightest to darkest
    wxEffects(const wxColour& highlightColour, const wxColour& lightShadow,
              const wxColour& faceColour, const wxColour& mediumShadow,
              const wxColour& darkShadow) ;

    // Accessors
    wxColour GetHighlightColour() const { return m_highlightColour; }
    wxColour GetLightShadow() const { return m_lightShadow; }
    wxColour GetFaceColour() const { return m_faceColour; }
    wxColour GetMediumShadow() const { return m_mediumShadow; }
    wxColour GetDarkShadow() const { return m_darkShadow; }

    void SetHighlightColour(const wxColour& c) { m_highlightColour = c; }
    void SetLightShadow(const wxColour& c) { m_lightShadow = c; }
    void SetFaceColour(const wxColour& c) { m_faceColour = c; }
    void SetMediumShadow(const wxColour& c) { m_mediumShadow = c; }
    void SetDarkShadow(const wxColour& c) { m_darkShadow = c; }

    void Set(const wxColour& highlightColour, const wxColour& lightShadow,
             const wxColour& faceColour, const wxColour& mediumShadow,
             const wxColour& darkShadow)
    {
        SetHighlightColour(highlightColour);
        SetLightShadow(lightShadow);
        SetFaceColour(faceColour);
        SetMediumShadow(mediumShadow);
        SetDarkShadow(darkShadow);
    }

    // Draw a sunken edge
    void DrawSunkenEdge(wxDC& dc, const wxRect& rect, int borderSize = 1);

    // Tile a bitmap
    bool TileBitmap(const wxRect& rect, wxDC& dc, const wxBitmap& bitmap);

protected:
    wxColour    m_highlightColour;  // Usually white
    wxColour    m_lightShadow;      // Usually light grey
    wxColour    m_faceColour;       // Usually grey
    wxColour    m_mediumShadow;     // Usually dark grey
    wxColour    m_darkShadow;       // Usually black
};
#endif

/*
 * Builds an HTML string suitable for setting as help text
 */

#define wxHELP_TOPIC_FLAGS_NONE         0x00
#define wxHELP_TOPIC_FLAGS_CLOSE_BOX    0x01

class wxHelpTopic
{
public:
    wxHelpTopic(const wxString& title = wxEmptyString, int flags = wxHELP_TOPIC_FLAGS_CLOSE_BOX);

    // Returns the complete HTML string
    wxString GetHtml();

    // Sets the topic title
    wxHelpTopic& Title(const wxString& topic) { m_topicTitle = topic; return *this; }

    // Sets the body
    wxHelpTopic& Body(const wxString& body) { m_topicBody = body; return *this; }

    // Adds a link to the manual
    wxHelpTopic& HelpLink(const wxString& linkTarget, const wxString& linkTitle = wxEmptyString);

    // Adds a link to the manual
    wxHelpTopic& HelpLink(int topicId, const wxString& linkTitle = wxEmptyString);

    // Sets text size
    wxHelpTopic& TextSize(int textSize);

protected:

    wxString        m_htmlText;

    wxString        m_topicTitle;
    wxString        m_topicBody;
    wxArrayString   m_linkTitles;
    wxArrayString   m_linkTargets;
    int             m_flags;
    int             m_textSize;
};

/** @class wxFilterLog
    
    A log target which redirects the messages and ignores ones that match given patterns.
 */

class wxFilterLog: public wxLog
{
public:
    wxFilterLog(const wxArrayString& patterns = wxArrayString());
    virtual ~wxFilterLog();

    /// Set the old log target
    void SetOldLog(wxLog* log) { m_logOld = log; }

    /// The patterns to be matched to filter out certain errors
    const wxArrayString& GetPatterns() const { return m_patterns; }
    void SetPatterns(const wxArrayString& patterns) { m_patterns = patterns; }

    /// Add a pattern
    void AddPattern(const wxString& pattern) { m_patterns.Add(pattern); }

    /// Does this error match a pattern?
    bool MatchError(const wxString& err) const;

    /// Flush the old log
    virtual void Flush();

    /// Can be overridden by the application to e.g. show help
    virtual void MessageTrigger(const wxString& err) {}

protected:
    // Implement sink functions
#if wxCHECK_VERSION(3,0,0)
    virtual void DoLogText(const wxString& msg);
    virtual void DoLogRecord(wxLogLevel level,
                             const wxString& msg,
                             const wxLogRecordInfo& info);
#else
    virtual void DoLog(wxLogLevel level, const wxChar *szString, time_t t);
#endif

    // The old log target
    wxLog*              m_logOld;

    // The patterns to be matched to filter out certain errors
    wxArrayString       m_patterns;
};

/** @class HiDPI
    
    Utilities for HiDPI display support. Currently this means
    application-defined scaling of coordinates, and not
    the bitmap-scaling of Mac OS X since Cocoa does automatic
    scaling of coordinates.
 */

class HiDPI
{
public:
    // ScaleBitmapsAlways: always scale UI bitmaps according to the current DPI
    // ScaleBitmapsNever: never scale UI bitmaps, just find the nearest size
    // ScaleBitmapsAuto: only scale UI bitmaps if we couldn't find a near match, according to
    // the scaling threshold.
    enum { ScaleBitmapsAlways = 0, ScaleBitmapsNever = 1, ScaleBitmapsAuto = 2 };

    // How to adapt to Retina displays on Mac or Gtk+3 (when to create 2x bitmaps)
    enum { RetinaBitmapsAuto = 0, RetinaBitmapsNever = 1, RetinaBitmapsAlways = 2 };

    HiDPI() {}

    /// Whether the application is HiDPI-aware.
    static void SetWindowsHiDPIMode(bool b);
    static bool GetWindowsHiDPIMode() { return sm_hiDPIModeWindows; }
    
    /// Whether the application can use high quality artwork, in multiple resolutions
    static void SetHQArtwork(bool b);
    static bool GetHQArtwork() { return sm_hqArtwork; }
    
    /// Can we use HiDPI mode on this platform?
    /// So far, only supported on Windows.
    static bool CanUseWindowsHiDPIMode()
#if defined(__WXMSW__) /* && wxCHECK_VERSION(3,1,0) */
    { return true; }
#else
    { return false; }
#endif
#if defined(__WXMSW__) /* && wxCHECK_VERSION(3,1,0) */
    static bool SetProcessDPIAware();
#endif

    /// Use scaling at all: on Mac, will switch Retina bitmap scaling on
    /// and off. On Windows, will return scaling factor for DPI whether
    /// or not the application is marked as HiDPI-aware.
    static bool UsingScaling() { return sm_useScaling; }
    static void SetUsingScaling(bool b) { sm_useScaling = b; }

    /// Retina (2x) bitmap mode
    static int GetRetinaBitmapMode() { return sm_retinaBitmapMode; }
    static void SetRetinaBitmapMode(int mode) { sm_retinaBitmapMode = mode; }

    /// wxWidgets-version-independent implementation of GetContentScaleFactor
    static double GetContentScaleFactor(const wxWindow* win);

    /// OSX content scale factor without window
    static double OSXGetContentScaleFactor();

    /// Returns the scale factor that can be used for bitmaps, may be > 1.0 on Mac
    static double GetBitmapScale(const wxWindow* win);

    /// Returns the content scale factor for coordinates, not bitmaps. So this
    /// always returns 1.0 on Mac.
    static double GetContentScaleFactorXY(const wxWindow* win);
    static int Scale(int x, const wxWindow* win);
    static wxSize Scale(const wxSize& sz, const wxWindow* win);

    /// Scale an HTML dimension for wxHTML. This depends on DPI, custom scale factor,
    /// and wxWidgets version.
    static int ScaleHtmlDimension(int value, const wxWindow* win);

    /// Set a scale for emulating scale factor even if there's none
    /// actually. This could be used in production releases to increase
    /// UI element sizes even if HiDPI mode is not switched on (HiDPI-lite)
    static double GetScaleEmulation() { return sm_scaleEmulation; }
    static void SetScaleEmulation(double scale) { sm_scaleEmulation = scale; }

    /// The 'standard' DPI used for computing the scale factor
    static int GetStandardDPI() { return sm_standardDPI; }
    static void SetStandardDPI(int dpi) { sm_standardDPI = dpi; }

    /// Are we emulating the scale?
    static bool Emulating() { return GetScaleEmulation() != 1.0; }

    /// Set a mode for scaling UI bitmaps (toolbars, trees etc.)
    /// ScaleBitmapsAlways, ScaleBitmapsNever, ScaleBitmapsAuto
    static int GetBitmapScaleMode() { return sm_bitmapScaleMode; }
    static void SetBitmapScaleMode(int mode) { sm_bitmapScaleMode = mode; }

    /// A threshold for scaling, by default 25%. If the found size differs by more than
    /// this amount from the required size, scale the bitmap (or preferanly the largest one).
    static int GetBitmapScaleThreshold() { return sm_bitmapScaleThreshold; }
    static void SetBitmapScaleThreshold(int threshold) { sm_bitmapScaleThreshold = threshold; }

    /// Whether to choose the smaller or larger nearest bitmap when not scaling
    static bool GetBitmapChooseSmaller() { return sm_bitmapChooseSmaller; }
    static void SetBitmapChooseSmaller(bool b) { sm_bitmapChooseSmaller = b; }

    /// Platform-independent code for getting scaled bitmap width and height.
    /// Only scaled on Mac.
    static int GetScaledBitmapWidth(const wxBitmap& bitmap);
    static int GetScaledBitmapHeight(const wxBitmap& bitmap);

    /// Finds the widths of the nearest bitmaps with percentage difference from target
    static bool FindNearestWidths(const wxArrayInt& widths, int targetWidth, int& smaller, int& smallerDiff, int& larger, int& largerDiff);

    /// Returns the nearest matching size. If the result is the same as the target width,
    /// either there was an exact match, or we need to scale, according to the current settings.
    static wxSize FindNearestSize(const wxSize& sz, const wxArrayInt& widths);

    /// Finds the nearest size assuming a standard set of icons exist:
    /// 16, 24, 32, 48, 64, 128
    static wxSize FindNearestStandardSize(const wxSize& sz);

    /// Convert image name such as image.png to image@2.png if the bitmap is scaled
    static wxString MakeScaledBitmapName(const wxString& name, const wxBitmap& bitmap);

    /// Does this platform have scaled bitmap support?
    static bool HasScaledBitmapSupport();
    static bool PlatformSupportsBitmapScaling() { return HasScaledBitmapSupport(); }

    // Can this window benefit from the specified bitmap scale?
    // Always false on Windows, may be true on GTK+3 or Mac depending on
    // backing scale factor. Note this tests the 'optimal' scaling factor
    // for a bitmap, though it may very well be that 2x bitmaps could be created
    // even if the display is at 1x or less. But then the windowing system itself
    // would need to scale the bitmaps, with less reliable results.
    // Hence 'BenefitsFrom' wording.
    static bool BenefitsFromBitmapScaling(wxWindow* win = NULL, double scale = 2.0);

    static bool     sm_hiDPIModeWindows;
    static bool     sm_useScaling;
    static double   sm_scaleEmulation;
    static int      sm_bitmapScaleMode;
    static int      sm_bitmapScaleThreshold;
    static bool     sm_bitmapChooseSmaller;
    static bool     sm_hqArtwork;
    static int      sm_standardDPI;
    static int      sm_retinaBitmapMode;
};

/** @class wxBitmapPack
    
    A set of bitmaps at different sizes and functions to help scale bitmaps for HiDPI
    displays.
 */

WX_DECLARE_OBJARRAY(wxBitmap, wxBundleBitmapArray);

class wxBitmapPackItem
{
public:
    enum { Type_Unknown = 0, Type_Bitmap = 1, Type_Art = 2, Type_Resource = 3, Type_File = 4, Type_Data = 5 };

    wxBitmapPackItem() { Init(); }
    wxBitmapPackItem(const wxBitmapPackItem& item) { Init(); Copy(item); }
    wxBitmapPackItem(const wxBitmap& bitmap);
    wxBitmapPackItem(const wxString& name, int t, const wxSize& sz) { Init(); m_type = t; m_name = name; m_size = sz; }
    wxBitmapPackItem(const unsigned char* data, int sz, const wxSize& bitmapSize) { Init(); m_size = bitmapSize; m_bitmapData = data; m_bitmapDataSize = sz; m_type = Type_Data; }

    void Init();
    void Copy(const wxBitmapPackItem& item);
    void operator=(const wxBitmapPackItem& item) { Copy(item); }

    const wxSize& GetSize() const { return m_size; }
    void SetSize(const wxSize& sz) { m_size = sz; }

    const wxBitmap& GetBitmap() const { return m_bitmap; }
    void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }

    int GetType() const { return m_type; }
    void SetType(int t) { m_type = t; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const unsigned char* GetBitmapData() const { return m_bitmapData; }
    void SetBitmapData(const unsigned char* data) { m_bitmapData = data; }

    int GetBitmapDataSize() const { return m_bitmapDataSize; }
    void SetBitmapDataSize(int sz) { m_bitmapDataSize = sz; }

    wxSize      m_size;
    wxString    m_name; // an art id, resource name or file name
    wxBitmap    m_bitmap;
    const unsigned char* m_bitmapData; // C PNG data: probably static, so don't delete!
    int         m_bitmapDataSize;
    int         m_type;
};

#define wxBITMAP_BUNDLE_ART(name, sz) wxBitmapPackItem(name, wxBitmapPackItem::Type_Art, sz)
#define wxBITMAP_BUNDLE_RESOURCE(name, sz) wxBitmapPackItem(name, wxBitmapPackItem::Type_Resource, sz)
#define wxBITMAP_BUNDLE_FILE(name, sz) wxBitmapPackItem(name, wxBitmapPackItem::Type_File, sz)
#define wxBITMAP_BUNDLE_PNG_DATA(name, sz) wxBitmapPackItem(name ## _png, sizeof(name ## _png), sz)

#define wxSIZE_16 wxSize(16,16)
#define wxSIZE_24 wxSize(24,24)
#define wxSIZE_32 wxSize(32,32)
#define wxSIZE_48 wxSize(48,48)
#define wxSIZE_64 wxSize(64,64)
#define wxSIZE_128 wxSize(128,128)

WX_DECLARE_OBJARRAY(wxBitmapPackItem, wxBitmapPackItemArray);

class wxBitmapPack
{
public:
    wxBitmapPack() {}
    wxBitmapPack(const wxBitmapPack& bundle) { Copy(bundle); }
    wxBitmapPack(const wxBitmap& bitmap) { AddBitmap(bitmap); }
    wxBitmapPack(const wxBitmap& bitmap1, const wxBitmap& bitmap2) { AddBitmap(bitmap1); AddBitmap(bitmap2); }
    wxBitmapPack(const wxBitmap& bitmap1, const wxBitmap& bitmap2, const wxBitmap& bitmap3) { AddBitmap(bitmap1); AddBitmap(bitmap2); AddBitmap(bitmap3); }
    wxBitmapPack(const wxBitmap& bitmap1, const wxBitmap& bitmap2, const wxBitmap& bitmap3, const wxBitmap& bitmap4) { AddBitmap(bitmap1); AddBitmap(bitmap2); AddBitmap(bitmap3); AddBitmap(bitmap4); }

    // Add by wxBitmapPackItem
    wxBitmapPack(const wxBitmapPackItem& bitmap1) { AddBitmap(bitmap1); }
    wxBitmapPack(const wxBitmapPackItem& bitmap1, const wxBitmapPackItem& bitmap2) { AddBitmap(bitmap1); AddBitmap(bitmap2); }
    wxBitmapPack(const wxBitmapPackItem& bitmap1, const wxBitmapPackItem& bitmap2, const wxBitmapPackItem& bitmap3) { AddBitmap(bitmap1); AddBitmap(bitmap2); AddBitmap(bitmap3); }
    wxBitmapPack(const wxBitmapPackItem& bitmap1, const wxBitmapPackItem& bitmap2, const wxBitmapPackItem& bitmap3, const wxBitmapPackItem& bitmap4) { AddBitmap(bitmap1); AddBitmap(bitmap2); AddBitmap(bitmap3); AddBitmap(bitmap4); }

    // Add by art/resource/file name and sizes
    wxBitmapPack(const wxString& resourceName, int type, int w1, int w2 = -1, int w3 = -1, int w4 = -1, int w5 = -1, int w6 = -1);
    wxBitmapPack(const wxString& bundleName, const wxString& resourceName, int type, int w1, int w2 = -1, int w3 = -1, int w4 = -1, int w5 = -1, int w6 = -1);

    wxBitmapPack(const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2 = wxDefaultSize, const wxSize& sz3 = wxDefaultSize, const wxSize& sz4 = wxDefaultSize, const wxSize& sz5 = wxDefaultSize, const wxSize& sz6 = wxDefaultSize);
    wxBitmapPack(const wxString& bundleName, const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2 = wxDefaultSize, const wxSize& sz3 = wxDefaultSize, const wxSize& sz4 = wxDefaultSize, const wxSize& sz5 = wxDefaultSize, const wxSize& sz6 = wxDefaultSize);

    void Add(const wxString& resourceName, int type, int w1, int w2 = -1, int w3 = -1, int w4 = -1, int w5 = -1, int w6 = -1);
    void Add(const wxString& bundleName, const wxString& resourceName, int type, int w1, int w2 = -1, int w3 = -1, int w4 = -1, int w5 = -1, int w6 = -1);

    void Add(const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2 = wxDefaultSize, const wxSize& sz3 = wxDefaultSize, const wxSize& sz4 = wxDefaultSize, const wxSize& sz5 = wxDefaultSize, const wxSize& sz6 = wxDefaultSize);
    void Add(const wxString& bundleName, const wxString& resourceName, int type, const wxSize& sz1, const wxSize& sz2 = wxDefaultSize, const wxSize& sz3 = wxDefaultSize, const wxSize& sz4 = wxDefaultSize, const wxSize& sz5 = wxDefaultSize, const wxSize& sz6 = wxDefaultSize);

    void Copy(const wxBitmapPack& bundle);
    void operator =(const wxBitmapPack& bundle) { Copy(bundle); }

    /// Adds a bitmap
    void AddBitmap(const wxBitmap& bitmap);

    /// Adds a bitmap by item
    void AddBitmap(const wxBitmapPackItem& item) { m_bitmaps.Add(item); }

    /// Gets the number of bitmaps
    size_t GetCount() const { return m_bitmaps.GetCount(); }

    /// Returns the item array
    wxBitmapPackItemArray& GetBitmaps() { return m_bitmaps; }
    const wxBitmapPackItemArray& GetBitmaps() const { return m_bitmaps; }

    /// Gets the item
    wxBitmapPackItem& GetItem(size_t i) { return m_bitmaps[i]; }
    const wxBitmapPackItem& GetItem(size_t i) const { return m_bitmaps[i]; }

    /// Finds a bitmap at this size
    int FindBitmap(const wxSize& sz) const;

    /// Finds or creates a bitmap at or near this size
    int FindOrCreateBitmapIndex(const wxSize& sz);

    /// Finds or creates a bitmap at or near this size
    wxBitmap FindOrCreateBitmap(const wxSize& sz);

    /// Gets the bitmap for the target size, scaled if window is passed, even if NULL.
    wxBitmap GetBitmap(const wxSize& sizeInDIP, wxWindow* win);
    wxBitmap GetBitmap(const wxSize& sizeInDIP);

    /// Gets the icon for the target size, scaled if window is present.
    wxIcon GetIcon(const wxSize& sizeInDIP, wxWindow* win);
    wxIcon GetIcon(const wxSize& sizeInDIP);

    /// Loads the bitmap from art, resource or file if necessary
    bool LoadIfNecessary(wxBitmapPackItem& item);

    /// Finds the largest bitmap
    int FindLargestBitmap() const;

    /// Finds the indexes of the nearest bitmaps with percentage difference from target
    bool FindNearestBitmaps(int targetWidth, int& smaller, int& smallerDiff, int& larger, int& largerDiff) const;

    /// Returns the index of a bitmap that matches the size and options,
    /// or -1 if no criteria matched (and therefore should use scaled size)
    int FindIndexOfNearestSize(const wxSize& targetSize) const;

    /// Gets the first bitmap, if any
    wxBitmap* GetFirstBitmap();

    /// Sorts in ascending order of width
    void Sort();

    /// Sorting helper
    static int CmpFunc(wxBitmapPackItem** bitmap1, wxBitmapPackItem** bitmap2);

    /// Returns the given bitmap
    wxBitmap& GetBitmap(size_t i);

    /// Set/get the bundle name
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// Set the bundle name and return the bundle
    wxBitmapPack& Name(const wxString& name) { SetName(name); return (*this); }

public:
    wxBitmapPackItemArray m_bitmaps;
    wxString    m_name;
};

// Further useful art ids

#define wxART_MOVE_UP                       wxART_MAKE_ART_ID(wxART_MOVE_UP)
#define wxART_MOVE_DOWN                     wxART_MAKE_ART_ID(wxART_MOVE_DOWN)
#define wxART_LEFT_ARROW                    wxART_MAKE_ART_ID(wxART_LEFT_ARROW)
#define wxART_RIGHT_ARROW                   wxART_MAKE_ART_ID(wxART_RIGHT_ARROW)
#define wxART_PRINT_PREVIEW                 wxART_MAKE_ART_ID(wxART_PRINT_PREVIEW)
#define wxART_PREFERENCES                   wxART_MAKE_ART_ID(wxART_PREFERENCES)
#define wxART_CONTEXT_HELP                  wxART_MAKE_ART_ID(wxART_CONTEXT_HELP)
#define wxART_EDIT_PROPERTIES               wxART_MAKE_ART_ID(wxART_EDIT_PROPERTIES)
#define wxART_CHECKBOX_CHECKED              wxART_MAKE_ART_ID(wxART_CHECKBOX_CHECKED)
#define wxART_CHECKBOX_UNCHECKED            wxART_MAKE_ART_ID(wxART_CHECKBOX_UNCHECKED)
#define wxART_CHECKBOX_CHECKED_DISABLED     wxART_MAKE_ART_ID(wxART_CHECKBOX_CHECKED_DISABLED)
#define wxART_CHECKBOX_UNCHECKED_DISABLED   wxART_MAKE_ART_ID(wxART_CHECKBOX_UNCHECKED_DISABLED)
#define wxART_RADIOBUTTON_CHECKED           wxART_MAKE_ART_ID(wxART_RADIOBUTTON_CHECKED)
#define wxART_RADIOBUTTON_UNCHECKED         wxART_MAKE_ART_ID(wxART_RADIOBUTTON_UNCHECKED)
#define wxART_SETTINGS                      wxART_PREFERENCES

#define wxART_MEDIA_PLAY        wxART_MAKE_ART_ID(wxART_MEDIA_PLAY)
#define wxART_MEDIA_STOP        wxART_MAKE_ART_ID(wxART_MEDIA_STOP)
#define wxART_MEDIA_PAUSE       wxART_MAKE_ART_ID(wxART_MEDIA_PAUSE)
#define wxART_MEDIA_PREVIOUS    wxART_MAKE_ART_ID(wxART_MEDIA_PREVIOUS)
#define wxART_MEDIA_NEXT        wxART_MAKE_ART_ID(wxART_MEDIA_NEXT)
#define wxART_MEDIA_PLAY        wxART_MAKE_ART_ID(wxART_MEDIA_PLAY)

#if !wxCHECK_VERSION(3,0,0)
#define wxART_PLUS              wxART_MAKE_ART_ID(wxART_PLUS)
#endif

// Extended to allow getting all paths on Windows
class wxStandardPathsEx: public wxStandardPaths
{
public:
    wxStandardPathsEx() {}
#ifdef __WXMSW__
    static wxString GetSystemDir(int id);
    static wxString GetProgramFilesDir();
#endif
};

// Search helper
class wxSearchCtrl;
class wxListSearchHelper
{
public:
    wxListSearchHelper() { Init(); }
    virtual ~wxListSearchHelper() {}

    void SetWindow(wxWindow* win) { m_window = win; }
    wxWindow* GetWindow() const { return m_window; }

    wxSearchCtrl* GetSearchCtrl() const { return m_searchCtrl; }
    void SetSearchCtrl(wxSearchCtrl* ctrl) { m_searchCtrl = ctrl; }
    
    void Init() { m_currentSearchIndex = -1; m_window = NULL; m_searchCtrl = NULL; m_searchResults.Clear(); }
    void Reset() { Init(); }
    void SetSearchResults(const wxArrayString& results, bool update = true);
    void ClearSearch() { m_currentSearchIndex = -1; m_searchResults.Clear(); }
    
    void Previous();
    void Next();
    void First();

    bool CanGoPrevious() const;
    bool CanGoNext() const;
    bool IsAtEnd() const;
    bool HasMatches() const { return m_searchResults.GetCount() > 0; }
    size_t GetMatchCount() const { return m_searchResults.GetCount(); }

    /// Performs the search with the current search text
    void Search();

    static int ToInt(const wxString& str) { return wxAtoi(str); }
    static wxString FromInt(int i) { wxString str; str << i; return str; }

    void OnUpdatePrevious(wxUpdateUIEvent& event);
    void OnUpdateNext(wxUpdateUIEvent& event);

    void OnTextEnter(wxCommandEvent& event);
    void OnTextUpdated(wxCommandEvent& event);
    
    virtual void PerformSearch(wxWindow* win, const wxString& text) = 0;
    virtual void HighlightMatch(wxWindow* win, const wxString& match) = 0;

public:    
    int             m_currentSearchIndex;
    wxArrayString   m_searchResults;
    wxWindow*       m_window;
    wxSearchCtrl*   m_searchCtrl;
};

// Enhanced notebook with extra features. In particular,
// live splitter updates are enabled.
class wxAuiNotebookEnh: public wxAuiNotebook
{
public:
    DECLARE_CLASS(wxAuiNotebookEnh)

    wxAuiNotebookEnh(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long flags = wxAUI_NB_DEFAULT_STYLE);

    bool IsSplit();
};

// Helps UI for string choice when we want to store it untranslated, and we
// also might change the strings over time so need to deal with obsolescence.
class wxPersistentStringChoiceHelper
{
public:
    wxPersistentStringChoiceHelper() { Init(); }
    wxPersistentStringChoiceHelper(const wxPersistentStringChoiceHelper& helper) { Copy(helper); }
    void Init() {}
    void Copy(const wxPersistentStringChoiceHelper& helper);
    void operator=(const wxPersistentStringChoiceHelper& helper) { Copy(helper); }

    /// Add an option
    void AddOption(const wxString& option, bool obsolete = false);

    /// Get all the translated strings for putting into a UI control, except for obsolete strings.
    wxArrayString GetTranslatedChoices() const;

    /// Gets the untranslated choice for the string or position in the list.
    /// Assumes translations have been used in the UI control.
    wxString GetUntranslatedChoice(const wxString& translatedChoice) const;
    wxString GetUntranslatedChoice(int pos) const;

    /// Gets a suitable translated choice to use as the initial setting, even
    /// if an obsolete choice was passed.
    wxString GetInitialChoice(const wxString& untranslatedChoice) const;
    int GetInitialChoiceIndex(const wxString& untranslatedChoice) const;

    /// Sets/gets the default option
    void SetUntranslatedDefaultOption(const wxString& untranslatedDefaultOption) { m_defaultOption = untranslatedDefaultOption; }
    wxString GetUntranslatedDefaultOption() const { return m_defaultOption; }

    /// Clears choices
    void Clear() { m_options.Clear(); m_obsolete.Clear(); }

    wxArrayString m_options;
    wxArrayInt    m_obsolete;

    wxString      m_defaultOption;
};

// A class for getting font files for a given font family
class wxFontFileEnumerator
{
public:
    enum { Normal, Bold, Italic, BoldItalic } ;

    wxFontFileEnumerator() {}
    virtual ~wxFontFileEnumerator() {}

    /// Available on this platform?
    static bool IsEnabled();

    /// Get the font files for the given family name, e.g. "Times New Roman". The files are
    /// places in filenames, with corresponding style names in fontStyles.
    static bool GetFontFiles(const wxString& fontName, wxArrayString& filenames, wxArrayInt& fontStyles);
};

// A class for managing transient and persistent status bar messages from different sources
class wxTimer;
class wxStatusBarHelper: public wxEvtHandler
{
    DECLARE_EVENT_TABLE()

public:
    wxStatusBarHelper() { Init(); }
    virtual ~wxStatusBarHelper();

    void Init();
    void Start();
    void Stop();

    void SetStatusBarPane(int idx) { m_statusBarPane = idx; }
    int GetStatusBarPane() const { return m_statusBarPane; }

    void SetFrame(wxFrame* frame) { m_frame = frame; }
    wxFrame* GetFrame() const { return m_frame; }

    /// How long a transient message will be shown for (minimum)
    int GetTransientMessageDelay() const { return m_transientMessageDelay; }
    void SetTransientMessageDelay(int t) { m_transientMessageDelay = t; }

    void SetTransientMessage(const wxString& msg);
    void SetPersistentMessage(const wxString& msg);

    const wxString& GetPersistentMessage() const { return m_persistentMessage; }

    void Notify(wxTimerEvent& event);

    wxTimer*    m_timer;
    int         m_statusBarPane;
    wxFrame*    m_frame;
    wxString    m_persistentMessage;
    int         m_transientMessageDelay;
};

// A modal menu helper

class wxModalMenu: public wxEvtHandler
{
    DECLARE_EVENT_TABLE()
public:

    wxModalMenu(wxWindow* win, wxMenu* menu);

    void OnCommand(wxCommandEvent& event)
    {
        m_cmd = event.GetId();
    }

    void SetCmd(int cmd) { m_cmd = cmd; }
    int GetCmd() const { return m_cmd; }

    int m_cmd;
    wxMenu* m_menu;
};

// To get optimum button size on Mac - avoid small variant if we have a small bitmap
class wxBitmapButtonEx: public wxBitmapButton
{
public:
    wxBitmapButtonEx(wxWindow* parent, wxWindowID id, const wxBitmap& bmp, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long flags = 0, const wxValidator& validator = wxDefaultValidator, const wxString& windowName = wxT("wxBitmapButtonEx"));
};

#endif
 // _UIUTILS_H_

