/////////////////////////////////////////////////////////////////////////////
// Name:        pmutils.h
// Purpose:     Utility classes and functions
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmutils.h,v 1.6 2007/12/02 16:42:51 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMUTILS_H_
#define _PM_PMUTILS_H_

#include "wx/fontenum.h"
#include "wx/confbase.h"
#include "wx/valgen.h"
#include "wx/datstrm.h"

#include "guide/pmdocview.h"

/*!
 * \file
 * \brief A file of utility functions and classes.
 */

#ifndef DOXYGEN_SKIP

class pmDocument;
class pmView;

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
int pmDetermineImageType(const wxString& filename);

// Returns the appropriate image extension
wxString pmDetermineImageExtension(int imageType);

/// Draws a sunken rectangle.
void pmDrawSunkenRect(wxDC& dc, const wxRect& rect);

/// Finds a tag in an HTML document.
wxString pmFindTag(wxString& str, const wxString& tag);

/// Finds a tag/attribute pair in an HTML document.
bool pmFindTagAttributeValue(const wxString& tag, const wxString& attributeName,
                             wxString& attributeValue);

/// Finds a matching tag/attribute pair in an HTML document.
wxString pmFindMatchingTag(wxString& htmlStr, const wxString& tag, const wxString& attributeName,
                             const wxString& attributeValue);

/// Removes newlines from a string.
void pmRemoveNewlines(wxString& str);

/// Finds a match insensitively.
int pmStringFindInsens(const wxString& source, const wxString& match);

/// Does source start with match?
bool pmStartsWith(const wxString& source, const wxString& match);

/// Can we paste from the browser?
bool pmCanPasteFromBrowser();

/// Paste from the browser.
bool pmPasteFromBrowser();

#ifdef __WXMSW__
/// Find the URL control used for Netscape (Windows only).
WXHWND pmFindNetscapeUrlCtrl();

/// Find the URL control used for Internet Explorer (Windows only).
WXHWND pmFindExplorerUrlCtrl();
#endif

/// Convert text to <BR> and <P> marked-up HTML.
void pmOutputTextAsHTML(wxTextOutputStream& stream, const wxString& text);

/// Convert a single character to an HTML equivalent.
wxString pmConvertCharacterToHTML(wxChar c);

// Find the absolute path where this application has been run from.
// argv0 is wxTheApp->argv[0]
// cwd is the current working directory (at startup)
// appVariableName is the name of a variable containing the directory for this app, e.g.
//   MYAPPDIR. This is used as a last resort. Or should it be a first resort?
// appName is e.g. StoryLines, which will be used to check if cwd is the
// path above the bundle, or not.
wxString pmFindAppPath(const wxString& argv0, const wxString& cwd, const wxString& appVariableName = wxEmptyString, const wxString& appName = wxEmptyString);

/// Adds a context-sensitive help button, for non-Windows platforms
void pmAddContextHelpButton(wxWindow* parent, wxSizer* sizer, int sizerFlags = wxALIGN_CENTRE|wxALL, int sizerBorder = 5);

/// Useful insertion operators for wxOutputStream.
wxOutputStream& operator <<(wxOutputStream&, const wxString& s);
wxOutputStream& operator <<(wxOutputStream&, const char c);
wxOutputStream& operator <<(wxOutputStream&, long l);

/*! Font enumerator class
 */

class pmFontEnumerator: public wxFontEnumerator
{
public:
    pmFontEnumerator() {}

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
bool pmViewHTMLFile(const wxString& url);

class pmDataInputStream: public wxDataInputStream
{
public:
#if wxUSE_UNICODE
    pmDataInputStream(wxInputStream& s, wxMBConv& conv = wxConvUTF8): wxDataInputStream(s, conv) {}
#else
    pmDataInputStream(wxInputStream& s): wxDataInputStream(s) {}
#endif
    ~pmDataInputStream(){}

    // Reads Unicode or ANSI string
    wxString ReadStringEx(bool fileIsUnicode);
};


// Types for document I/O
#define pmTYPE_UNKNOWN  0
#define pmTYPE_LONG     1
#define pmTYPE_DOUBLE   2
#define pmTYPE_STRING   3
#define pmTYPE_BOOL     4

/// Save an attribute name/value pair
bool pmSaveAttributeValue(const wxVariant& variant, wxConfigBase &cfg);
/// Load 
bool pmLoadAttributeValues(pmVariantArray& variantArray, wxConfigBase &cfg);

/// Read an attribute name/value pair
/// Returns FALSE if the attribute name "END" was encountered
bool pmReadAttributeValue(wxVariant& variant, pmDataInputStream& dataStream, bool fileIsUnicode = false);

/// Writes an attribute name/value pair
bool pmWriteAttributeValue(const wxVariant& variant, wxDataOutputStream& dataStream);

/// Write end of attributes marker
bool pmWriteAttributeEnd(wxDataOutputStream& dataStream);

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool pmBufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size);

// Copy file to stream
bool pmCopyFileToStream(wxOutputStream& stream, const wxString& filename);

// Copy stream to new file
bool pmCopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size);

// Allocate and read from stream as a block of memory
unsigned char* pmReadBlock(wxInputStream& stream, size_t size);
unsigned char* pmReadBlock(const wxString& filename, size_t size);

// Write memory block to stream
bool pmWriteBlock(wxOutputStream& stream, unsigned char* block, size_t size);

// Write memory block to file
bool pmWriteBlock(const wxString& filename, unsigned char* block, size_t size);

/*
 * Stores information about an image, in binary in-memory form
 */

class pmImageBlock: public wxObject
{
public:
    pmImageBlock();
    pmImageBlock(const pmImageBlock& block);
    ~pmImageBlock();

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
    void Copy(const pmImageBlock& block);

    // Load a wxImage from the block
    bool LoadFile(wxImage& image);

//// Operators
    void operator=(const pmImageBlock& block);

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
wxChar* pmEncodeImageBase64( unsigned char* input, size_t in_len );

/// Encode image data as base 64. The return value must be deleted by the calling function after use.
wxChar* pmEncodeImageBase64(const wxString& filename);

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

private:
    wxConfigBase*   m_config;
};

/*!
 * A window used to wrap controls that are pages of notebooks,
 * because of a bug in wxGTK
 */

class pmWrapperPanel: public wxPanel
{
public:
    pmWrapperPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxBORDER_NONE);
    ~pmWrapperPanel();

    void OnSize(wxSizeEvent& event);

    void SetChild(wxWindow* child) { m_child = child; }
    wxWindow* GetChild() const { return m_child; }

protected:
    wxWindow* m_child;

    DECLARE_EVENT_TABLE()
};

/*!
 * pmIntValidator is a special validator that only allows numbers to be entered.
 * The differance with wxTextValidator is that this class saves the value in a int, not a string.
 */
class pmIntValidator: public wxGenericValidator
{
public:
    pmIntValidator(int* val);
    pmIntValidator(const pmIntValidator& copyFrom);

    virtual wxObject *Clone() const;
    virtual bool Validate(wxWindow *parent);

    void OnChar(wxKeyEvent& event);
private:
    DECLARE_EVENT_TABLE()
};

/// Convert a colour to a 6-digit hex string
wxString pmColourToHexString(const wxColour &col);

/// Covert a 6-char hex string or color name string into a colour object. 
/// If it fails to convert the string to a colour it will return black.
wxColour pmStringToColour(const wxString &String);

/// Invoke app for file type
/// Eventually we should allow the user to select an app.
bool pmInvokeAppForFile(const wxString& filename);

#ifdef __WXMSW__
/// Try to retrieve the title and description from a web page
/// we've just visited with IE.
bool pmGetWebPageInfo(const wxString& url, wxString& title, wxString& description);
#endif

/// Returns the native path for a file URL
wxString pmURLToNativePath( const wxString& url );

/// Returns the file URL for a native path
wxString pmNativePathToURL( const wxString& path );

/// Is read-only?
bool pmIsReadOnly(const wxString& filename);

/// Notify modules that the file is read-only
bool pmNotifyReadOnly(pmProject* project, const wxString& filename);

/// Create a temporary file that sets the umask correctly
wxString pmCreateTempFileName(const wxString& prefix, const wxString& originalFilename = wxEmptyString);

// Create stream, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the stream:
// it will have been deleted.
bool pmSafelyCreateFileOutputStream(wxFileOutputStream** stream, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

// Create file, prompting for a retry, and if failing, returning false.
// If it returns false, there is no need for the app to delete the file:
// it will have been deleted.
class wxFFile;
bool pmSafelyCreateFile(wxFFile** file, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

class wxFile;
bool pmSafelyCreateFile(wxFile** file, const wxString& filename, wxWindow* parent = NULL, const wxString& msg = wxEmptyString, const wxString& title = wxEmptyString);

// Copy temp filename to target filename prompting if the rename/copy failed.
// If backupFilename was non-empty, it will first be deleted before the copy if it
// exists, and the old targetFilename will be copied to backupFilename before
// targetFilename is overwritten.
bool pmSafelyCopyFile(const wxString& tempFilename, const wxString& targetFilename, const wxString& backupFilename = wxEmptyString, bool leaveBackup = true, wxWindow* parent = NULL);

#define pmREAD_TEXT_NONE                    0x00
#define pmREAD_TEXT_TRY_ENCODINGS_SILENTLY  0x01

/// Read the text from a file to a string
bool pmReadText(const wxString& filename, wxString& str, const wxString& encoding = wxEmptyString, int options = pmREAD_TEXT_NONE);

/// Do the encoding conversion on a raw buffer (e.g. read from a file); if
/// the data couldn't be encoded, try some fallbacks. Returns false only
/// if no encoding was found.
bool pmDoEncodingConversion(char* buf, int len, const wxString& encoding, wxString& str, const wxString& filename, int options = pmREAD_TEXT_NONE);

/// Get an appropriate control border style
wxBorder pmGetControlBorderStyle();

/// Get the MIME type for the image type
wxString pmGetImageMimeType(int imageType);

/// Intelligent strip extension: don't strip before a separator,
/// and don't strip if the 'extension' is different from the passed extension
/// that we expect - can be comma-separated list.
bool pmStripExtension(wxString& path, const wxString& validExtensions = wxEmptyString);

// Apply theme colours if necessary, where appropriate for non-modal windows
void pmApplyThemeColours(wxWindow* win);

#endif
  // _PM_PMUTILS_H_

