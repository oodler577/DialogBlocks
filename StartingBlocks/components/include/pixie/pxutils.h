/////////////////////////////////////////////////////////////////////////////
// Name:        pxutils.h
// Purpose:     Utility classes and functions
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxutils.h,v 1.6 2007/12/02 16:42:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMUTILS_H_
#define _PM_PMUTILS_H_

#include "wx/fontenum.h"
#include "wx/confbase.h"
#include "wx/valgen.h"
#include "wx/datstrm.h"
#include "wx/dynarray.h"

#include "pixie/pxdocview.h"

/*!
 * \file
 * \brief A file of utility functions and classes.
 */

#ifndef DOXYGEN_SKIP

class pxDocument;
class pxView;

class WXDLLEXPORT wxInputStream;
class WXDLLEXPORT wxOutputStream;
class WXDLLEXPORT wxTextOutputStream;
class WXDLLEXPORT wxFileInputStream;
class WXDLLEXPORT wxFileOutputStream;
class WXDLLEXPORT wxDataInputStream;
class WXDLLEXPORT wxDataOutputStream;
class WXDLLEXPORT wxSplitterWindow;
class WXDLLEXPORT wxVariant;
#endif

/// Returns the image type, or -1, determined from the extension.
int pxDetermineImageType(const wxString& filename);

// Returns the appropriate image extension
wxString pxDetermineImageExtension(int imageType);

/// Draws a sunken rectangle.
void pxDrawSunkenRect(wxDC& dc, const wxRect& rect);

/// Finds a tag in an HTML document.
wxString pxFindTag(wxString& str, const wxString& tag);

/// Finds a tag/attribute pair in an HTML document.
bool pxFindTagAttributeValue(const wxString& tag, const wxString& attributeName,
                             wxString& attributeValue);

/// Finds a matching tag/attribute pair in an HTML document.
wxString pxFindMatchingTag(wxString& htmlStr, const wxString& tag, const wxString& attributeName,
                             const wxString& attributeValue);

/// Removes newlines from a string.
void pxRemoveNewlines(wxString& str);

/// Finds a match insensitively.
int pxStringFindInsens(const wxString& source, const wxString& match);

/// Does source start with match?
bool pxStartsWith(const wxString& source, const wxString& match);

/// Can we paste from the browser?
bool pxCanPasteFromBrowser();

/// Paste from the browser.
bool pxPasteFromBrowser();

#ifdef __WXMSW__
/// Find the URL control used for Netscape (Windows only).
WXHWND pxFindNetscapeUrlCtrl();

/// Find the URL control used for Internet Explorer (Windows only).
WXHWND pxFindExplorerUrlCtrl();
#endif

/// Convert text to <BR> and <P> marked-up HTML.
void pxOutputTextAsHTML(wxTextOutputStream& stream, const wxString& text);

/// Convert text to HTML
wxString pxConvertToHTML(const wxString& text);

/// Given matchTags, check if it matches all or some of the tagsToSearch.
bool pxMatchTags(const wxArrayString& matchTags, const wxArrayString& tagsToSearch, int flags);

/// Convert a single character to an HTML equivalent.
wxString pxConvertCharacterToHTML(wxChar c);

// Find the absolute path where this application has been run from.
// argv0 is wxTheApp->argv[0]
// cwd is the current working directory (at startup)
// appVariableName is the name of a variable containing the directory for this app, e.g.
//   MYAPPDIR. This is used as a last resort. Or should it be a first resort?
// appName is e.g. StoryLines, which will be used to check if cwd is the
// path above the bundle, or not.
wxString pxFindAppPath(const wxString& argv0, const wxString& cwd, const wxString& appVariableName = wxEmptyString, const wxString& appName = wxEmptyString);

/// Adds a context-sensitive help button, for non-Windows platforms
void pxAddContextHelpButton(wxWindow* parent, wxSizer* sizer, int sizerFlags = wxALIGN_CENTRE|wxALL, int sizerBorder = 5);

/// Useful insertion operators for wxOutputStream.
wxOutputStream& operator <<(wxOutputStream&, const wxString& s);
wxOutputStream& operator <<(wxOutputStream&, const char c);
wxOutputStream& operator <<(wxOutputStream&, long l);

/*! Font enumerator class
 */

class pxFontEnumerator: public wxFontEnumerator
{
public:
    pxFontEnumerator() {}

    // Stop enumeration if FALSE is returned.
    // By default, the enumerator stores the facenames in a list for
    // retrieval via GetFacenames().
    virtual bool OnFacename(const wxString& facename);

    // Return the list of facenames.
    wxStringList& GetFacenames() { return (wxStringList&) m_faceNames; }
protected:
    wxStringList    m_faceNames;
};

/// View the given URL in an external browser.
bool pxViewHTMLFile(const wxString& url);

class pxDataInputStream: public wxDataInputStream
{
public:
#if wxUSE_UNICODE
    pxDataInputStream(wxInputStream& s, wxMBConv& conv = wxConvUTF8): wxDataInputStream(s, conv) {}
#else
    pxDataInputStream(wxInputStream& s): wxDataInputStream(s) {}
#endif
    ~pxDataInputStream(){}

    // Reads Unicode or ANSI string
    wxString ReadStringEx(bool fileIsUnicode);
};


// Types for document I/O
#define pxTYPE_UNKNOWN  0
#define pxTYPE_LONG     1
#define pxTYPE_DOUBLE   2
#define pxTYPE_STRING   3
#define pxTYPE_BOOL     4

/// Save an attribute name/value pair
bool pxSaveAttributeValue(const wxVariant& variant, wxConfigBase &cfg);
/// Load 
bool pxLoadAttributeValues(pxVariantArray& variantArray, wxConfigBase &cfg);

/// Read an attribute name/value pair
/// Returns FALSE if the attribute name "END" was encountered
bool pxReadAttributeValue(wxVariant& variant, pxDataInputStream& dataStream, bool fileIsUnicode = false, bool* succeeded = NULL);

/// Read an attribute name/value pair
/// Returns FALSE if the attribute name "END" was encountered
bool pxReadAttributeValue(wxVariant& variant, wxDataInputStream& dataStream);

/// Writes an attribute name/value pair
bool pxWriteAttributeValue(const wxVariant& variant, wxDataOutputStream& dataStream);

/// Write end of attributes marker
bool pxWriteAttributeEnd(wxDataOutputStream& dataStream);

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool pxBufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size);

// Copy file to stream
bool pxCopyFileToStream(wxOutputStream& stream, const wxString& filename);

// Copy stream to new file
bool pxCopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size);

// Allocate and read from stream as a block of memory
unsigned char* pxReadBlock(wxInputStream& stream, size_t size);
unsigned char* pxReadBlock(const wxString& filename, size_t size);

// Write memory block to stream
bool pxWriteBlock(wxOutputStream& stream, unsigned char* block, size_t size);

// Write memory block to file
bool pxWriteBlock(const wxString& filename, unsigned char* block, size_t size);

/// A class for storing binary data
class pxBinaryStorage
{
public:
    pxBinaryStorage() { Init(); }
    virtual ~pxBinaryStorage() { delete[] m_data; }

    pxBinaryStorage(const pxBinaryStorage& storage) { Copy(storage); }

    void operator=(const pxBinaryStorage& storage) { Copy(storage); }
    void Copy(const pxBinaryStorage& storage);
    void Clear();

    // Write to a stream
    bool Write(wxOutputStream& stream) const;
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    // Read from a stream
    bool Read(wxInputStream& stream);
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Allocate and read from stream as a block of memory
    static unsigned char* ReadBlock(wxInputStream& stream, size_t size);

    // Write memory block to stream
    static bool WriteBlock(wxOutputStream& stream, unsigned char* block, size_t size);

    bool IsOk() const { return m_data != NULL; }

    void Init() { m_data = NULL; m_dataSize = 0; }

    unsigned char*  m_data;
    int             m_dataSize;
};

/*
 * Stores information about an image, in binary in-memory form
 */

class pxImageBlock: public wxObject
{
public:
    pxImageBlock();
    pxImageBlock(const pxImageBlock& block);
    ~pxImageBlock();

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
    void Copy(const pxImageBlock& block);

    // Load a wxImage from the block
    bool LoadFile(wxImage& image);

//// Operators
    void operator=(const pxImageBlock& block);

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

/// Encode image data as base 64. It should be the image data as stored on disk.
/// The return value must be deleted by the calling function after use.
wxChar* pxEncodeImageBase64( unsigned char* input, size_t in_len );

/// Encode image data as base 64. The return value must be deleted by the calling function after use.
wxChar* pxEncodeImageBase64(const wxString& filename);

/*!
 * Class for initialising config values if they're
 * not already present.
 */

class WXDLLEXPORT wxConfigBase;

class wxConfigInit
{
public:
    wxConfigInit(wxConfigBase* config) { m_config = config; }

    /// Initialise if entry not found.
    void Init(const wxString& path, long value);

    /// Initialise if entry not found.
    void Init(const wxString& path, int value);

    /// Initialise if entry not found.
    void Init(const wxString& path, bool value);

    /// Initialise if entry not found.
    void Init(const wxString& path, const wxString& value);

    /// Initialise if entry not found.
    void Init(const wxString& path, const wxChar* value) { Init(path, wxString(value)); }

private:
    wxConfigBase*   m_config;
};

/*!
 * A window used to wrap controls that are pages of notebooks,
 * because of a bug in wxGTK
 */

class pxWrapperPanel: public wxPanel
{
public:
    pxWrapperPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxBORDER_NONE);
    ~pxWrapperPanel();

    void OnSize(wxSizeEvent& event);

    void SetChild(wxWindow* child) { m_child = child; }
    wxWindow* GetChild() const { return m_child; }

protected:
    wxWindow* m_child;

    DECLARE_EVENT_TABLE()
};

/*!
 * pxIntValidator is a special validator that only allows numbers to be entered.
 * The differance with wxTextValidator is that this class saves the value in a int, not a string.
 */
class pxIntValidator: public wxGenericValidator
{
public:
    pxIntValidator(int* val);
    pxIntValidator(const pxIntValidator& copyFrom);

    virtual wxObject *Clone() const;
    virtual bool Validate(wxWindow *parent);

    void OnChar(wxKeyEvent& event);
private:
    DECLARE_EVENT_TABLE()
};

/// Convert a colour to a 6-digit hex string
wxString pxColourToHexString(const wxColour &col);

/// Covert a 6-char hex string or color name string into a colour object. 
/// If it fails to convert the string to a colour it will return black.
wxColour pxStringToColour(const wxString &String);

/// Invoke app for file type
/// Eventually we should allow the user to select an app.
bool pxInvokeAppForFile(const wxString& filename);

#ifdef __WXMSW__
/// Try to retrieve the title and description from a web page
/// we've just visited with IE.
bool pxGetWebPageInfo(const wxString& url, wxString& title, wxString& description);
#endif

/// Returns the native path for a file URL
wxString pxURLToNativePath( const wxString& url );

/// Returns the file URL for a native path
wxString pxNativePathToURL( const wxString& path );

/// Is read-only?
bool pxIsReadOnly(const wxString& filename);

/// Notify modules that the file is read-only
bool pxNotifyReadOnly(pxProject* project, const wxString& filename);

/// Create a temporary file that sets the umask correctly
wxString pxCreateTempFileName(const wxString& prefix, const wxString& originalFilename = wxEmptyString);

// Create stream, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the stream:
// it will have been deleted.
bool pxSafelyCreateFileOutputStream(wxFileOutputStream** stream, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
class wxFFile;
bool pxSafelyCreateFile(wxFFile** file, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

class wxFile;
bool pxSafelyCreateFile(wxFile** file, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

// Copy temp filename to target filename prompting if the rename/copy failed.
// If backupFilename was non-empty, it will first be deleted before the copy if it
// exists, and the old targetFilename will be copied to backupFilename before
// targetFilename is overwritten.
bool pxSafelyCopyFile(const wxString& tempFilename, const wxString& targetFilename, const wxString& backupFilename = wxEmptyString, bool leaveBackup = true, wxWindow* parent = NULL);

#define pxREAD_TEXT_NONE                    0x00
#define pxREAD_TEXT_TRY_ENCODINGS_SILENTLY  0x01

/// Read the text from a file to a string
bool pxReadText(const wxString& filename, wxString& str, const wxString& encoding = wxEmptyString, int options = pxREAD_TEXT_NONE);

/// Do the encoding conversion on a raw buffer (e.g. read from a file); if
/// the data couldn't be encoded, try some fallbacks. Returns false only
/// if no encoding was found.
bool pxDoEncodingConversion(char* buf, int len, const wxString& encoding, wxString& str, const wxString& filename, int options = pxREAD_TEXT_NONE);

/// Get an appropriate control border style
wxBorder pxGetControlBorderStyle();

/// Get the MIME type for the image type
wxString pxGetImageMimeType(int imageType);

/// Intelligent strip extension: don't strip before a separator,
/// and don't strip if the 'extension' is different from the passed extension
/// that we expect - can be comma-separated list.
bool pxStripExtension(wxString& path, const wxString& validExtensions = wxEmptyString);

// Works around a Windows problem whereby tree controls don't have correct foreground colour
// on Windows XP/7 if custom colours have been set. No longer necessary as have fixed it in wxMSW (locally).
//void pxApplyCustomForegroundColour(wxWindow* ctrl);

#ifdef __WXMSW__
/*
http://codeguru.earthweb.com/shell/gettingshortcuts.shtml

I saw Michael Taupitz's idea of creating Links (shortcuts) and I
realized that there are many times when we stumble across a link
in command prompt mode and we have no idea what this .lnk file points to.

Here's a function I wrote which returns the Target and Arguments of a .lnk
file in a wxString. Hope you find it helpful.
*/

wxString pxGetShortcutTarget(const wxString& LinkFileName);
#endif

WX_DEFINE_ARRAY_PTR(wxMenu*, wxMenuPtrArray);

/**
    @class pxMenuChanger

    Helps to manage a series of dynamic menus, that replace a single
    menu in a menubar.
  */

class pxMenuChanger
{
public:
    pxMenuChanger() { Init(); }
    virtual ~pxMenuChanger();

    /// Initialisation
    void Init();

    /// Add a menu
    void AddMenu(const wxString& key, const wxString& label, wxMenu* menu);

    /// Remove a menu by key
    bool RemoveMenu(const wxString& key);

    /// Find the menu index by key
    int FindMenuByKey(const wxString& key) const;

    /// Find the menu index by label
    int FindMenuByLabel(const wxString& label) const;

    /// Is this menu known to us?
    bool HasMenu(wxMenu* menu) const;

    /// Get the menu pointer by key
    wxMenu* GetMenu(const wxString& key) const;

    /// Delete all menus except the currently active one, which will be deleted with the menubar
    void Clear();

    /// Switch menu according to the provided key. If a matching key is not
    /// found, the fallback will be used, if not -1.
    bool SwitchMenu(const wxString& key, int fallback = 0);

    /// The menubar
    wxMenuBar* GetMenuBar() const { return m_menuBar; }
    void SetMenuBar(wxMenuBar* menuBar) { m_menuBar = menuBar; }

    /// The position for the dynamic menu
    int GetMenuPosition() const { return m_menuPosition; }
    void SetMenuPosition(int pos) { m_menuPosition = pos; }

    /// Get the currently active menu
    wxMenu* GetActiveMenu() const;

    /// The number of items
    int GetCount() const { return (int) m_menus.GetCount(); }

    /// Get the menu array
    wxMenuPtrArray& GetMenus() { return m_menus; }

    /// Get the key array
    wxArrayString& GetKeys() { return m_keys; }

    /// Get the label array
    wxArrayString& GetLabels() { return m_labels; }

protected:
    wxMenuPtrArray  m_menus;
    wxArrayString   m_keys; // e.g. class name
    wxArrayString   m_labels; // e.g. _("&File")
    int             m_menuPosition;
    wxMenuBar*      m_menuBar;
};

// Suppress focus
class pxFocusSuppressor
{
public:
    pxFocusSuppressor()
    {
        sm_suppressFocusCount ++;
    }
    ~pxFocusSuppressor()
    {
        sm_suppressFocusCount --;
    }

    static bool SuppressFocus() { return sm_suppressFocusCount > 0; }

    static int sm_suppressFocusCount;
};

/**
    @class pxSerialisationHelper

    Helps serialise documents to and from files, in particular to implement
    Undo/Redo.
  */

class pxSerialisationHelper
{
public:
    pxSerialisationHelper() { }

    /// Serialises a document to a file
    static bool Serialise(pxProject* project, pxDocument* doc, const wxString& filename);

    /// Unserialises a document from a file
    static bool Unserialise(pxProject* project, pxDocument* doc, const wxString& filename);

    /// Serialises a hierarchy of documents to a file
    static bool SerialiseDocuments(pxProject* project, pxDocument* doc, const wxString& filename);

    /// Unserialises a file to a hierarchy of documents
    static pxDocument* UnserialiseDocuments(pxProject* project, const wxString& filename);

    /// Writes a header for a document
    static bool WriteHeader(pxProject* project, pxDocument* doc, wxOutputStream& stream);

    /// Reads the header for a document
    static bool ReadHeader(pxProject* project, wxInputStream& stream, pxVariantArray& attributes);

    /// Creates a file name and serialises to it, returning the file name
    static wxString SaveAndSerialise(pxProject* project, pxDocument* doc);

    /// Flatten a hierarchy of documents
    static void Flatten(pxDocument* doc, pxDocumentPtrArray& docs);

    /// Ensure the document is saved in the project, recursively
    static bool SaveToProject(pxProject* project, pxDocument* doc);

    /// Schedule for deletion and set the project pointer to NULL for subsequent deletion,
    /// recursively.
    static bool PrepareForDeletion(pxProject* project, pxDocument* doc);
};

#endif
  // _PM_PMUTILS_H_

