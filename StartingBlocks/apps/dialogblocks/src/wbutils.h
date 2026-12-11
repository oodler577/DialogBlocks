/////////////////////////////////////////////////////////////////////////////
// Name:        wbutils.h
// Purpose:     Utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-19
// RCS-ID:      $Id: wbutils.h,v 1.36 2008/01/14 13:43:31 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_HEUTILS_H_
#define _WB_HEUTILS_H_

#include "wx/html/htmlfilt.h"
#include "wx/html/htmlwin.h"
#include "wx/fontenum.h"
#include "wx/artprov.h"
#include "wx/txtstrm.h"
#include "symbols.h"

class WXDLLEXPORT wxImage;
class WXDLLEXPORT wxNotebook;
class WXDLLEXPORT wxInputStream;
class WXDLLEXPORT wxOutputStream;
class WXDLLEXPORT wxFileInputStream;
class WXDLLEXPORT wxFileOutputStream;
class WXDLLEXPORT wxDataInputStream;
class WXDLLEXPORT wxDataOutputStream;
class WXDLLEXPORT wxSplitterWindow;
class WXDLLEXPORT wxVariant;
class pmProject;

// Newline
#ifdef __WXMSW__
#define wbNEWLINE wxT("\r\n")
#elif defined(__WXMAC__)
#define wbNEWLINE wxT("\n")
#else
#define wbNEWLINE wxT("\n")
#endif

// Add a "Ctrl+" to "Alt+" accelerator on some platforms to
// prevent clash with top-level menus
wxString wbPrependCtrlAccel(const wxString& accel);

#if 0
#ifdef __WXMSW__
#define wxNEWLINE wxT("\r\n")
#else
#define wxNEWLINE wxT("\n")
#endif
#endif

// Returns the image type, or -1, determined from the extension.
int heDetermineImageType(const wxString& filename);

// Returns the image type string for the given type id
wxString heGetImageTypeString(int imageType);

// Returns TRUE if pt is wholly contained within rect
bool hePtInRect(const wxRect& rect, const wxPoint& pt);

// Returns TRUE if rect2 is wholly contained within rect1
bool heWhollyContains(const wxRect& rect1, const wxRect& rect2);

// Calculate the area that contains both rectangles
wxRect heCombineRectangles(const wxRect& rect1, const wxRect& rect2);

// Convert a colour to a 6-digit hex string
wxString heColourToHexString(const wxColour& col);

// Convert 6-digit hex string to a colour
wxColour heHexStringToColour(const wxString& hex);

// Get the given system colour, if recognised
wxColour wbGetSystemColour(const wxString& name);

// Convert a wxFont to a string
wxString heFontToString(const wxFont& font);

// Convert a string to a wxFont
wxFont heStringToFont(const wxString& str);

// Strips whitespace from beginning and/or end
#define heSTRIP_START 1
#define heSTRIP_END   2
#define heSTRIP_BOTH  3
wxString heStripWhitespace(const wxString& str, int stripKind = heSTRIP_BOTH, bool onlyNewlines = FALSE);

// Strip trailing path seperator, if there is one
wxString wbStripTrailingSeparator(const wxString& path);

// Match 'matchText' against 'matchAgainst', optionally constraining to
// whole-word only.
bool heMatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly);

// Get the index of the given named wxNotebook page
#if !wxCHECK_VERSION(2,5,4)
#ifndef wxBookCtrlBase
#define wxBookCtrlBase wxBookCtrl
#define wxBC_DEFAULT 0
#endif
#else
class WXDLLEXPORT wxBookCtrlBase;
#endif

// Get the index of the given named wxNotebook page
int wbFindNotebookPage(wxBookCtrlBase* notebook, const wxString& name);

#if wxCHECK_VERSION(2,7,2)
class WXDLLIMPEXP_AUI wxAuiNotebook;
int wbFindNotebookPage(wxAuiNotebook* notebook, const wxString& name);
#endif

// Get the index of the page, by window
int wbFindNotebookPage(wxBookCtrlBase* notebook, wxWindow* window);

#if wxCHECK_VERSION(2,7,2)
int wbFindNotebookPage(wxAuiNotebook* notebook, wxWindow* window);
#endif

// Get selected wxNotebook page
wxWindow* wbNotebookGetSelectedPage(wxBookCtrlBase* notebook);

// Special processing since wxNotebook doesn't define RTTI properly
wxBookCtrlBase* wbCastToBookCtrlBase(wxWindow* window);

// Find the first ancestor that's a notebook
wxNotebook* wbFindNotebookAncestor(wxWindow* win);

// Find the first ancestor that's an AUI notebook
wxAuiNotebook* wbFindAuiNotebookAncestor(wxWindow* win);

// View the given URL
bool heViewHTMLFile(const wxString& url);

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool heBufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size);

// Copy file to stream
bool heCopyFileToStream(wxOutputStream& stream, const wxString& filename);

// Copy stream to new file
bool heCopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size);

// Allocate and read from stream as a block of memory
unsigned char* heReadBlock(wxInputStream& stream, size_t size);
unsigned char* heReadBlock(const wxString& filename, size_t size);

// Write memory block to stream
bool heWriteBlock(wxOutputStream& stream, unsigned char* block, size_t size);

// Write memory block to file
bool heWriteBlock(const wxString& filename, unsigned char* block, size_t size);

class WXDLLEXPORT wxListCtrl;

// Select the given item
void wxListCtrlSelectItem(wxListCtrl& listCtrl, long sel, bool deselectOther = TRUE);

// Find the selection
long wxListCtrlGetSelection(wxListCtrl& listCtrl);

// Find which column the cursor is on
int wxListCtrlFindColumn(wxListCtrl& listCtrl, int noCols, int x);

#if 0

/*
 * Stores information about an image, in binary in-memory form
 */

class wxImageBlock: public wxObject
{
public:
    wxImageBlock();
    wxImageBlock(const wxImageBlock& block);
    ~wxImageBlock();

    void Init();

    // Load the original image into a memory block.
    // If the image is not a JPEG, we must convert it into a JPEG
    // to conserve space.
    // If it's not a JPEG we can make use of 'image', already scaled, so we don't have to
    // load the image a 2nd time.
    virtual bool MakeImageBlock(const wxString& filename, int imageType, wxImage& image, bool convertToJPEG = TRUE);

    // Make an image block from the wxImage in the given
    // format.
    virtual bool MakeImageBlock(wxImage& image, int imageType, int quality = 80);

    // Load from a stream
    virtual bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    // Write to the stream
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    // Copy from 'block'
    void Copy(const wxImageBlock& block);

    // Load a wxImage from the block
    bool LoadFile(wxImage& image);

//// Operators
    void operator=(const wxImageBlock& block);

//// Accessors
/*
    void SetFilename(const wxString& filename) { m_imageFilename = filename; }
    wxString GetFilename() const { return m_imageFilename; }
*/

    unsigned char* GetData() const { return m_data; }
    size_t GetDataSize() const { return m_dataSize; }
    int GetImageType() const { return m_imageType; }

    void SetData(unsigned char* image) { m_data = image; }
    void SetDataSize(size_t size) { m_dataSize = size; }
    void SetImageType(int imageType) { m_imageType = imageType; }

protected:
    // The filename for the image
    //wxString            m_imageFilename;

    // Size in bytes of the image stored.
    // This is in the raw, original form such as a JPEG file.
    unsigned char*      m_data;
    size_t              m_dataSize;
    int                 m_imageType; // wxWin type id
};
#endif

// Keep an association using two lists.
// The first provides keys for the second.

// Find an object in list2 that corresponds to obj1 in list1,
// NULL if no assocation.
wxObject* heFindAssociation(const wxList& list1, const wxList& list2, wxObject* obj1);

// Find an object in list1 that corresponds to obj2 in list2,
// NULL if no assocation.
wxObject* heFindReverseAssociation(const wxList& list1, const wxList& list2, wxObject* obj2);

// Add obj1 to list1 and obj2 to list2.
void heAddAssociation(wxList& list1, wxList& list2, wxObject* obj1, wxObject* obj2);

// Calculate the number of hours, minutes, seconds represented
// by this millisecond value.
bool heCalculateHMS(long ms, long& hours, long& mins, long& secs);

// Copy pointers
void heCopyList(wxList& from, wxList& to);

// Format a string to a list of strings that fit in the given box.
// Interpret %n and 10 or 13 as a new line.

#define heFORMAT_TEXT_ALIGN_LEFT    1
#define heFORMAT_TEXT_ALIGN_RIGHT   2
#define heFORMAT_TEXT_ALIGN_HCENTRE 4
#define heFORMAT_TEXT_ALIGN_TOP     8
#define heFORMAT_TEXT_ALIGN_BOTTOM  16
#define heFORMAT_TEXT_ALIGN_VCENTRE 32

bool heFormatText(wxDC& dc, const wxString& text, const wxRect& rect,
                  int style = heFORMAT_TEXT_ALIGN_LEFT|heFORMAT_TEXT_ALIGN_TOP);

// Split or unsplit a splitter window.
void heSplitUnsplitWindow(wxSplitterWindow* splitter, bool splitVertically,
                          wxWindow* win1, wxWindow* win2,
                          bool show1, bool show2, int& splitterSize);

wxString wxGetTempDir();

// Find the absolute path where this application has been run from.
// argv0 is wxTheApp->argv[0]
// cwd is the current working directory (at startup)
// appVariableName is the name of a variable containing the directory for this app, e.g.
//   MYAPPDIR. This is used as a last resort. Or should it be a first resort?
wxString heFindAppPath(const wxString& argv0, const wxString& cwd, const wxString& appVariableName = wxEmptyString);

// Adds a context-sensitive help button, for non-Windows platforms
void heAddContextHelpButton(wxWindow* parent, wxSizer* sizer, int sizerFlags = wxALIGN_CENTRE|wxALL, int sizerBorder = 5);

// Reduce flicker
void heSetMenuLabelOptimally(wxUpdateUIEvent& event, int id, const wxString& label);

// Get selected wxNotebook page
wxWindow* heNotebookGetSelectedPage(wxNotebook* notebook);

// Font enumerator
class heFontEnumerator: public wxFontEnumerator
{
public:
    heFontEnumerator() {};

    // Stop enumeration if FALSE is returned.
    // By default, the enumerator stores the facenames in a list for
    // retrieval via GetFacenames().
    virtual bool OnFacename(const wxString& facename);

    // Return the list of facenames.
    wxStringList& GetFacenames() { return (wxStringList&) m_faceNames; }
protected:
    wxStringList    m_faceNames;
};

/// Convert filename to valid XPM name
wxString wbConvertFilenameToXPMName(const wxString& filename);

/// Convert filename to valid generated data C++ name
wxString wbConvertFilenameToCPPDataName(const wxString& filename);

/// Does the filename have this extension?
bool heHasExtension(const wxString& filename, const wxString& ext);

/// Extract a file from the zip file into the given destination file.
bool heCopyFromZip(const wxString& filespec, const wxString& destFile);

/// Truncate filename by subtracting dir, if a is at the start of
/// b. If not, return FALSE. Remove extension optionally.
bool heTruncateFilename(const wxString& dir, wxString& filename, bool removeExtension);

// A window used to wrap controls that are pages of notebooks,
// because of a bug in wxGTK
class heWrapperPanel: public wxPanel
{
public:
    heWrapperPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxBORDER_NONE);
    ~heWrapperPanel();

    void OnSize(wxSizeEvent& event);

    void SetChild(wxWindow* child) { m_child = child; }
    wxWindow* GetChild() const { return m_child; }

protected:
    wxWindow* m_child;

    DECLARE_EVENT_TABLE()
};

/// Set the help and tooltip text
void wbSetHelpText(wxWindow* parent, wxWindowID id,
                   const wxString& helpText, const wxString& toolTipText = wxEmptyString);

/// If wbTextFileType_Native, return the appropriate type.
wbTextFileType wbResolveTextFileType(wbTextFileType textFileType);

/// Returns the file type for the given project (raw, unresolved)
wbTextFileType wbGetTextFileType(pmProject* project);

/// Apply file type to string, with a view to then writing the string as binary.
void wbApplyTextFileType(wxString& str, wbTextFileType textFileType);

/// Read the text from a file to a string
bool wbReadText(const wxString& filename, wxString& str, const wxString& encoding = wxEmptyString);

/// Write the text from a string to a file
bool wbWriteText(const wxString& filename, const wxString& str, pmProject* project = NULL, const wxString& encoding = wxEmptyString,
                 bool checkContentEquality = false);

/// Do the encoding conversion on a raw buffer (e.g. read from a file); if
/// the data couldn't be encoded, try some fallbacks. Returns false only
/// if no encoding was found.
bool wbDoEncodingConversion(char* buf, int len, const wxString& encoding, wxString& str, const wxString& filename);

/// Create a temporary file that sets the umask correctly
wxString wbCreateTempFileName(const wxString& prefix, const wxString& originalFilename = wxEmptyString);

/// Check for small screen
bool wbHasSmallScreen(int smallerThan = 600);

/// Code generation with tab translation
class wbDialogModuleClientData;
class wbDialogModule;
class wbCodeGen
{
public:
    wbCodeGen(wxString& str, wbDialogModuleClientData* clientData = NULL);
    wbCodeGen(wxString& str, pmProject* project);

    void WriteString(const wxString& s);
    void WriteLong(long l);

    wbCodeGen& operator<<(const wxString& s);
    wbCodeGen& operator<<(long l);

private:
    wxString*                   m_string;
    wbDialogModuleClientData*   m_clientData;
};

/// Replace the tabs according to project settings
void wbReplaceTabs(wxString& str, wbDialogModuleClientData* clientData);
void wbReplaceTabs(wxString& str, pmProject* project);

/// Convert elements to HTML.
void wbConvertTextToHTML(wxString& str, bool convertUnderscores= true);
wxString wbTextToHTML(const wxString& str, bool convertUnderscores = true);

/// Returns the file URL for a native path
wxString wxNativePathToURL( const wxString& path );

/// Add a blank line, but not if we already have 2 in a row
void wbAddBlankLine(wxString& str);

/// Parses a member variable definition of the form:
/// name|type|defaultValue
bool wbParseMemberVariable(const wxString& var, wxString& varName,
                           wxString& varDefaultValue, wxString& varType,
                           wxString& varRootName, int& accessType, bool& useDataClass, wxString& comment);

/// Parses an event handler definition of the form:
/// event-name|function-name|action|action-argument|className
bool wbParseEventHandler(const wxString& eventHandlerSpec, wxString& eventHandlerName,
                           wxString& eventHandlerFunctionName,
                           wxString& action,
                           wxString& actionArg,
                           wxString& className);

/// Makes an event handler definition of the form:
/// event-name|function-name|action|action-argument|className
wxString wbMakeEventHandler(const wxString& eventHandlerName,
                           const wxString& eventHandlerFunctionName,
                           const wxString& action,
                           const wxString& actionArg,
                           const wxString& className);

/// Parses an image specification of the form image.ext[#xpm_variablename][$alias]
wxString wbParseImageSpecification(const wxString& spec, wxString& xpmVariableName, wxString& alias);

/// Gets an array of strings that must be delete[]ed
wxString* wbGetStringArray(const wxArrayString& arr);

/// Parses a string of the form art-id, art-client, [size]
bool wbParseArtIds(const wxString& str, wxArtID& id, wxArtClient& client, wxSize* size = NULL);

/// Apply tooltips recursively
class wbProxy;
void wbApplyTooltips(wbProxy* proxy);

/// Add string to array if not duplicate and not empty
void wbAddNonDuplicateString(wxArrayString& arr, const wxString& str);

/*!
 * Event actions
 */

#define wbACTION_NONE                           0
#define wbACTION_SHOW_WINDOW                    1
#define wbACTION_SHOW_UNIQUE_WINDOW             2
#define wbACTION_DESTROY_WINDOW                 3
#define wbACTION_MESSAGE                        4
#define wbACTION_HELP                           5

#define wbACTION_STR_NONE                       wxT("NONE")
#define wbACTION_STR_SHOW_WINDOW                wxT("SHOWWINDOW")
#define wbACTION_STR_SHOW_UNIQUE_WINDOW         wxT("SHOWUNIQUEWINDOW")
#define wbACTION_STR_DESTROY_WINDOW             wxT("DESTROYWINDOW")
#define wbACTION_STR_MESSAGE                    wxT("SHOWMESSAGE")
#define wbACTION_STR_HELP                       wxT("SHOWHELP")

// Convert action id to string
wxString wbActionIntToString(int i);

// Convert action string to int
int wbActionStringToInt(const wxString& str);

// Use tooltips?
bool wbUseToolTips() ;

// Make a decent name out of the identifier
wxString wbMakeIdentifierName(const wxString& name);

// Returns true if the string contains mixed case
bool wbHasMixedCase(const wxString& s);

// Split a delimited series of paths into an array of strings
bool wbSplitPaths(const wxString& paths, const wxString& sep, wxArrayString& arr);

// Combine array into delimited string
bool wbCombinePaths(const wxArrayString& arr, wxString& paths, const wxString& sep);

// Is read-only?
bool wbIsReadOnly(const wxString& filename);

// Set/get ability to ignore read-only files
bool wbGetIgnoreReadOnly();
bool wbSetIgnoreReadOnly(bool overwrite);

// If read-only, try executing a DialogBlocks command, then check if it's
// still read-only.
bool wbTryToMakeWriteable(const wxString& filename, pmProject* project = NULL);

// WinXP themes enabled?
bool wxWinXPThemesEnabled() ;

// Set specified window to ancestor notebook theme colour
void wxSetWindowToNotebookColour(wxWindow* win);

// Escape spaces
void wbEscapePathSpaces(wxString& path);

// Make a string out of a list
wxString wbArrayToString(const wxArrayString& arr, const wxString& sep = wxT("|"));

// Make a list out of a string
wxArrayString wbStringToArray(const wxString& str, const wxString& sep = wxT("|"));

// Get a suitable directory for putting documents by default
wxString wbGetDocumentDirectory();

// Get the application data directory for the current user
wxString wbGetUserAppDataDirectory(const wxString& appName = wxEmptyString);

// Get the colour from user and return it. Also allows a caption.
wxColour wxGetColourFromUserEx(wxWindow *parent = (wxWindow *)NULL,
                    const wxColour& colInit = wxNullColour, const wxString& caption = wxEmptyString);

// Get a string from an int
wxString wbStringToInt(int i);

// Get the extension of the filename
wxString wbGetExtension(const wxString& filename);

// Get a <BODY> string with colours set to appropriate system foreground and background
// colours
wxString wbGetSystemColoursBodyTag(wxSystemColour backgroundIndex = wxSYS_COLOUR_WINDOW, wxSystemColour textIndex = wxSYS_COLOUR_WINDOWTEXT);

// Get a suitable top-level parent window given a subwindow
wxWindow* wbGetParentWindow(wxWindow* win);

// Formats a double for C++ output, defeating locale
wxString wbFormatDouble(double n);

#if !wxCHECK_VERSION(2,5,2)

// ----------------------------------------------------------------------------
// Helper functions for stock items handling:
// ----------------------------------------------------------------------------

// Returns true if the ID is in the list of recognized stock actions
bool wxIsStockID(wxWindowID id);

// Returns true of the label is empty or label of a stock button with
// given ID
bool wxIsStockLabel(wxWindowID id, const wxString& label);

// Returns label that should be used for given stock UI element (e.g. "&OK"
// for wxSTOCK_OK):
wxString wxGetStockLabel(wxWindowID id);

// New identifiers
enum {
#if !wxCHECK_VERSION(2,5,1)
    wxID_PREFERENCES = 5019,

    wxID_DELETE = 5037,
    wxID_REPLACE,
    wxID_REPLACE_ALL,
    wxID_PROPERTIES,
#endif

    wxID_ADD = 5118,
    wxID_REMOVE,

    wxID_UP,
    wxID_DOWN,
    wxID_HOME,
    wxID_REFRESH,
    wxID_STOP,
    wxID_INDEX,

    wxID_BOLD,
    wxID_ITALIC,
    wxID_JUSTIFY_CENTER,
    wxID_JUSTIFY_FILL,
    wxID_JUSTIFY_RIGHT,
    wxID_JUSTIFY_LEFT,
    wxID_UNDERLINE,
    wxID_INDENT,
    wxID_UNINDENT,
    wxID_ZOOM_100,
    wxID_ZOOM_FIT,
    wxID_ZOOM_IN,
    wxID_ZOOM_OUT,
    wxID_UNDELETE,
    wxID_REVERT_TO_SAVED,
};

#else
#include "wx/stockitem.h"
#endif

#ifdef __WXMSW__
int wxKillAllChildren(long pid, wxSignal sig = wxSIGTERM, wxKillError *krc = NULL);
#endif

class wxTextInputStreamEx: public wxTextInputStream
{
public:
#if wxUSE_UNICODE
    wxTextInputStreamEx(wxInputStream& s,
                      const wxString &sep=wxT(" \t"),
                      const wxMBConv& conv = wxConvAuto());
#else
    wxTextInputStreamEx(wxInputStream& s, const wxString &sep=wxT(" \t"));
#endif
    ~wxTextInputStreamEx();

    wxString ReadLine();
    wxChar   GetChar() { wxChar c = NextChar(); return (wxChar)(c != wxEOT ? c : 0); }

    wxChar NextChar();   // this should be used instead of GetC() because of Unicode issues
};

/*!
 * wbGenericBookCtrl
 * A class that contains either a wxAuiNotebook or a wxBookCtrlBase
 */

class wbGenericNotebook
{
public:
    wbGenericNotebook(wxBookCtrlBase* bookctrl) { Init(); m_bookctrl = bookctrl; }
    wbGenericNotebook(wxAuiNotebook* auiNotebook) { Init(); m_auiNotebook = auiNotebook; }

    void Init() { m_bookctrl = NULL; m_auiNotebook = NULL; }

    bool IsAuiNotebook() const { return m_auiNotebook != NULL; }

    // operator wxWindow* () const { return m_bookctrl ? (wxWindow*) m_bookctrl : (wxWindow*) m_auiNotebook; }

    wxWindow* GetWindow() const { return m_bookctrl ? (wxWindow*) m_bookctrl : (wxWindow*) m_auiNotebook; }
    wxBookCtrlBase* GetBookCtrl() const { return m_bookctrl; }
    wxAuiNotebook* GetAuiNotebook() const { return m_auiNotebook; }

    bool AddPage(wxWindow* window, const wxString& name, bool sel = false) { return m_bookctrl ? m_bookctrl->AddPage(window, name, sel) : m_auiNotebook->AddPage(window, name, sel); }
    wxWindow* GetPage(int page) const { return m_bookctrl ? m_bookctrl->GetPage(page) : m_auiNotebook->GetPage(page); }
    int GetSelection() const { return m_bookctrl ? m_bookctrl->GetSelection() : m_auiNotebook->GetSelection(); }
    void SetSelection(int sel) { if (m_bookctrl) m_bookctrl->SetSelection(sel); else m_auiNotebook->SetSelection(sel); }

protected:
    wxBookCtrlBase* m_bookctrl;
    wxAuiNotebook*  m_auiNotebook;
};

/*!
 * wbHtmlWindow
 * An HTML window control border style and correct font sizes
 */

class wbHtmlWindow: public wxHtmlWindow
{
public:
    wbHtmlWindow(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& sz = wxDefaultSize, long style = wxHW_DEFAULT_STYLE);

};

/// Get an appropriate control border style
wxBorder wbGetControlBorderStyle();

// Execute the command.
// 1. If HTML file, call heViewHTMLFile.
// 2. If there's an extension and an associated
//    application, run the app + document.
// 3. If the application exists, run the application.
bool wbExecuteFile(const wxString& command, const wxString& specificErrorMessage = wxEmptyString);

bool wbContainsCharacters(const wxString& target, const wxString& chars);
bool wbIsValidClass(const wxString& target);

/// A better conversion of pixels to dialog units by rounding to the nearest unit
wxPoint wbMorePreciseConvertPixelsToDialog(wxWindow* win, const wxPoint& pt);
wxSize wbMorePreciseConvertPixelsToDialog(wxWindow* win, const wxSize& sz);

#endif
    // _WB_HEUTILS_H_
