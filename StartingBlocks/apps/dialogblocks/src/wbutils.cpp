/////////////////////////////////////////////////////////////////////////////
// Name:        wbutils.cpp
// Purpose:     Utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-19
// RCS-ID:      $Id: wbutils.cpp,v 1.65 2008/01/14 13:43:31 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/image.h"
#include "wx/notebook.h"
#include "wx/splitter.h"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/file.h"
#include "wx/filename.h"
#include "wx/ffile.h"
#include "wx/listctrl.h"
#include "wx/tokenzr.h"
#include "wx/process.h"
#include "wx/mimetype.h"
#include "wx/variant.h"
#include "wx/cshelp.h"
#include "wx/cmdline.h"
#include "wx/textfile.h"
#include "wx/html/htmlwin.h"
#include "wx/stdpaths.h"
#include "wx/colordlg.h"
#include "wx/settings.h"

#include "guide/pmdocview.h"
#include "guide/pmproject.h"
#include "guide/pmprojman.h"
#include "guide/pmproject.h"

#include "wbproxy.h"
#include "dialogblocks.h"
#include "wbmodule.h"
#include "anthemionutils.h"

#if wbUSE_CUSTOM_COMMANDS
#include "wbcustomcommand.h"
#endif

#include <math.h>

#include "uiutils/uiutils.h"
#include "fileutils/fileutils.h"

#ifdef __WXMSW__
#include <windows.h>
#include "wx/msw/winundef.h"
#include "wx/msw/uxtheme.h"
#include "wx/msw/private.h"

// For access
#include <io.h>

// For wxKillAllChildren
#include <tlhelp32.h>

#endif

#ifdef __UNIX__
// For access
#include <unistd.h>
#include  <sys/stat.h>
#endif

#if wxCHECK_VERSION(2,7,2)
#include "wx/aui/auibook.h"
#endif

#include "wbutils.h"
#include "fileutils/fileutils.h"

// Returns the image type, or -1, determined from the extension.
int heDetermineImageType(const wxString& filename)
{
    wxString path, name, ext;

    wxFileName::SplitPath(filename, & path, & name, & ext);

    ext.MakeLower();
    if (ext == wxT("jpg") || ext == wxT("jpeg"))
        return wxBITMAP_TYPE_JPEG;
    else if (ext == wxT("gif"))
        return wxBITMAP_TYPE_GIF;
    else if (ext == wxT("bmp"))
        return wxBITMAP_TYPE_BMP;
    else if (ext == wxT("png"))
        return wxBITMAP_TYPE_PNG;
    else if (ext == wxT("pcx"))
        return wxBITMAP_TYPE_PCX;
    else if (ext == wxT("xpm"))
        return wxBITMAP_TYPE_XPM;
    else if (ext == wxT("xbm"))
        return wxBITMAP_TYPE_XBM;
    else if (ext == wxT("ico"))
        return wxBITMAP_TYPE_ICO;
    else if (ext == wxT("tif") || ext == wxT("tiff"))
        return wxBITMAP_TYPE_TIF;
    else
        return -1;
}

// Returns the image type string for the given type id
wxString heGetImageTypeString(int imageType)
{
    switch (imageType)
    {
    case wxBITMAP_TYPE_JPEG:
        return wxT("wxBITMAP_TYPE_JPEG");
    case wxBITMAP_TYPE_BMP:
        return wxT("wxBITMAP_TYPE_BMP");
    case wxBITMAP_TYPE_PNG:
        return wxT("wxBITMAP_TYPE_PNG");
    case wxBITMAP_TYPE_PCX:
        return wxT("wxBITMAP_TYPE_PCX");
    case wxBITMAP_TYPE_XPM:
        return wxT("wxBITMAP_TYPE_XPM");
    case wxBITMAP_TYPE_GIF:
        return wxT("wxBITMAP_TYPE_GIF");
    case wxBITMAP_TYPE_TIF:
        return wxT("wxBITMAP_TYPE_TIF");
    case wxBITMAP_TYPE_ICO:
        return wxT("wxBITMAP_TYPE_ICO");
    case wxBITMAP_TYPE_ICO_RESOURCE:
        return wxT("wxBITMAP_TYPE_ICO_RESOURCE");
    case wxBITMAP_TYPE_CUR:
        return wxT("wxBITMAP_TYPE_CUR");
    case wxBITMAP_TYPE_CUR_RESOURCE:
        return wxT("wxBITMAP_TYPE_CUR_RESOURCE");
    }
    return wxEmptyString;
}

/// Convert filename to valid XPM (C++) name
wxString wbConvertFilenameToXPMName(const wxString& filename)
{
    wxString absoluteXpmFilename = filename;
    if (heDetermineImageType(filename) != wxBITMAP_TYPE_XPM)
    {
        FileUtilities::StripExtension(absoluteXpmFilename);
        absoluteXpmFilename += wxT(".xpm");
    }

    if (wxFileExists(absoluteXpmFilename))
    {
        wxTextFile textFile;
        if (textFile.Open(absoluteXpmFilename))
        {
            size_t i;
            for (i = 0; i < textFile.GetLineCount(); i++)
            {
                wxString line(textFile[i]);
                if ((line.Find(wxT("char *")) != wxNOT_FOUND) && (line.Find(wxT("[")) != wxNOT_FOUND))
                {
                    wxString name(line.AfterFirst(wxT('*')));
                    name = name.BeforeFirst(wxT('['));
                    if (name.Find(wxT(" ")) != wxNOT_FOUND)
                        name = name.AfterFirst(wxT(' '));

                    return name;
                }
            }
        }
    }

    wxString str(wxFileNameFromPath(filename));
    FileUtilities::StripExtension(str);
    str += wxT("_xpm");
    
    str.Replace(wxT(" "), wxT("_"));
    str.Replace(wxT("-"), wxT("_"));
    
    return str;
}

/// Convert filename to valid generated data C++ name
wxString wbConvertFilenameToCPPDataName(const wxString& filename)
{
#if 0
    wxString absoluteFilename = filename;

    if (wxFileExists(absoluteFilename))
    {
        wxTextFile textFile;
        if (textFile.Open(absoluteFilename))
        {
            size_t i;
            for (i = 0; i < textFile.GetLineCount(); i++)
            {
                wxString line(textFile[i]);
                if ((line.Find(wxT("char *")) != wxNOT_FOUND) && (line.Find(wxT("[")) != wxNOT_FOUND))
                {
                    wxString name(line.AfterFirst(wxT('*')));
                    name = name.BeforeFirst(wxT('['));
                    if (name.Find(wxT(" ")) != wxNOT_FOUND)
                        name = name.AfterFirst(wxT(' '));

                    return name;
                }
            }
        }
    }
#endif

    wxString str(wxFileNameFromPath(filename));

    size_t i;
    for (i = 0; i < str.Length(); i++)
    {
        if (!wxIsalnum(str[i]))
            str[i] = wxT('_');
    }
        
    return str;
}



// Returns TRUE if pt is wholly contained within rect
bool hePtInRect(const wxRect& rect, const wxPoint& pt)
{
    return (pt.x >= rect.GetLeft() && pt.x <= rect.GetRight() &&
        pt.y >= rect.GetTop() && pt.y <= rect.GetBottom()) ;
}

// Returns TRUE if rect2 is wholly contained within rect1
bool heWhollyContains(const wxRect& rect1, const wxRect& rect2)
{
    // Check if all 4 corners are contained within the rectangle
    wxPoint pt1(rect2.GetLeft(), rect2.GetTop());
    wxPoint pt2(rect2.GetRight(), rect2.GetTop());
    wxPoint pt3(rect2.GetRight(), rect2.GetBottom());
    wxPoint pt4(rect2.GetLeft(), rect2.GetBottom());

    return hePtInRect(rect1, pt1) && hePtInRect(rect1, pt2) && 
        hePtInRect(rect1, pt3) && hePtInRect(rect1, pt4) ;
}

// Calculate the area that contains both rectangles
wxRect heCombineRectangles(const wxRect& rect1, const wxRect& rect2)
{
    wxRect rect;

    int right1 = rect1.GetRight();
    int bottom1 = rect1.GetBottom();
    int right2 = rect2.GetRight();
    int bottom2 = rect2.GetBottom();
    
    wxPoint topLeft = wxPoint(wxMin(rect1.x, rect2.x), wxMin(rect1.y, rect2.y));
    wxPoint bottomRight = wxPoint(wxMax(right1, right2), wxMax(bottom1, bottom2));
    
    rect.x = topLeft.x; rect.y = topLeft.y;
    rect.SetRight(bottomRight.x);
    rect.SetBottom(bottomRight.y);

    return rect;
}

// Convert a colour to a 6-digit hex string
wxString heColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}

// Convert 6-digit hex string to a colour
wxColour heHexStringToColour(const wxString& hex)
{
    unsigned int r = 0;
    unsigned int g = 0;
    unsigned int b = 0;
    r = wxHexToDec(hex.Mid(0, 2));
    g = wxHexToDec(hex.Mid(2, 2));
    b = wxHexToDec(hex.Mid(4, 2));

    return wxColour(r, g, b);
}

// Get the given system colour, if recognised
wxColour wbGetSystemColour(const wxString& name)
{
    if (!name.empty())
    {
        #define SYSCLR(clr) \
            if (name == _T(#clr)) return wxSystemSettings::GetColour(clr);
        SYSCLR(wxSYS_COLOUR_SCROLLBAR)
        SYSCLR(wxSYS_COLOUR_BACKGROUND)
        SYSCLR(wxSYS_COLOUR_DESKTOP)
        SYSCLR(wxSYS_COLOUR_ACTIVECAPTION)
        SYSCLR(wxSYS_COLOUR_INACTIVECAPTION)
        SYSCLR(wxSYS_COLOUR_MENU)
        SYSCLR(wxSYS_COLOUR_WINDOW)
        SYSCLR(wxSYS_COLOUR_WINDOWFRAME)
        SYSCLR(wxSYS_COLOUR_MENUTEXT)
        SYSCLR(wxSYS_COLOUR_WINDOWTEXT)
        SYSCLR(wxSYS_COLOUR_CAPTIONTEXT)
        SYSCLR(wxSYS_COLOUR_ACTIVEBORDER)
        SYSCLR(wxSYS_COLOUR_INACTIVEBORDER)
        SYSCLR(wxSYS_COLOUR_APPWORKSPACE)
        SYSCLR(wxSYS_COLOUR_HIGHLIGHT)
        SYSCLR(wxSYS_COLOUR_HIGHLIGHTTEXT)
        SYSCLR(wxSYS_COLOUR_BTNFACE)
        SYSCLR(wxSYS_COLOUR_3DFACE)
        SYSCLR(wxSYS_COLOUR_BTNSHADOW)
        SYSCLR(wxSYS_COLOUR_3DSHADOW)
        SYSCLR(wxSYS_COLOUR_GRAYTEXT)
        SYSCLR(wxSYS_COLOUR_BTNTEXT)
        SYSCLR(wxSYS_COLOUR_INACTIVECAPTIONTEXT)
        SYSCLR(wxSYS_COLOUR_BTNHIGHLIGHT)
        SYSCLR(wxSYS_COLOUR_BTNHILIGHT)
        SYSCLR(wxSYS_COLOUR_3DHIGHLIGHT)
        SYSCLR(wxSYS_COLOUR_3DHILIGHT)
        SYSCLR(wxSYS_COLOUR_3DDKSHADOW)
        SYSCLR(wxSYS_COLOUR_3DLIGHT)
        SYSCLR(wxSYS_COLOUR_INFOTEXT)
        SYSCLR(wxSYS_COLOUR_INFOBK)
        SYSCLR(wxSYS_COLOUR_LISTBOX)
        SYSCLR(wxSYS_COLOUR_HOTLIGHT)
        SYSCLR(wxSYS_COLOUR_GRADIENTACTIVECAPTION)
        SYSCLR(wxSYS_COLOUR_GRADIENTINACTIVECAPTION)
        SYSCLR(wxSYS_COLOUR_MENUHILIGHT)
        SYSCLR(wxSYS_COLOUR_MENUBAR)
        #undef SYSCLR
    }

    return wxNullColour;
}

// Convert a wxFont to a string
wxString heFontToString(const wxFont& font)
{
    wxString str;
    str.Printf(wxT("%d,%d,%d,%d,%d,%s"), (int) font.GetPointSize(),
        (int) font.GetFamily(), (int) font.GetStyle(), (int) font.GetWeight(),
        (int) font.GetUnderlined(), font.GetFaceName().c_str());

    return str;
}

// Convert a string to a wxFont
wxFont heStringToFont(const wxString& str)
{
    long pointSize = 12;
    long family = wxFONTFAMILY_SWISS;
    long style = wxFONTSTYLE_NORMAL;
    long weight = wxFONTWEIGHT_NORMAL;
    long underlined = 0;
    wxString facename(wxT(""));

    wxStringTokenizer tkz(str, wxT(","));
    int i = 0;
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();

        if (i == 0)
        {
            token.ToLong( & pointSize);
#if defined(__WXGTK__) || defined(__WXMAC__)
            if (pointSize < 8)
                pointSize = 8;
            if (pointSize == 9)
                pointSize = 10;
#endif            
        }
        else if (i == 1)
            token.ToLong( & family);
        else if (i == 2)
            token.ToLong( & style);
        else if (i == 3)
            token.ToLong( & weight);
        else if (i == 4)
            token.ToLong( & underlined);
        else if (i == 5)
        {
            facename = token;
#if defined(__WXGTK__)
            if (facename == wxT("Arial"))
                facename = wxT("helvetica");
#endif
        }
        i ++;

    }
    return wxFont(pointSize, (wxFontFamily) family, (wxFontStyle) style, (wxFontWeight) weight, (underlined != 0), facename);
}


// Get the index of the given named wxNotebook page
int wbFindNotebookPage(wxNotebook* notebook, const wxString& name)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (name == notebook->GetPageText(i))
            return i;
    return -1;
}

#if wxCHECK_VERSION(2,7,2)
int wbFindNotebookPage(wxAuiNotebook* notebook, const wxString& name)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (name == notebook->GetPageText(i))
            return i;
    return -1;
}
#endif

// Get the index of the page, by window
int wbFindNotebookPage(wxBookCtrlBase* notebook, wxWindow* window)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (window == notebook->GetPage(i))
            return i;
    return -1;
}

#if wxCHECK_VERSION(2,7,2)
int wbFindNotebookPage(wxAuiNotebook* notebook, wxWindow* window)
{
    size_t i;
    for (i = 0; i < (size_t) notebook->GetPageCount(); i++)
        if (window == notebook->GetPage(i))
            return i;
    return -1;
}
#endif

// Get selected wxNotebook page
wxWindow* wbNotebookGetSelectedPage(wxBookCtrlBase* notebook)
{
    int sel = notebook->GetSelection();
    if (sel > -1)
    {
        return notebook->GetPage(sel);
    }
    return NULL;
}

// Find the first ancestor that's a notebook
wxNotebook* wbFindNotebookAncestor(wxWindow* win)
{
    wxWindow* p = win;
    while (p && !p->IsKindOf(CLASSINFO(wxNotebook)))
        p = p->GetParent();
    return wxDynamicCast(p, wxNotebook);
}

// Find the first ancestor that's an AUI notebook
wxAuiNotebook* wbFindAuiNotebookAncestor(wxWindow* win)
{
    wxWindow* p = win;
    while (p && !p->IsKindOf(CLASSINFO(wxAuiNotebook)))
        p = p->GetParent();
    return wxDynamicCast(p, wxAuiNotebook);
}


/*
 * View an HTML file
 */

bool heViewHTMLFile(const wxString& url)
{
    return UIUtilities::ViewHTMLFile(url);
}

//// File/stream utility functions

// Copy a fixed size of data from an input stream to an output stream,
// using a buffer to speed it up.
bool heBufferedCopy(wxInputStream& inStream, wxOutputStream& outStream, size_t size)
{
    static unsigned char buf[1024];
    size_t bytesLeft = size;

    while (bytesLeft > 0)
    {
        size_t bytesToRead = wxMin((size_t) 1024, bytesLeft);

        inStream.Read((void*) buf, bytesToRead);
        outStream.Write((void*) buf, bytesToRead);

        bytesLeft -= bytesToRead;
    }

    return TRUE;
}

// Copy file to stream
bool heCopyFileToStream(wxOutputStream& stream, const wxString& filename)
{
    wxFile file;
    if (!file.Open(filename))
        return FALSE;

    size_t size = (size_t) file.Length();
    file.Close();

    wxFileInputStream inStream(filename);
    if (!inStream.Ok())
        return FALSE;

    return heBufferedCopy(inStream, stream, size);
}

// Copy stream to new file
bool heCopyStreamToFile(wxInputStream& stream, const wxString& filename, size_t size)
{
    wxFileOutputStream outStream(filename);
    if (!outStream.Ok())
        return FALSE;

    return heBufferedCopy(stream, outStream, size);
}

// Allocate and read from stream as a block of memory
unsigned char* heReadBlock(wxInputStream& stream, size_t size)
{
    unsigned char* block = new unsigned char[size];
    if (!block)
        return NULL;

    stream.Read(block, size);

    return block;
}

unsigned char* heReadBlock(const wxString& filename, size_t size)
{
    wxFileInputStream stream(filename);
    if (!stream.Ok())
        return NULL;

    return heReadBlock(stream, size);
}

// Write memory block to stream
bool heWriteBlock(wxOutputStream& stream, unsigned char* block, size_t size)
{
    stream.Write((void*) block, size);
    return stream.IsOk();

}

// Write memory block to file
bool heWriteBlock(const wxString& filename, unsigned char* block, size_t size)
{
    wxFileOutputStream outStream(filename);
    if (!outStream.Ok())
        return FALSE;

    return heWriteBlock(outStream, block, size);
}

#if 0

/*
 * Stores information about an image, in binary in-memory form
 */

wxImageBlock::wxImageBlock()
{
    Init();
}

wxImageBlock::wxImageBlock(const wxImageBlock& block)
{
    Init();
    Copy(block);
}

wxImageBlock::~wxImageBlock()
{
    if (m_data)
    {
        delete[] m_data;
    }
}

void wxImageBlock::Init()
{
    m_data = NULL;
    m_dataSize = 0;
    m_imageType = -1;
}

// Load the original image into a memory block.
// If the image is not a JPEG, we must convert it into a JPEG
// to conserve space.
// If it's not a JPEG we can make use of 'image', already scaled, so we don't have to
// load the image a 2nd time.

bool wxImageBlock::MakeImageBlock(const wxString& filename, int imageType, wxImage& image, bool convertToJPEG)
{
    m_imageType = imageType;

    wxString filenameToRead(filename);
    bool removeFile = FALSE;

    if (imageType == -1)
        return FALSE; // Could not determine image type

    if ((imageType != wxBITMAP_TYPE_JPEG) && convertToJPEG)
    {
        wxString tempFile;
        bool success = wxGetTempFileName(_("image"), tempFile) ;

        wxASSERT(success);

        if (!success)
            return FALSE;

        image.SaveFile(tempFile, wxBITMAP_TYPE_JPEG);
        filenameToRead = tempFile;
        removeFile = TRUE;

        m_imageType = wxBITMAP_TYPE_JPEG;
    }
    wxFile file;
    if (!file.Open(filenameToRead))
        return FALSE;

    m_dataSize = (size_t) file.Length();
    file.Close();

    if (m_data)
        delete[] m_data;
    m_data = heReadBlock(filenameToRead, m_dataSize);

    if (removeFile)
        wxRemoveFile(filenameToRead);

    return (m_data != NULL);
}

// Make an image block from the wxImage in the given
// format.
bool wxImageBlock::MakeImageBlock(wxImage& image, int imageType, int quality)
{
    m_imageType = imageType;
    image.SetOption(wxT("quality"), quality);

    wxString filename;

    if (imageType == -1)
        return FALSE; // Could not determine image type

    wxString tempFile;
    bool success = wxGetTempFileName(_("image"), filename) ;
    
    wxASSERT(success);

    if (!success)
        return FALSE;
    
    if (!image.SaveFile(tempFile, m_imageType))
    {
        if (wxFileExists(filename))
            wxRemoveFile(filename);
        return FALSE;
    }

    wxFile file;
    if (!file.Open(filename))
        return FALSE;

    m_dataSize = (size_t) file.Length();
    file.Close();

    if (m_data)
        delete[] m_data;
    m_data = heReadBlock(filename, m_dataSize);

    wxRemoveFile(filename);

    return (m_data != NULL);
}


// Load from a stream. Format:
// (1) Image Type
// (2) Image block size
// (3) Image block
bool wxImageBlock::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    if (m_data)
        delete[] m_data;
    m_data = NULL;

    //wxUint32 blockSize;
    int blockSize;

    dataStream >> m_imageType;
    //    dataStream >> (wxUint32) blockSize;
    dataStream >> blockSize;

    m_dataSize = blockSize;     
    m_data = heReadBlock(stream, blockSize);

    return (m_data != NULL);
}

// Write to the stream
bool wxImageBlock::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    dataStream << m_imageType;
    dataStream << (wxUint32) m_dataSize;
    return heWriteBlock(stream, m_data, m_dataSize);
}

void wxImageBlock::Copy(const wxImageBlock& block)
{
    m_imageType = block.m_imageType;
    if (m_data)
    {
        delete[] m_data;
        m_data = NULL;
    }
    m_dataSize = block.m_dataSize;
    if (m_dataSize == 0)
        return;

    m_data = new unsigned char[m_dataSize];
    unsigned int i;
    for (i = 0; i < m_dataSize; i++)
        m_data[i] = block.m_data[i];
}

//// Operators
void wxImageBlock::operator=(const wxImageBlock& block)
{
    Copy(block);
}

// Load a wxImage from the block
bool wxImageBlock::LoadFile(wxImage& image)
{
    if (!m_data)
        return FALSE;

    // Read in the image. First we have to write it to a temporary file.
    wxString tempFile;
    bool success = wxGetTempFileName(_("image"), tempFile) ;
    wxASSERT(success);

    if (!heWriteBlock(tempFile, m_data, m_dataSize))
    {
        return FALSE;
    }
    success = image.LoadFile(tempFile, GetImageType());
    wxRemoveFile(tempFile);

    return success;
}

#endif

// Find an object in list2 that corresponds to obj1 in list1,
// NULL if no assocation.
wxObject* heFindAssociation(const wxList& list1, const wxList& list2, wxObject* obj1)
{
    int len1 = list1.GetCount() ;
#ifdef __WXDEBUG__
    int len2 = list2.GetCount() ;
#endif
    wxASSERT ( len1 == len2 );

    int i;
    for (i = 0; i < len1; i++)
    {
        if (list1.Item(i)->GetData() == obj1)
            return list2.Item(i)->GetData();
    }
    return NULL;
}

// Find an object in list1 that corresponds to obj2 in list2,
// NULL if no assocation.
wxObject* heFindReverseAssociation(const wxList& list1, const wxList& list2, wxObject* obj2)
{
    return heFindAssociation(list2, list1, obj2);
}

// Add obj1 to list1 and obj2 to list2.
void heAddAssociation(wxList& list1, wxList& list2, wxObject* obj1, wxObject* obj2)
{
    wxASSERT ( list1.GetCount() == list2.GetCount() );

    list1.Append(obj1);
    list2.Append(obj2);
}

// Calculate the number of hours, minutes, seconds represented
// by this millisecond value.
bool heCalculateHMS(long ms, long& hours, long& mins, long& secs)
{
    // 1000 ms in a second
    // 60000 ms in a minute
    // 3600000 ms in an hour

    hours = ms / 360000000 ;
    mins = (ms - (hours * 3600000)) / 60000 ;
    secs = (ms - (hours * 3600000) - (mins * 60000)) / 1000 ;

    return TRUE;
}

// Copy pointers to list
void heCopyList(wxList& from, wxList& to)
{
    wxObjectList::compatibility_iterator node = from.GetFirst();
    while (node)
    {
        to.Append(node->GetData());
        node = node->GetNext();
    }
}

// Format a string to a list of strings that fit in the given box.
// Interpret %n and 10 or 13 as a new line.

/*
#define stFORMAT_TEXT_ALIGN_LEFT    1
#define stFORMAT_TEXT_ALIGN_RIGHT   2
#define stFORMAT_TEXT_ALIGN_HCENTRE 4
#define stFORMAT_TEXT_ALIGN_TOP     8
#define stFORMAT_TEXT_ALIGN_BOTTOM  16
#define stFORMAT_TEXT_ALIGN_VCENTRE 32
*/

bool heFormatText(wxDC& dc, const wxString& text, const wxRect& rect, int style)
{
    int width = rect.GetWidth();
    //    int height = rect.GetHeight();

    // First, parse the string into a list of words
    wxStringList word_list;
    
    // Make new lines into NULL strings at this point
    int i = 0; int j = 0; int len = text.Length();
    wxChar word[200]; word[0] = 0;
    bool end_word = FALSE; bool new_line = FALSE;
    while (i < len)
    {
        switch ((int) text[i])
        {
        case wxT('%'):
            {
                i ++;
                if (i == len)
                { word[j] = wxT('%'); j ++; }
                else
                {
                    if (text[i] == wxT('n'))
                    { new_line = TRUE; end_word = TRUE; i++; }
                    else
                    { word[j] = wxT('%'); j ++; word[j] = text[i]; j ++; i ++; }
                }
                break;
            }
        case 10:
            {
                new_line = TRUE; end_word = TRUE; i++;
                break;
            }
        case 13:
            {
                new_line = TRUE; end_word = TRUE; i++;
            }
        case wxT(' '):
            {
                end_word = TRUE;
                i ++;
                break;
            }
        default:
            {
                word[j] = text[i];
                j ++; i ++;
                break;
            }
        }
        if (i == len) end_word = TRUE;
        if (end_word)
        {
            word[j] = 0;
            j = 0;
            word_list.Add(word);
            end_word = FALSE;
        }
        if (new_line)
        {
            word_list.Append(NULL);
            new_line = FALSE;
        }
    }
    // Now, make a list of strings which can fit in the box
    wxStringList string_list;
    
    wxString buffer;
    wxStringListNode *node = word_list.GetFirst();
    wxCoord x, y;
    
    while (node)
    {
        wxString oldBuffer(buffer);
        
        wxChar *s = (wxChar *)node->GetData();
        if (!s)
        {
            // FORCE NEW LINE
            if (buffer.Length() > 0)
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
                // Deal with first word being wider than box
                if (oldBuffer.Length() > 0)
                    string_list.Add(oldBuffer);
                
                buffer.Empty();
                buffer += s;
            }
        }
        
        node = node->GetNext();
    }
    if (buffer.Length() != 0)
        string_list.Add(buffer);
    
    // Now draw the lines

    dc.SetClippingRegion(rect);

    wxCoord textWidth, textHeight;
    dc.GetTextExtent(wxT("X"), &textWidth, &textHeight);
    
    int posX = rect.x ;
    int posY = rect.y ;

    if (style & heFORMAT_TEXT_ALIGN_BOTTOM)
    {
        posY = rect.y + rect.height - string_list.GetCount() * textHeight;
    }
    else if (style & heFORMAT_TEXT_ALIGN_VCENTRE)
    {
        posY = rect.y + (rect.height - string_list.GetCount() * textHeight)/2;
    }
    
    wxStringListNode *current = string_list.GetFirst();
    while (current)
    {
        wxString str((wxChar*) current->GetData());

        x = posX;
        if (style & heFORMAT_TEXT_ALIGN_RIGHT)
        {
            int lineWidth, lineHeight;
            dc.GetTextExtent(str, &lineWidth, &lineHeight);
            posX = rect.x + rect.width - lineWidth;
        }
        else if (style & heFORMAT_TEXT_ALIGN_HCENTRE)
        {
            int lineWidth, lineHeight;
            dc.GetTextExtent(str, &lineWidth, &lineHeight);
            posX = rect.x + (rect.width - lineWidth) / 2;
        }
        
        dc.DrawText(str, posX, posY);
        posY += textHeight;

        current = current->GetNext();
    }
    
    dc.DestroyClippingRegion();
    
    return TRUE;
}

// Find the text of the list control item at the given column
wxString wxListCtrlGetItemTextColumn(wxListCtrl& listCtrl, long item, int col)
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
void wxListCtrlSelectItem(wxListCtrl& listCtrl, long sel, bool deselectOthers)
{
    long n = listCtrl.GetItemCount();
    long i;
    if (deselectOthers)
    {
        for (i = 0; i < n; i++)
        {
            if (listCtrl.GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)
            {
                listCtrl.SetItemState(i, wxLIST_STATE_SELECTED, 0);
            }
        }
    }
    listCtrl.SetItemState(sel, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
}

// Find the selection
long wxListCtrlGetSelection(wxListCtrl& listCtrl)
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
int wxListCtrlFindColumn(wxListCtrl& listCtrl, int noCols, int x)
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

// Strips whitespace from beginning and end
wxString heStripWhitespace(const wxString& str, int stripKind, bool onlyNewlines)
{
    wxString newString(str);
    int i;
    int len = str.Length();
    if (stripKind & heSTRIP_START)
    {
        for (i = 0; i < len; i++)
        {
            wxChar ch = str[i];
            bool skip = onlyNewlines ? (ch == wxT('\r') || ch == wxT('\n')) : 
                            (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' '));

            if (skip)
                newString = newString.Mid(1);
            else
                break;
        }
    }
    if (stripKind & heSTRIP_END)
    {
        for (i = len-1; i >= 0; i--)
        {
            wxChar ch = str[i];
            bool skip = onlyNewlines ? (ch == wxT('\r') || ch == wxT('\n')) : 
                            (ch == wxT('\r') || ch == wxT('\n') || ch == wxT('\t') || ch == wxT(' '));
            if (skip)
                newString = newString.Left(newString.Length() - 1);
            else
                break;
        }
    }
    return newString;
}

void heSplitUnsplitWindow(wxSplitterWindow* splitter, bool splitVertically, wxWindow* win1, wxWindow* win2, bool show1, bool show2, int& splitterSize)
{
    if (show1 && show2)
    {
        win1->Show(TRUE);
        win2->Show(TRUE);
        if (splitVertically)
            splitter->SplitVertically(win1, win2, splitterSize);
        else
            splitter->SplitHorizontally(win1, win2, splitterSize);
    }
    else
    {
        int savedPos = splitterSize;
        splitter->Unsplit(show1 ? win2 : win1);
        win1->Show(show1);
        win2->Show(show2);

        // Restore stored splitter size which may have been changed by unsplitting
        splitterSize = savedPos;
    }
}

// Strip trailing path seperator, if there is one
wxString wbStripTrailingSeparator(const wxString& path)
{
    wxString path2(path);
    if (!path2.IsEmpty() && (path2.Last() == wxT('\\') || path2.Last() == wxT('/')))
        path2 = path2.Mid(0, path2.Length()-1);
    return path2;
}

#if defined(__WXMAC__) && !defined(__DARWIN__)
#include "wx/mac/private.h"
#endif

wxString wxGetTempDir()
{
    wxString dir;
#if defined(__WXMAC__) && !defined(__DARWIN__)
    dir = wxMacFindFolder(  (short) kOnSystemDisk, kTemporaryFolderType, kCreateFolder ) ;
#else // !Mac
    dir = wxGetenv(_T("TMP"));
    if ( dir.empty() )
    {
        dir = wxGetenv(_T("TEMP"));
    }
    
    if ( dir.empty() )
    {
        // default
#ifdef __DOS__
        dir = _T(".");
#else
        dir = _T("/tmp");
#endif
    }
#endif // Mac/!Mac
    return dir;
}

// Invoke app for file type
// Eventually we should allow the user to select an app.
bool heInvokeAppForFile(const wxString& filename)
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);

    wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(ext);
    if ( !ft )
    {
        wxString msg;
        msg.Printf(wxT("Sorry, could not determine what application to invoke for extension %s\nYou may need to edit your MIME types."),
            ext.c_str());
        wxMessageBox(msg, wxT("Application Invocation"), wxICON_EXCLAMATION|wxOK);
        return FALSE;
    }

    wxString cmd;
    bool ok = ft->GetOpenCommand(&cmd,
                                 wxFileType::MessageParameters(filename, _T("")));
    delete ft;

    if (cmd.IsEmpty())
        return FALSE;

    ok = (wxExecute(cmd, FALSE) != 0);

    return ok;
}

// Match 'matchText' against 'matchAgainst', optionally constraining to
// whole-word only.
bool heMatchString(const wxString& matchAgainst, const wxString& matchText, bool wholeWordOnly)
{
    // Fast operation if not matching against whole words only
    if (!wholeWordOnly)
        return (matchAgainst.Find(matchText) != -1);

    wxString left(matchAgainst);
    bool success = FALSE;
    int pos = 0;
    int matchTextLen = (int) matchText.Length();
    while (!success && !matchAgainst.IsEmpty())
    {
        pos = left.Find(matchText);
        if (pos == -1)
            return FALSE;

        bool firstCharOK = FALSE;
        bool lastCharOK = FALSE;
        if (pos == 0 || !wxIsalnum(left[(size_t) pos-1]))
            firstCharOK = TRUE;

        if (((pos + matchTextLen) == (int) left.Length()) || !wxIsalnum(left[(size_t) (pos + matchTextLen)]))
            lastCharOK = TRUE;

        if (firstCharOK && lastCharOK)
            success = TRUE;

        left = left.Mid(pos+1);
    }
    return success;
}

// Find the absolute path where this application has been run from.
// argv0 is wxTheApp->argv[0]
// cwd is the current working directory (at startup)
// appVariableName is the name of a variable containing the directory for this app, e.g.
// MYAPPDIR. This is checked first.

wxString heFindAppPath(const wxString& argv0, const wxString& cwd, const wxString& appVariableName)
{
    wxString str;

    // Try appVariableName
    if (!appVariableName.IsEmpty())
    {
        str = wxGetenv(appVariableName);
        if (!str.IsEmpty())
            return str;
    }

#if defined(__WXMAC__) && !defined(__DARWIN__)
    return wxGetCwd();
#endif

    if (wxIsAbsolutePath(argv0))
        return wxPathOnly(argv0);
    else
    {
        // Is it a relative path?
        wxString currentDir(cwd);
        if (currentDir.Last() != wxFILE_SEP_PATH)
            currentDir += wxFILE_SEP_PATH;

        str = currentDir + argv0;
        if (wxFileExists(str))
            return wxPathOnly(str);
    }

    // OK, it's neither an absolute path nor a relative path.
    // Search PATH.

    wxPathList pathList;
    pathList.AddEnvList(wxT("PATH"));
    str = pathList.FindAbsoluteValidPath(argv0);
    if (!str.IsEmpty())
        return wxPathOnly(str);

    // Failed
    return wxEmptyString;
}

// Adds a context-sensitive help button, for non-Windows platforms
void heAddContextHelpButton(wxWindow* parent, wxSizer* sizer, int sizerFlags, int sizerBorder)
{
#if defined(__WXGTK__) || defined(__WXMAC__)
#ifdef __WXMAC__
    wxSize buttonSize(20, 20);
#else
    wxSize buttonSize(-1, -1);
#endif
    wxButton *contextButton = new wxContextHelpButton( parent, wxID_CONTEXT_HELP,
        wxDefaultPosition, buttonSize);
    sizer->Add( contextButton, 0, sizerFlags, sizerBorder );

    // Add a bit of space on the right, to allow for the dialog resizing
    // handle
#ifdef __WXMAC__
    sizer->Add(0, 0, 0, wxRIGHT, 10);
#endif

    contextButton->SetHelpText(_("Invokes context-sensitive help for the clicked-on window."));
#if 0
    if (GetAnthemionApp()->UsingTooltips())
    {
        contextButton->SetToolTip(_("Invokes context-sensitive help for the clicked-on window."));
    }
#endif
#endif
}

// Reduce flicker
void heSetMenuLabelOptimally(wxUpdateUIEvent& event, int id, const wxString& label)
{
#if 0
    wxString oldLabel = GetMainFrame()->GetMenuBar()->GetLabel(id);
    oldLabel = wxStripMenuCodes(oldLabel.BeforeFirst('\t'));
#ifdef __WXGTK__
    oldLabel.Replace(wxT("_"), wxT("")); // GTK+ only
#endif
    wxString label1 = wxStripMenuCodes(label.BeforeFirst('\t'));
    if (oldLabel != label1)
#endif
        event.SetText(label);
}

// Get selected wxNotebook page
wxWindow* heNotebookGetSelectedPage(wxNotebook* notebook)
{
    int sel = notebook->GetSelection();
    if (sel > -1)
    {
        return notebook->GetPage(sel);
    }
    return NULL;
}

#if 0
// utility function: read a wxString from a wxInputStream
static void hePrivate_ReadString(wxString& str, wxInputStream* s)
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
            str.Append(buffer);
        }
        while(lastRead == bufSize);
    }
    else
    {
        char* src = new char[streamSize+1];
        s->Read(src, streamSize);
        src[streamSize] = 0;
        str = src;
        delete [] src;
    }
}
#endif

bool heFontEnumerator::OnFacename(const wxString& name)
{
    m_faceNames.Add(name);
    return TRUE;
}

#if 0
wxArrayString heConvertStringToArgs(const wxChar *p, bool allowUNC)
{
    wxArrayString args;

    wxString arg;
    arg.reserve(1024);

    bool isInsideQuotes = FALSE;
    for ( ;; )
    {
        // skip white space
        while ( *p == _T(' ') || *p == _T('\t') )
            p++;

        // anything left?
        if ( *p == _T('\0') )
            break;

        // parse this parameter
        arg.clear();
        for ( ;; p++ )
        {
            // do we have a (lone) backslash?
            bool isQuotedByBS = FALSE;
            while ( *p == _T('\\') )
            {
                p++;

                // if we have 2 backslashes in a row, output one
                // unless it looks like a UNC path \\machine\dir\file.ext
                if ( isQuotedByBS || (allowUNC && arg.Len() == 0) )
                {
                    arg += _T('\\');
                    isQuotedByBS = FALSE;
                }
                else // the next char is quoted
                {
                    isQuotedByBS = TRUE;
                }
            }

            bool skipChar = FALSE,
                 endParam = FALSE;
            switch ( *p )
            {
                case _T('"'):
                    if ( !isQuotedByBS )
                    {
                        // don't put the quote itself in the arg
                        skipChar = TRUE;

                        isInsideQuotes = !isInsideQuotes;
                    }
                    //else: insert a literal quote

                    break;

                case _T(' '):
                case _T('\t'):
                    // we intentionally don't check for preceding backslash
                    // here as if we allowed it to be used to escape spaces the
                    // cmd line of the form "foo.exe a:\ c:\bar" wouldn't be
                    // parsed correctly
                    if ( isInsideQuotes )
                    {
                        // preserve it, skip endParam below
                        break;
                    }
                    //else: fall through

                case _T('\0'):
                    endParam = TRUE;
                    break;

                default:
                    if ( isQuotedByBS )
                    {
                        // ignore backslash before an ordinary character - this
                        // is needed to properly handle the file names under
                        // Windows appearing in the command line
                        arg += _T('\\');
                    }
            }

            // end of argument?
            if ( endParam )
                break;

            // otherwise copy this char to arg
            if ( !skipChar )
            {
                arg += *p;
            }
        }

        args.Add(arg);
    }

    return args;
}


extern "C" int gppMain(int argc,char **argv);

// Preprocess file1 into file2
bool hePreprocess(const wxString& includeDir, const wxString& file1, const wxString& file2,
                  const wxString extraOptions,
                  const wxString quoteSymbol,
                  bool useCComments)
{
    // For documentation, see e.g.
    // http://xsb.sourceforge.net/manual1/node122.html

    wxString cmdLine;

    cmdLine += wxT("-o \"");
    cmdLine += file2;
    cmdLine += wxT("\" ");

    // Strip newlines when macros have been replaced
    cmdLine += wxT("+n ");

    // Set Unix-style line terminators on Windows; otherwise
    // gpp gets it wrong and inserts too many 13s.
#ifdef __WXMSW__
    cmdLine += wxT("+z ");
#endif

    // Allow C-style comments
    // Maybe not a good idea, e.g. when quoting C++ text.
    if (useCComments)
        cmdLine << wxT("+c \"/*\" \"*/\" ");

    // Allow meta-macro expansion only at the start of lines
    // -M "\n#\w" "\n" " " " " "\n" "" ""

    cmdLine << wxT("-M \"\\n#\\w\" \"\\n\" \" \" \" \" \"\\n\" \"\" \"\" ");

    wxString quoteS(quoteSymbol);
    if (quoteS.IsEmpty() || quoteS == wxT("\\"))
        quoteS = wxT("\\\\");
//        quoteS = wxT("\\");

    // -U "" "" "(" "," ")" "(" ")" "#" "\\"

//    quoteS = wxT("\\\\");

    cmdLine << wxT("-U \"\" \"\" \"(\" \",\" \")\" \"(\" \")\" \"#\" \"") << quoteS << wxT("\" ") ;

    if (!extraOptions.IsEmpty())
    {
        cmdLine += extraOptions;
        cmdLine += wxT(" ");
    }

    if (!includeDir.IsEmpty())
    {
        cmdLine += wxT("-I\"");
        cmdLine += includeDir;
        cmdLine += wxT("\" ");
    }
    cmdLine += wxT("\"") + file1 + wxT("\"");

    wxLogDebug(cmdLine);

    // break the command line in words
//    wxArrayString args =
//        wxCmdLineParser::ConvertStringToArgs(wxConvertMB2WX(cmdLine));

//    wxArrayString args = heConvertStringToArgs(wxConvertMB2WX(cmdLine), /* allowUNC */ FALSE);
    wxArrayString args = heConvertStringToArgs(cmdLine, /* allowUNC */ FALSE);

    // +1 here for the program name
    int argc = args.GetCount() + 1;

    // and +1 here for the terminating NULL
    char** argv = new char *[argc + 1];

    argv[0] = new char[260];
    strcpy(argv[0], "gpp");

    int i;
    // copy all the other arguments to wxApp::argv[]
    for ( i = 1; i < argc; i++ )
    {
        // Unicode/ANSI-independent copy to ANSI char array
//        argv[i] = copystring(args[i - 1]);
        int len = args[i-1].Length();
        argv[i] = new char[len+1];
        int j;
        for (j = 0; j < len; j++)
        {
            argv[i][j] = args[i-1][j];
        }
        argv[i][len] = (char)0;
    }

    // argv[] must be NULL-terminated
    argv[argc] = NULL;

    gppMain(argc, argv);

    for ( i = 0; i < argc; i++ )
    {
        delete[] argv[i];
    }

    delete[] argv;
    argv = NULL;

    return TRUE;
}


extern "C" void gppBugMessage(char* s, char* filename, int lineNo)
{
    wxString str;
    str.Printf(wxT("%s:%d: error: %s."), filename, lineNo, s);
    wxLogError(str);
}

extern "C" void gppWarningMessage(char* s, char* filename, int lineNo)
{
    wxString str;
    str.Printf(wxT("%s:%d: warning: %s."), filename, lineNo, s);
    wxLogError(str);
}
#endif

/// Does the filename have this extension?
bool heHasExtension(const wxString& filename, const wxString& ext)
{
    wxString file, name, ext2;
    wxFileName::SplitPath(filename, & file, & name, & ext2);
    return (ext2.Lower() == ext.Lower());
}

/// Extract a file from the zip file into the given destination file.
bool heCopyFromZip(const wxString& filespec, const wxString& destFile)
{
    wxFile outputFile;
    outputFile.Open(destFile, wxFile::write);
    if (!outputFile.IsOpened())
        return FALSE;

    wxFileSystem fileSystem;

    wxFSFile* file = fileSystem.OpenFile(filespec);
    if (file)
    {
        wxInputStream* stream = file->GetStream();
        char buf[2];
        while (!stream->Eof())
        {
            int ch = stream->GetC();
            buf[0] = ch;
            if (!stream->Eof())
                outputFile.Write(buf, 1);
        }

        outputFile.Close();

        delete file;

        return TRUE;
    }

    return FALSE;
}

/// Truncate filename by subtracting dir, if a is at the start of
/// b. If not, return FALSE. Remove extension optionally.
bool heTruncateFilename(const wxString& dir, wxString& filename, bool removeExtension)
{
    if (filename.IsEmpty())
        return FALSE;

    bool ok = FALSE;
    int len = dir.Length();

    if (filename.Mid(0, len).Lower() == dir.Lower())
    {
        filename = filename.Mid(len+1);
        ok = TRUE;
    }
    if (removeExtension && !filename.IsEmpty())
        FileUtilities::StripExtension(filename);
    return ok;
}

// A window used to wrap controls in notebooks,
// because of a bug in wxGTK
BEGIN_EVENT_TABLE(heWrapperPanel, wxPanel)
    EVT_SIZE(heWrapperPanel::OnSize)
END_EVENT_TABLE()
    
heWrapperPanel::heWrapperPanel(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size,
       long style): wxPanel(parent, id, pos, size)
{
    m_child = NULL;
}

heWrapperPanel::~heWrapperPanel()
{
}

void heWrapperPanel::OnSize(wxSizeEvent& event)
{
    if (m_child)
        m_child->SetSize(0, 0, GetClientSize().x, GetClientSize().y);
}

/// Set the help and tooltip text
void wbSetHelpText(wxWindow* parent, wxWindowID id,
    const wxString& helpText, const wxString& toolTipText)
{
    wxWindow* child = parent->FindWindow(id);
    if (child)
    {
        child->SetHelpText(helpText);

        if (wbUseToolTips())
        {
            if (!toolTipText.IsEmpty())
                child->SetToolTip(toolTipText);
            else
                child->SetToolTip(helpText);
        }
    }
}

bool wbUseToolTips()
{
    bool useToolTips = TRUE;
    pmGetProjectManager().GetConfigValue(_T("General/UseToolTips"), useToolTips);
    return useToolTips;
}

// Split a delimited series of paths into an array of strings
bool wbSplitPaths(const wxString& paths, const wxString& sep, wxArrayString& arr)
{
    wxStringTokenizer tkz(paths, sep);
    while (tkz.HasMoreTokens())
    {
        wxString tok = tkz.GetNextToken();
        
        arr.Add(tok);
    }
    return true;
}

// Combine array into delimited string
bool wbCombinePaths(const wxArrayString& arr, wxString& paths, const wxString& sep)
{
    paths = wxEmptyString;

    for (size_t i = 0; i < arr.GetCount(); i++)
    {
        if (i > 0)
            paths << sep;
        paths << arr[i];
    }

    return true;
}

static bool s_OverWriteReadOnlyFiles = false;

bool wbGetIgnoreReadOnly()
{
    return s_OverWriteReadOnlyFiles;
}

bool wbSetIgnoreReadOnly(bool overwrite)
{
    bool oldValue = s_OverWriteReadOnlyFiles;
    s_OverWriteReadOnlyFiles = overwrite;
    return oldValue;
}

// If read-only, try executing a DialogBlocks command, then check if it's
// still read-only.
bool wbTryToMakeWriteable(const wxString& filename, pmProject* project)
{
    if (!wxFileExists(filename))
        return true;

#if wbUSE_CUSTOM_COMMANDS
    if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
    {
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
    }
    else
        return true;
#endif
    if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
    {
        wxString msg;
        msg.Printf(_("%s is not writeable; not writing to this file."), (const wxChar*) filename);
        wxLogError(msg);
        return false;
    }
    return true;
}

/// If wbTextFileType_Native, return the appropriate type.
wbTextFileType wbResolveTextFileType(wbTextFileType textFileType)
{
    if (textFileType == wbTextFileType_Native)
    {
#ifdef __WXMSW__
        textFileType = wbTextFileType_Windows;
#else
        textFileType = wbTextFileType_Unix;
#endif
    }
    return textFileType;
}

/// Apply file type to string, with a view to then writing the string as binary.
/// We assume the file only has \n endings, or \r\n.
void wbApplyTextFileType(wxString& str, wbTextFileType textFileType)
{
    if (str.IsEmpty())
        return;

    textFileType = wbResolveTextFileType(textFileType);

    // Need to do this efficiently

    wxString str2;
    {
#if wxCHECK_VERSION(2,9,0)
    wxStringBuffer buf(str2, 2*str.Length());
#else
    wxChar* buf = str2.GetWriteBuf(2*str.Length());
#endif

    size_t destIndex = 0;
    size_t len = str.Length();

    size_t i;
    for (i = 0; i < len; i++)
    {
        wxChar ch = str[i];

        if (ch == wxT('\r'))
        {
            // Ignore
        }
        else if (ch == wxT('\n'))
        {
            if (textFileType == wbTextFileType_Windows)
            {
                buf[destIndex] = wxT('\r');
                destIndex ++;
            }

            buf[destIndex] = str[i];
            destIndex ++;

        }
        else
        {
            buf[destIndex] = str[i];
            destIndex ++;
        }
    }

    buf[destIndex] = 0;

#if !wxCHECK_VERSION(2,9,0)
    str2.UngetWriteBuf();
#endif
    }


/*
    // Remove extra DOS carriage return character, if any
    str2.Replace(wxT("\r"), wxT(""));

    if (textFileType == wbTextFileType_Windows)
    {
        str2.Replace(wxT("\n"), wxT("\r\n"));
    }
    // Otherwise just leave as \n (linefeed, 10, 0x0A), which is the Unix format.
*/

    str = str2;
}

/// Returns the file type for the given project (raw, unresolved)
wbTextFileType wbGetTextFileType(pmProject* project)
{
    if (!project)
        return wbTextFileType_Native;

    wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
    if (clientData)
        return (wbTextFileType) clientData->m_textFileType;
    else
        return wbTextFileType_Native;
}

/// Read the text from a file to a string
bool wbReadText(const wxString& filename, wxString& str, const wxString& encoding)
{
    wxFile file(filename, wxFile::read);
    if (!file.IsOpened())
        return FALSE;
    
    int len = file.Length();
    
    char* buf = new char[len + 1];
    file.Read(buf, len);
    buf[len] = 0;
    
    wbDoEncodingConversion(buf, len, encoding, str, filename);
    
    delete[] buf;
    
    return TRUE;
}

/// Write the text from a string to a file
bool wbWriteText1(const wxString& filename, const wxString& str, pmProject* project, const wxString& encoding, bool checkContentEquality)
{
    if (!filename.IsEmpty())
    {
#if wbUSE_CUSTOM_COMMANDS
        if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
        {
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
        }
#endif
        if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
        {
            wxString msg;
            msg.Printf(wxT("%s is not writeable; not writing to this file."), (const wxChar*) filename);
            wxLogError(msg);
            return FALSE;
        }
        wxString dir, file, ext;
        wxFileName::SplitPath(filename, & dir, & file, & ext);

        // wxString tempFilename = wxFileName::CreateTempFileName(ext);
        wxString tempFilename = wbCreateTempFileName(ext, filename);

        wxString backupFilename = filename + wxT(".bak");

        if (wxFileExists(backupFilename))
            wxRemoveFile(backupFilename);

        {
            wxFFile file(tempFilename, wxT("wb"));
            if (file.IsOpened())
            {
                wxString str1 = str;

                wbTextFileType textFileType = wbGetTextFileType(project);
                wbApplyTextFileType(str1, textFileType);

                if (encoding.IsEmpty() || encoding == wxT("<System>"))
                {
                    // This will write in UTF-8
                    file.Write(str1);
                }
                else
                {
#if wxUSE_UNICODE
                    wxCSConv conv(encoding);
#if 1
                    bool success = false;
                    const wxWX2MBbuf buf = str1.mb_str(conv);
                    if (!buf)
                    {
                        wxString msg;
                        msg.Printf(wxT("There was a problem converting to encoding %s while writing to %s."), encoding.c_str(), filename.c_str());
                        wxLogError(msg);
                        return false;
                    }
                    size_t size = strlen(buf);
                    success = file.Write((const char *)buf, size) == size;
                    if (!success)
                    {
                        wxString msg;
                        msg.Printf(wxT("Could not write to %s."), filename.c_str());
                        wxLogError(msg);
                    }
#else
                    // This crashes if the conversion fails
                    file.Write(str1, conv);
#endif
#else
                    wxCSConv conv(encoding);
                    wxString str2(str1.wc_str(*wxConvCurrent), conv);
                    file.Write(str2.mb_str(), str2.Length());
#endif
                }
                file.Close();

                bool doRename = true;

                // See if the content is the same
                if (checkContentEquality && wxFileExists(filename) && FileUtilities::FilesEqual(filename, tempFilename))
                {
                    wxRemoveFile(tempFilename);
                    doRename = false;
                }

                if (doRename)
                {
                    // Renaming old file to backup
                    if (wxFileExists(filename))
                    {
                        if (!wxRenameFile(filename, backupFilename))
                        {
                            if (!wxCopyFile(filename, backupFilename))
                            {
                                wxString msg;
                                msg.Printf(wxT("Could not rename %s to a backup.\nNot replacing this file."), (const wxChar*) filename);
                                wxLogError(msg);
                                return FALSE;
                            }
                            else
                                wxRemoveFile(filename);
                        }
                    }
                    
                    if (!wxRenameFile(tempFilename, filename))
                    {
                        if (!wxCopyFile(tempFilename, filename, TRUE))
                        {
                            wxString msg;
                            msg.Printf(wxT("Could not rename %s to %s.\nPlease do the renaming manually."), (const wxChar*) tempFilename, (const wxChar*) filename);
                            wxLogError(msg);
                            return FALSE;
                        }
                        else
                            wxRemoveFile(tempFilename);
                    }
                    else
                    {
                        // Success, so remove backup
                        if (!backupFilename.IsEmpty() && wxFileExists(backupFilename))
                            wxRemoveFile(backupFilename);
                    }
                }

                return true;
            }
            else
            {
                wxString msg;
                msg.Printf(wxT("Temporary file %s is not writeable.\nNot replacing %s."), (const wxChar*) tempFilename, (const wxChar*) filename);
                wxLogError(msg);
                return FALSE;
            }
        }
        return FALSE;
    }
    else
        return FALSE;
}

bool wbWriteText(const wxString& filename, const wxString& str, pmProject* project, const wxString& encoding, bool checkContentEquality)
{
    while (!wbWriteText1(filename, str, project, encoding, checkContentEquality))
    {
        if (wxGetApp().IsNonInteractive())
            return false;
        wxString msg;
        msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) filename);
        if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
            return FALSE;        
    }
    return TRUE;
}

void wbConvertTextToHTML(wxString& str, bool convertUnderscores)
{
    str.Replace(wxT("&"), wxT("&amp;"));
    str.Replace(wxT("<"), wxT("&lt;"));
    str.Replace(wxT(">"), wxT("&gt;"));

    // Convention for XRC output, otherwise _ will be translated to &
    if (convertUnderscores)
        str.Replace(wxT("_"), wxT("__"));
}

wxString wbTextToHTML(const wxString& str, bool convertUnderscores)
{
    wxString s = str;
    wbConvertTextToHTML(s);
    return s;
}


const wxString g_unixPathString(wxT("/"));
const wxString g_nativePathString(wxFILE_SEP_PATH);

// Returns the file URL for a native path
wxString wxNativePathToURL( const wxString& path ) 
{
#if 1 // wxCHECK_VERSION(2, 5, 0)
    return wxFileSystem::FileNameToURL(path);
#else
    wxString url = path ;
#ifndef __UNIX__
    // unc notation, wxMSW
    if ( url.Find(wxT("\\\\")) == 0 ) 
    {
        url = url.Mid(2);
    }
    else
    {
        url = wxT("/") + url;
#ifdef __WXMAC__
        url = wxT("/") + url;
#endif

    }
#endif

    url.Replace(g_nativePathString, g_unixPathString);
    url.Replace(wxT("%"), wxT("%25"));
    url.Replace(wxT(":"), wxT("%3A"));
    url = wxT("file:") + url;
    return url;
#if 0
#ifdef __WXMSW__
	// unc notation
	if ( url.Find(wxT("\\\\")) == 0 ) 
	{
		url = url.Mid(2) ;
	}
	else
#endif
	{
	}
	url.Replace(g_nativePathString, g_unixPathString) ;
	url = wxT("file://") + url ;
	return url ;
#endif
#endif
}

// Parses a member variable definition of the form:
// name|type|defaultValue
bool wbParseMemberVariable(const wxString& var, wxString& varName, wxString& varDefaultValue,
                           wxString& varType, wxString& varRootName, int& accessType, bool& useDataClass, wxString& comment)
{
    accessType = 0;
    useDataClass = false;
    wxStringTokenizer tkz(var, wxT("|"));

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        varName = token;
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        varType = token;
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        varRootName = token;
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        varDefaultValue = token;
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        accessType = wxAtoi(token);
    }

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        useDataClass = wxAtoi(token) != 0;
    }

    if (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        comment = token;
    }

    return TRUE;
}

// Parses an event handler definition of the form:
// event-name|function-name|action|action-argument
bool wbParseEventHandler(const wxString& eventHandlerSpec, wxString& eventHandlerName,
                           wxString& eventHandlerFunctionName,
                           wxString& action,
                           wxString& actionArg,
                           wxString& className)
{
    wxStringTokenizer tkz(eventHandlerSpec, wxT("|"));
    if (tkz.HasMoreTokens())
    {
        eventHandlerName = tkz.GetNextToken();
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        eventHandlerFunctionName = tkz.GetNextToken();
    }
    else
        return FALSE;

    if (tkz.HasMoreTokens())
    {
        action = tkz.GetNextToken();
    }
    else
        return TRUE;

    if (tkz.HasMoreTokens())
    {
        actionArg = tkz.GetNextToken();
    }

    if (tkz.HasMoreTokens())
    {
        className = tkz.GetNextToken();
    }

    return TRUE;
}

/// Makes an event handler definition of the form:
/// event-name|function-name|action|action-argument|className
wxString wbMakeEventHandler(const wxString& eventHandlerName,
                           const wxString& eventHandlerFunctionName,
                           const wxString& action,
                           const wxString& actionArg,
                           const wxString& className)
{
    return eventHandlerName + wxT("|") + eventHandlerFunctionName + wxT("|") + action + wxT("|") + actionArg + wxT("|") + className;
}

// Convert action id to string
wxString wbActionIntToString(int i)
{
    switch (i)
    {
    case wbACTION_SHOW_WINDOW:
        return wbACTION_STR_SHOW_WINDOW;
    case wbACTION_SHOW_UNIQUE_WINDOW:
        return wbACTION_STR_SHOW_UNIQUE_WINDOW;
    case wbACTION_DESTROY_WINDOW:
        return wbACTION_STR_DESTROY_WINDOW;
    case wbACTION_MESSAGE:
        return wbACTION_STR_MESSAGE;
    case wbACTION_HELP:
        return wbACTION_STR_HELP;
    default:
        return wbACTION_STR_NONE;
    }
    return wbACTION_STR_NONE;
}

// Convert action string to int
int wbActionStringToInt(const wxString& str)
{
    if (str == wbACTION_STR_SHOW_WINDOW)
        return wbACTION_SHOW_WINDOW;
    else if (str == wbACTION_STR_SHOW_UNIQUE_WINDOW)
        return wbACTION_SHOW_UNIQUE_WINDOW;
    else if (str == wbACTION_STR_DESTROY_WINDOW)
        return wbACTION_DESTROY_WINDOW;
    else if (str == wbACTION_STR_MESSAGE)
        return wbACTION_MESSAGE;
    else if (str == wbACTION_STR_HELP)
        return wbACTION_HELP;
    else
        return wbACTION_NONE;
}

// Make a decent name out of the identifier
wxString wbMakeIdentifierName(const wxString& name)
{
    wxString str(name);
    if (str.Left(3) == wxT("ID_"))
        str = str.Mid(3);
    else if (str.Left(5) == wxT("wxID_"))
        str = str.Mid(5);
    else if (str.Left(2) == wxT("ID"))
        str = str.Mid(2);

    // Don't mess with the case if it's already a mixture
    if (!wbHasMixedCase(str) && !pmGetProjectManager().GetConfigValueBool(wxT("General/PreserveFilenameCase")))
        str.MakeLower();

    if (!str.IsEmpty())
    {
        wxChar ch = str.GetChar(0);
        str.SetChar(0, wxToupper(ch));
    }

    // Eliminate all underscores, making the
    // letter that follows upper case.
    wxString str2;
    size_t i;
    for (i = 0; i < str.Length(); i++)
    {
        if (str[i] == wxT('_'))
        {
            // Skip this, but make the following
            // character upper case
            if (i < (str.Length() - 1))
            {
                wxChar ch = str.GetChar(i+1);
                str.SetChar(i+1, wxToupper(ch));
            }
        }
        else
            str2 += str[i];
    }

    return str2;
}

// Returns true if the string contains mixed case
bool wbHasMixedCase(const wxString& s)
{
    int lowerCaseCount = 0;
    int upperCaseCount = 0;
    size_t i;
    size_t len = s.length();
    for (i = 0; i < len; i++)
    {
        if (wxIsalpha(s[i]))
        {
            if (wxIsupper(s[i]))
                upperCaseCount ++;
            else
                lowerCaseCount ++;
        }
    }
    return (lowerCaseCount > 0 && upperCaseCount > 0);
}

struct ArtIdStruct
{
    const wxChar* idName;
    const wxArtID id;
};

struct ClientIdStruct
{
    const wxChar* idName;
    const wxArtClient id;
};

struct TestArtIdStruct
{
    const wxChar* idName;
    int id;
};


/// Parses a string of the form art-id, art-client, [size]
bool wbParseArtIds(const wxString& str, wxArtID& id, wxArtClient& client, wxSize* size)
{
    if (size)
    {
        size->x = -1;
        size->y = -1;
    }

#if 0
    static const ArtIdStruct s_Ids[] = {
        { wxT("wxART_ADD_BOOKMARK"), wxART_ADD_BOOKMARK },
        { wxT("wxART_DEL_BOOKMARK"), wxART_DEL_BOOKMARK },
        { wxT("wxART_HELP_SIDE_PANEL"), wxART_HELP_SIDE_PANEL },
        { wxT("wxART_HELP_SETTINGS"), wxART_HELP_SETTINGS },
        { wxT("wxART_HELP_BOOK"), wxART_HELP_BOOK },
        { wxT("wxART_HELP_FOLDER"), wxART_HELP_FOLDER },
        { wxT("wxART_HELP_PAGE"), wxART_HELP_PAGE },
        { wxT("wxART_GO_BACK"), wxART_GO_BACK },
        { wxT("wxART_GO_FORWARD"), wxART_GO_FORWARD },
        { wxT("wxART_GO_UP"), wxART_GO_UP },
        { wxT("wxART_GO_DOWN"), wxART_GO_DOWN },
        { wxT("wxART_GO_TO_PARENT"), wxART_GO_TO_PARENT },
        { wxT("wxART_GO_HOME"), wxART_GO_HOME },
        { wxT("wxART_FILE_OPEN"), wxART_FILE_OPEN },
        { wxT("wxART_PRINT"), wxART_PRINT },
        { wxT("wxART_HELP"), wxART_HELP },
        { wxT("wxART_TIP"), wxART_TIP },
        { wxT("wxART_REPORT_VIEW"), wxART_REPORT_VIEW },
        { wxT("wxART_LIST_VIEW"), wxART_LIST_VIEW },
        { wxT("wxART_NEW_DIR"), wxART_NEW_DIR },
        { wxT("wxART_FOLDER"), wxART_FOLDER },
        { wxT("wxART_GO_DIR_UP"), wxART_GO_DIR_UP },
        { wxT("wxART_EXECUTABLE_FILE"), wxART_EXECUTABLE_FILE },
        { wxT("wxART_NORMAL_FILE"), wxART_NORMAL_FILE },
        { wxT("wxART_TICK_MARK"), wxART_TICK_MARK },
        { wxT("wxART_CROSS_MARK"), wxART_CROSS_MARK },
        { wxT("wxART_ERROR"), wxART_ERROR },
        { wxT("wxART_QUESTION"), wxART_QUESTION },
        { wxT("wxART_WARNING"), wxART_WARNING },
        { wxT("wxART_INFORMATION"), wxART_INFORMATION },
        { wxT("wxART_MISSING_IMAGE"), wxART_MISSING_IMAGE}
    };
    int idArrSize = sizeof(s_Ids);
    int clientIdArrSize = sizeof(s_ClientIds);

    static const ClientIdStruct s_ClientIds[] = {
        { wxT("wxART_TOOLBAR"), wxART_TOOLBAR },
        { wxT("wxART_MENU"), wxART_MENU },
        { wxT("wxART_BUTTON"), wxART_BUTTON },
        { wxT("wxART_FRAME_ICON"), wxART_FRAME_ICON },
        { wxT("wxART_CMN_DIALOG"), wxART_CMN_DIALOG },
        { wxT("wxART_HELP_BROWSER"), wxART_HELP_BROWSER },
        { wxT("wxART_MESSAGE_BOX"), wxART_MESSAGE_BOX },
        { wxT("wxART_OTHER"), wxART_OTHER }
    };
#endif

    wxStringTokenizer tkz(str, wxT(","));
    if (tkz.HasMoreTokens())
    {
        wxString artId = tkz.GetNextToken();
        artId.Trim(true);
        artId.Trim(false);

        id = artId;

        if (tkz.HasMoreTokens())
        {
            wxString clientId = tkz.GetNextToken();
            clientId.Trim(true);
            clientId.Trim(false);

            client = clientId;

            if (tkz.HasMoreTokens())
            {
                wxString widthStr = tkz.GetNextToken();
                widthStr.Trim(true);
                widthStr.Trim(false);

                if (size)
                    size->x = wxAtoi(widthStr);

                if (tkz.HasMoreTokens())
                {
                    wxString heightStr = tkz.GetNextToken();
                    heightStr.Trim(true);
                    heightStr.Trim(false);

                    if (size)
                        size->y = wxAtoi(heightStr);
                }
            }

            return true;
        }
        else
            return false;
    }
    return false;
}

// Is read-only?
bool wbIsReadOnly(const wxString& filename)
{
    if (!wxFileExists(filename))
        return FALSE;

    int result = wxAccess(filename, 02);
    return (result != 0);
}

// WinXP themes enabled?
bool wxWinXPThemesEnabled()
{
#if defined(__WXMSW__) && !defined(__WXWINCE__)
#if wxCHECK_VERSION(2, 5, 2)
    return (wxUxThemeEngine::Get() != NULL);
#else
    return (wxCanUseInitThemeEngine() != 0);
#endif
#else
    return FALSE;
#endif
}

// Set specified window to ancestor notebook theme colour
void wxSetWindowToNotebookColour(wxWindow* win)
{
#if defined(__WXMSW__)
    // Set toolbar colour properly
    wxWindow* p = win->GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wxNotebook)))
        p = p->GetParent();

    if (p && wxWinXPThemesEnabled())
    {
#if 0 // wxCHECK_VERSION_FULL(2,5,3,3)
        wxColour backColour = p->MSWGetBgColourForChild(win);
#elif wxCHECK_VERSION(2,5,0)
        wxColour backColour = ((wxNotebook*) p)->GetThemeBackgroundColour();
#else
        wxColour backColour = wxNotebookGetThemeBackgroundColour((wxNotebook*) p);
#endif
        win->SetBackgroundColour(backColour);
    }
#endif
}

// Escape spaces
void wbEscapePathSpaces(wxString& path)
{
    path.Replace(wxT(" "), wxT("\\ "));
}

// Gets an array of strings that must be delete[]ed
wxString* wbGetStringArray(const wxArrayString& arr)
{
    if (arr.GetCount() == 0)
        return NULL;
    wxString* as = new wxString[arr.GetCount()];
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
        as[i] = arr[i];
    return as;
}

// Apply tooltips recursively
void wbApplyTooltips(wbProxy* proxy)
{
    wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
    if (windowProxy && windowProxy->GetWindow())
    {
        wxString helpText = windowProxy->GetPropertyString(wxT("Help text"));
        wxString tooltipText = windowProxy->GetPropertyString(wxT("Tooltip text"));
        if (tooltipText.IsEmpty() && !helpText.IsEmpty())
            tooltipText = helpText;
        if (!tooltipText.IsEmpty())
            windowProxy->GetWindow()->SetToolTip(tooltipText);
    }
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        wbApplyTooltips(child);
        node = node->GetNext();
    }
}

/// Add string to array if not duplicate and not empty
void wbAddNonDuplicateString(wxArrayString& arr, const wxString& str)
{
    if (!str.IsEmpty() && arr.Index(str) == wxNOT_FOUND)
        arr.Add(str);
}

// Add a blank line, but not if we already have 2 in a row
void wbAddBlankLine(wxString& str)
{
    size_t len = str.Length();
    if (len >= 2 && str[(size_t) len-1] == wxT('\n') && str[(size_t) len-2] == wxT('\n'))
        return;
    else
        str << wxT("\n");
}

#if !wxCHECK_VERSION(2,5,2)
bool wxIsStockID(wxWindowID id)
{
    switch (id)
    {
        case wxID_ADD:
        case wxID_APPLY:
        case wxID_BOLD:
        case wxID_CANCEL:
        case wxID_CLEAR:
        case wxID_CLOSE:
        case wxID_COPY:
        case wxID_CUT:
        case wxID_DELETE:
        case wxID_FIND:
        case wxID_REPLACE:
        case wxID_BACKWARD:
        case wxID_DOWN:
        case wxID_FORWARD:
        case wxID_UP:
        case wxID_HELP:
        case wxID_HOME:
        case wxID_INDENT:
        case wxID_INDEX:
        case wxID_ITALIC:
        case wxID_JUSTIFY_CENTER:
        case wxID_JUSTIFY_FILL:
        case wxID_JUSTIFY_LEFT:
        case wxID_JUSTIFY_RIGHT:
        case wxID_NEW:
        case wxID_NO:
        case wxID_OK:
        case wxID_OPEN:
        case wxID_PASTE:
        case wxID_PREFERENCES:
        case wxID_PRINT:
        case wxID_PREVIEW:
        case wxID_PROPERTIES:
        case wxID_EXIT:
        case wxID_REDO:
        case wxID_REFRESH:
        case wxID_REMOVE:
        case wxID_REVERT_TO_SAVED:
        case wxID_SAVE:
        case wxID_SAVEAS:
        case wxID_STOP:
        case wxID_UNDELETE:
        case wxID_UNDERLINE:
        case wxID_UNDO:
        case wxID_UNINDENT:
        case wxID_YES:
        case wxID_ZOOM_100:
        case wxID_ZOOM_FIT:
        case wxID_ZOOM_IN:
        case wxID_ZOOM_OUT:
            return true;

        default:
            return false;
    };
}

wxString wxGetStockLabel(wxWindowID id)
{
    #define STOCKITEM(stockid, label) \
        case stockid:                 \
            return label;

    switch (id)
    {
        STOCKITEM(wxID_ADD,                 _("Add"))
        STOCKITEM(wxID_APPLY,               _("&Apply"))
        STOCKITEM(wxID_BOLD,                _("&Bold"))
        STOCKITEM(wxID_CANCEL,              _("&Cancel"))
        STOCKITEM(wxID_CLEAR,               _("&Clear"))
        STOCKITEM(wxID_CLOSE,               _("&Close"))
        STOCKITEM(wxID_COPY,                _("&Copy"))
        STOCKITEM(wxID_CUT,                 _("Cu&t"))
        STOCKITEM(wxID_DELETE,              _("&Delete"))
        STOCKITEM(wxID_FIND,                _("&Find"))
        STOCKITEM(wxID_REPLACE,             _("Rep&lace"))
        STOCKITEM(wxID_BACKWARD,            _("&Back"))
        STOCKITEM(wxID_DOWN,                _("&Down"))
        STOCKITEM(wxID_FORWARD,             _("&Forward"))
        STOCKITEM(wxID_UP,                  _("&Up"))
        STOCKITEM(wxID_HELP,                _("&Help"))
        STOCKITEM(wxID_HOME,                _("&Home"))
        STOCKITEM(wxID_INDENT,              _("Indent"))
        STOCKITEM(wxID_INDEX,               _("&Index"))
        STOCKITEM(wxID_ITALIC,              _("&Italic"))
        STOCKITEM(wxID_JUSTIFY_CENTER,      _("Centered"))
        STOCKITEM(wxID_JUSTIFY_FILL,        _("Justified"))
        STOCKITEM(wxID_JUSTIFY_LEFT,        _("Align Left"))
        STOCKITEM(wxID_JUSTIFY_RIGHT,       _("Align Right"))
        STOCKITEM(wxID_NEW,                 _("&New"))
        STOCKITEM(wxID_NO,                  _("&No"))
        STOCKITEM(wxID_OK,                  _("&OK"))
        STOCKITEM(wxID_OPEN,                _("&Open"))
        STOCKITEM(wxID_PASTE,               _("&Paste"))
        STOCKITEM(wxID_PREFERENCES,         _("&Preferences"))
        STOCKITEM(wxID_PRINT,               _("&Print"))
        STOCKITEM(wxID_PREVIEW,             _("Print previe&w"))
        STOCKITEM(wxID_PROPERTIES,          _("&Properties"))
        STOCKITEM(wxID_EXIT,                _("&Quit"))
        STOCKITEM(wxID_REDO,                _("&Redo"))
        STOCKITEM(wxID_REFRESH,             _("Refresh"))
        STOCKITEM(wxID_REMOVE,              _("Remove"))
        STOCKITEM(wxID_REVERT_TO_SAVED,     _("Revert to Saved"))
        STOCKITEM(wxID_SAVE,                _("&Save"))
        STOCKITEM(wxID_SAVEAS,              _("Save &As..."))
        STOCKITEM(wxID_STOP,                _("&Stop"))
        STOCKITEM(wxID_UNDELETE,            _("Undelete"))
        STOCKITEM(wxID_UNDERLINE,           _("&Underline"))
        STOCKITEM(wxID_UNDO,                _("&Undo"))
        STOCKITEM(wxID_UNINDENT,            _("&Unindent"))
        STOCKITEM(wxID_YES,                 _("&Yes"))
        STOCKITEM(wxID_ZOOM_100,            _("&Actual Size"))
        STOCKITEM(wxID_ZOOM_FIT,            _("Zoom to &Fit"))
        STOCKITEM(wxID_ZOOM_IN,             _("Zoom &In"))
        STOCKITEM(wxID_ZOOM_OUT,            _("Zoom &Out"))

        default:
            wxFAIL_MSG( _T("invalid stock item ID") );
            break;
    };

    #undef STOCKITEM
    
    return wxEmptyString;
}

bool wxIsStockLabel(wxWindowID id, const wxString& label)
{
    if (label.empty())
        return true;

    wxString stock = wxGetStockLabel(id);

    if (label == stock)
        return true;
    
    stock.Replace(_T("&"), wxEmptyString);
    if (label == stock)
        return true;
    
    return false;
}
#endif

#if defined(__WXMSW__) && !(wxCHECK_VERSION_FULL(2,5,3,3))

/*
For Unix:

How about adding
  setsid();
as line 653 of file utilsunx.cpp?  In my testing it doesn't break 
anything but when (-pid) is passed to wxProcess::Kill then all children 
of the process are killed off with the process.

The setuid() call needs to in the child block somewhere between the 
fork() and exec() calls.
  */

HANDLE (WINAPI *lpfCreateToolhelp32Snapshot)(DWORD,DWORD) ;
BOOL (WINAPI *lpfProcess32First)(HANDLE,LPPROCESSENTRY32) ;
BOOL (WINAPI *lpfProcess32Next)(HANDLE,LPPROCESSENTRY32) ;

  
static void InitToolHelp32()
{
    static bool s_initToolHelpDone = false;
    
    if (s_initToolHelpDone)
        return;
    
    s_initToolHelpDone = true;

    lpfCreateToolhelp32Snapshot = NULL;
    lpfProcess32First = NULL;
    lpfProcess32Next = NULL;
    
    HINSTANCE hInstLib = LoadLibraryA( "Kernel32.DLL" ) ;
    if( hInstLib == NULL )
        return ;
    
    // Get procedure addresses.
    // We are linking to these functions of Kernel32
    // explicitly, because otherwise a module using
    // this code would fail to load under Windows NT,
    // which does not have the Toolhelp32
    // functions in the Kernel 32.
    lpfCreateToolhelp32Snapshot=
        (HANDLE(WINAPI *)(DWORD,DWORD))
        GetProcAddress( hInstLib,
        "CreateToolhelp32Snapshot" ) ;
    
    lpfProcess32First=
        (BOOL(WINAPI *)(HANDLE,LPPROCESSENTRY32))
        GetProcAddress( hInstLib, "Process32First" ) ;

    lpfProcess32Next=
        (BOOL(WINAPI *)(HANDLE,LPPROCESSENTRY32))
        GetProcAddress( hInstLib, "Process32Next" ) ;

    FreeLibrary( hInstLib ) ;
}

// By John Skiff

/*
Under Unix it works great for killing the process with the pid passed to 
  it.  However in our case that process is usually a script which is 
executing other processes.  Is there some way to kill off the children 
using wx or find out the pid's of the children?

We have our own code which works by calling setuid() on a child after 
fork() and then we pass (-pid) to kill().  This kills the process and 
all of its children.  However we would really like to use wxProcess 
rather our old code.
Thanks,
John

  */

int wxKillAllChildren(long pid, wxSignal sig, wxKillError *krc)
{
   InitToolHelp32();

   if (!lpfCreateToolhelp32Snapshot || !lpfProcess32First || !lpfProcess32Next)
       return 0;

   // Take a snapshot of all processes in the system.
   HANDLE hProcessSnap = lpfCreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
   if (hProcessSnap == INVALID_HANDLE_VALUE) {
     if (krc)
       *krc = wxKILL_ERROR;
     return -1;
   }

   //Fill in the size of the structure before using it.
   PROCESSENTRY32 pe = {0};
   pe.dwSize = sizeof(PROCESSENTRY32);

   // Walk the snapshot of the processes, and for each process,
   // kill it if its parent is pid.
   if (!lpfProcess32First(hProcessSnap, &pe)) {
     // Can't get first process.
     if (krc)
       *krc = wxKILL_ERROR;
     CloseHandle (hProcessSnap);
     return -1;
   }

   do {
     if (pe.th32ParentProcessID == (DWORD) pid) {
       if (wxKill(pe.th32ProcessID, sig, krc))
 return -1;
     }
   } while (lpfProcess32Next (hProcessSnap, &pe));


   return 0;
}
#endif

// Add a "Ctrl+" to "Alt+" accelerator on some platforms to
// prevent clash with top-level menus
wxString wbPrependCtrlAccel(const wxString& accel)
{
#ifdef __WXGTK__
    wxString accel2(accel);
    if (accel2.Find(wxT("Ctrl+")) == -1)
        accel2.Replace(wxT("Alt+"), wxT("Ctrl+Alt+"));
    return accel2;
#else
    return accel;
#endif
}

// Get a suitable directory for putting documents by default
wxString wbGetDocumentDirectory()
{
#if 0
    if (wxGetApp().GetLocalSettingsMode())
        return wxGetApp().GetAppDir();
#endif
    if (wxGetApp().GetLocalSettingsMode())
    {
        wxString drive = wxGetApp().GetExternalDrive();
        if (drive.IsEmpty())
            drive = wxGetApp().GetAppDir();
        wxString docDir = FileUtilities::AppendPaths(drive, wxT("Documents"));
        //wxLogError(docDir);
        return docDir;
    }

    return FileUtilities::GetDocumentDirectory();
}

// Get the application data directory for the current user
wxString wbGetUserAppDataDirectory(const wxString& appName)
{
#if 0
    if (wxGetApp().GetLocalSettingsMode())
        return wxGetApp().GetAppDir();
#endif
    if (wxGetApp().GetLocalSettingsMode())
        return wxPathOnly(wxGetApp().GetLocalSettingsLocation());

    return FileUtilities::GetUserAppDataDirectory(appName);
}

wxColour wxGetColourFromUserEx(wxWindow *parent, const wxColour& colInit, const wxString& caption)
{
    wxColourData data;
    data.SetChooseFull(true);
    if ( colInit.Ok() )
    {
        data.SetColour((wxColour &)colInit); // const_cast
    }

    wxColour colRet;
    wxColourDialog dialog(parent, &data);
    if (!caption.IsEmpty())
        dialog.SetTitle(caption);
    if ( dialog.ShowModal() == wxID_OK )
    {
        colRet = dialog.GetColourData().GetColour();
    }
    //else: leave it invalid

    return colRet;
}

// Get a string from an int
wxString wbStringToInt(int i)
{
    wxString str;
    str << i;
    return str;
}

wbCodeGen::wbCodeGen(wxString& str, wbDialogModuleClientData* clientData)
{
    m_string = & str;
    m_clientData = clientData;
}

wbCodeGen::wbCodeGen(wxString& str, pmProject* project)
{
    m_string = & str;

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxASSERT( dialogModule != NULL );

    if (dialogModule)
    {
        m_clientData = dialogModule->GetProjectClientData(project);
    }
}

void wbCodeGen::WriteString(const wxString& s)
{
    if (!m_clientData->m_useTabs && (s.Find(wxT("\t")) != wxNOT_FOUND))
    {
        wxString tab;
        tab.Pad(m_clientData->m_indentSize);

        wxString s1(s);

        s1.Replace(wxT("\t"), tab);
        
        (*m_string) << s1;
    }
    else
        (*m_string) << s;
}

void wbCodeGen::WriteLong(long l)
{
    (*m_string) << l;
}

wbCodeGen& wbCodeGen::operator<<(const wxString& s)
{
    WriteString(s);

    return (*this);
}

wbCodeGen& wbCodeGen::operator<<(long l)
{
    WriteLong(l);

    return (*this);
}

/// Replace the tabs according to project settings
void wbReplaceTabs(wxString& str, wbDialogModuleClientData* clientData)
{
    if (!clientData->m_useTabs && (str.Find(wxT("\t")) != wxNOT_FOUND))
    {
        int indentSize = clientData->m_indentSize;
        if (indentSize < 1)
            indentSize = 1;

        wxString tab;
        tab.Pad(indentSize);

        str.Replace(wxT("\t"), tab);
    }
}

void wbReplaceTabs(wxString& str, pmProject* project)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxASSERT( dialogModule != NULL );

    if (dialogModule)
    {
        wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
        wbReplaceTabs(str, clientData);
    }
}

/// Do the encoding conversion on a raw buffer (e.g. read from a file); if
/// the data couldn't be encoded, try some fallbacks.

#if 0
#define AVAILABLE_CHARSETS \
    _T(":iso-8859-1:iso-8859-2:iso-8859-3:iso-8859-4:iso-8859-5")\
    _T(":iso-8859-6:iso-8859-7:iso-8859-8:iso-8859-9:iso-8859-10")\
    _T(":iso-8859-11:iso-8859-12:iso-8859-13:iso-8859-14:iso-8859-15:")\
    _T(":utf-8:koi8-r:windows-1250:windows-1251:windows-1252:windows-1253:")\
    _T(":windows-1254:windows-1255:windows-1256:windows-1257:")
#endif

bool wbDoEncodingConversion(char* buf, int len, const wxString& encoding, wxString& str, const wxString& filename)
{
    if (len == 0)
    {
        str = wxEmptyString;
        return true;
    }
    
#if wxUSE_UNICODE
    
    wxString specifiedEncoding = encoding;
    
    if (encoding.IsEmpty() || encoding == wxT("<System>"))
    {
        str = wxString(buf, wxConvUTF8);
        specifiedEncoding = wxT("utf-8");
    }
    else
    {
        wxCSConv conv(encoding);
        str = wxString(buf, conv);
    }
    
    if (str.Length() == 0)
    {
        // The encoding failed: try different encodings
        wxArrayString encodings;
        
        AnthemionUI::GetCharacterSetNames(encodings);

        // Put UTF-8 after ISO, because sometimes using wxCSConv("utf-8") can return
        // a string even if it wasn't actually converted properly. This gives a chance
        // for other, more likely, fallback encodings to be tried.

        encodings.Remove(wxT("utf-8"));
        encodings.Add(wxT("utf-8"));

        encodings.Add(wxT("<local>"));
        size_t i;
        for (i = 0; i < encodings.GetCount(); i++)
        {
            wxString thisEncoding(encodings[i]);
            if (thisEncoding == wxT("<local>"))
            {
                str = wxString(buf, *wxConvCurrent);
                thisEncoding = wxT("the current character set");
            }
            else
            {
                wxCSConv conv(thisEncoding);
                str = wxString(buf, conv);
            }
            
            if (str.Length() > 0)
            {
                wxString msg;
                msg.Printf(_("%s could not be loaded using the specified encoding, %s.\nDialogBlocks used %s instead. Please check your project encoding settings."),
                    filename.c_str(), specifiedEncoding.c_str(), thisEncoding.c_str());
                wxLogError(msg);
                
                return true;
            }
        }
        wxString msg;
        msg.Printf(_("%s could not be loaded using the specified encoding, %s.\nPlease check your project encoding settings."),
            filename.c_str(), specifiedEncoding.c_str());
        wxLogError(msg);
        
        return false;
    }
    return true;
    
#else
    
    // Don't bother doing any sophisticated checking in ANSI mode,
    // just revert to FromAscii if the encoding conversion didn't work.
    if (encoding.IsEmpty() || encoding == wxT("<System>"))
        str = wxString::FromAscii(buf);
    else
    {
        wxCSConv conv(encoding);
        str = wxString(conv.cMB2WC(buf), *wxConvCurrent);
        
        if (str.Length() == 0)
            str = wxString::FromAscii(buf);
        
        return (str.Length() != 0);
    }
    
    return true;
#endif
}

// Get the extension of the filename
wxString wbGetExtension(const wxString& filename)
{
    wxString path, file, ext;
    wxFileName::SplitPath(filename, & path, & file, & ext);
    ext.MakeLower();
    return ext;
}

// Create a temporary file that sets the umask correctly
wxString wbCreateTempFileName(const wxString& prefix, const wxString& originalFilename)
{
    wxString tmpFilename = wxFileName::CreateTempFileName(prefix);

#ifdef __UNIX__
    // the temp file should have the same permissions as the original one
    mode_t mode;

    wxStructStat st;
    if ( !originalFilename.IsEmpty() && stat( (const char*) originalFilename.fn_str(), &st) == 0 )
    {
        mode = st.st_mode;
    }
    else
    {
        // file probably didn't exist, just give it the default mode _using_
        // user's umask (new files creation should respect umask)
        mode_t mask = umask(0777);
        mode = 0666 & ~mask;
        umask(mask);
    }

    if ( chmod( (const char*) tmpFilename.fn_str(), mode) == -1 )
    {
        wxLogSysError(_("Failed to set temporary file permissions"));
    }
#endif // Unix

    return tmpFilename;
}

// Get a <BODY> string with colours set to appropriate system foreground and background
// colours
wxString wbGetSystemColoursBodyTag(wxSystemColour backgroundIndex, wxSystemColour textIndex)
{
    wxColour windowColour = wxSystemSettings::GetColour(backgroundIndex);
    wxColour textColour = wxSystemSettings::GetColour(textIndex);
    wxString textColourStr = heColourToHexString(textColour);
    
    wxString bodyString;
    bodyString << wxT("<BODY BGCOLOR=\"#") << heColourToHexString(windowColour) << wxT("\"");
    bodyString << wxT(" TEXT=\"#") << textColourStr << wxT("\"");
    bodyString << wxT(" VLINK=\"#") << textColourStr << wxT("\"");
    bodyString << wxT(" ALINK=\"#") << textColourStr << wxT("\"");
    bodyString << wxT(" LINK=\"#") << textColourStr << wxT("\"");
    
    bodyString << wxT(">");
    
    return bodyString;
}

// Special processing since wxNotebook doesn't define RTTI properly
wxBookCtrlBase* wbCastToBookCtrlBase(wxWindow* window)
{
    if (!window)
        return (wxBookCtrlBase*) NULL;
    else if (window->IsKindOf(CLASSINFO(wxNotebook)))
        return (wxBookCtrlBase*) window;
    else
        return wxDynamicCast(window, wxBookCtrlBase);
}

// Make a string out of a list
wxString wbArrayToString(const wxArrayString& arr, const wxString& sep)
{
    wxString str;
    for (size_t i = 0; i < arr.GetCount(); i++)
    {
        wxString item = arr[i];
        if (!str.IsEmpty())
            str += sep;
        str += item;
    }
    return str;
}

// Make a list out of a string
wxArrayString wbStringToArray(const wxString& str, const wxString& sep)
{
    wxArrayString arr;

    wxStringTokenizer tkz(str, sep);
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        arr.Add(token);
    }
    return arr;
}

// Get a suitable top-level parent window given a subwindow
wxWindow* wbGetParentWindow(wxWindow* win)
{
    wxWindow* w = win;
    while (w && !w->IsTopLevel())
        w = w->GetParent();

    if (!w)
        w = win;
    /*
    wxString str(wxString::Format(wxT("Found window of class %s"), w->GetClassInfo()->GetClassName()));
    wxMessageBox(str);
    */
    return w;
}

// Formats a double for C++ output, defeating locale
wxString wbFormatDouble(double n)
{
    wxString s;
    s << n;
    s.Replace(wxT(","), wxT("."));
    return s;
}

/// Parses an image specification of the form image.ext[#xpm_variablename][$alias]
wxString wbParseImageSpecification(const wxString& spec, wxString& xpmVariableName, wxString& alias)
{
    if (spec.IsEmpty())
    {
        xpmVariableName = wxEmptyString;
        return wxEmptyString;
    }

    wxString filename = spec.BeforeFirst(wxT('#'));
    if (spec.Find(wxT("#")) != wxNOT_FOUND)
    {
        xpmVariableName = spec.AfterLast(wxT('#'));

        if (xpmVariableName.Find(wxT('$')) != wxNOT_FOUND)
        {
            alias = xpmVariableName.AfterLast(wxT('$'));
            xpmVariableName = xpmVariableName.BeforeFirst(wxT('$'));
        }

        // Assume XPM if no other name
        wxString extensions(wxT("_xpm,_png,_tif,_gif,_ico"));
        if (extensions.Find(xpmVariableName.Right(4)) == wxNOT_FOUND)
            xpmVariableName += wxT("_xpm");
    }
    else
    {
        if (filename.Find(wxT('$')) != wxNOT_FOUND)
        {
            alias = filename.AfterLast(wxT('$'));
            filename = filename.BeforeFirst(wxT('$'));
        }
        xpmVariableName = wxEmptyString;
    }
    return filename;
}

#if wxUSE_UNICODE
wxTextInputStreamEx::wxTextInputStreamEx(wxInputStream &s,
                                     const wxString &sep,
                                     const wxMBConv& conv):
    wxTextInputStream(s, sep, conv)
{
}
#else
wxTextInputStreamEx::wxTextInputStreamEx(wxInputStream &s, const wxString &sep):
    wxTextInputStream(s, sep)
{
}
#endif

wxTextInputStreamEx::~wxTextInputStreamEx()
{
    // Since wxTextInputStream's destructor isn't virtual, we need to do this
    // here too
#if wxUSE_UNICODE
    delete m_conv;
    m_conv = NULL;
#endif // wxUSE_UNICODE
}

/// Reads a character without hanging if there's no input left
wxChar wxTextInputStreamEx::NextChar()
{
#if wxUSE_UNICODE
    wxChar wbuf[2];
    memset((void*)m_lastBytes, 0, 10);
    for(size_t inlen = 0; inlen < 9; inlen++)
    {
        if (!m_input.CanRead())
            return wxEOT;

        // actually read the next character
        m_lastBytes[inlen] = m_input.GetC();

        if(m_input.LastRead() <= 0)
            return wxEOT;

        if ( m_conv->ToWChar(wbuf, WXSIZEOF(wbuf), m_lastBytes, inlen + 1)
                != wxCONV_FAILED )
            return wbuf[0];
    }
    // there should be no encoding which requires more than nine bytes for one character...
    return wxEOT;
#else
    if (!m_input.CanRead())
        return wxEOT;

    m_lastBytes[0] = m_input.GetC();

    if(m_input.LastRead() <= 0)
        return wxEOT;

    return m_lastBytes[0];
#endif

}

wxString wxTextInputStreamEx::ReadLine()
{
    wxString line;

    while ( !m_input.Eof() )
    {
        wxChar c = NextChar();
        if(c == wxEOT)
            break;

        if (EatEOL(c))
            break;

        line += c;
    }

    return line;
}

/// Check for small screen
bool wbHasSmallScreen(int smallerThan)
{
#if 0
    return true;
#else
    return (wxGetDisplaySize().y <= smallerThan);
#endif
}

/*!
 * wbHtmlWindow
 * An HTML window control border style and correct font sizes
 */

wbHtmlWindow::wbHtmlWindow(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& sz, long style)
{
    if ((style & wxBORDER_MASK) == wxBORDER_DEFAULT)
    {
        style |= (int) wbGetControlBorderStyle();
    }
    wxHtmlWindow::Create(parent, id, pos, sz, style);

#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

/// Get an appropriate control border style
wxBorder wbGetControlBorderStyle()
{
    return AnthemionUI::GetControlBorderStyle();
}

// Execute the command.
// 1. If HTML file, call heViewHTMLFile.
// 2. If there's an extension and an associated
//    application, run the app + document.
// 3. If the application exists, run the application.
bool wbExecuteFile(const wxString& command, const wxString& specificErrorMessage)
{
    return UIUtilities::ExecuteFile(command, specificErrorMessage);
}

bool wbContainsCharacters(const wxString& target, const wxString& chars)
{
    size_t i;
    for (i = 0; i < chars.Length(); i++)
    {
        if (target.Index(chars[i]) != wxNOT_FOUND)
            return true;
    }
    return false;
}

bool wbIsValidClass(const wxString& target)
{
    if (target.IsEmpty())
        return false;

    if (wxIsdigit(target[0]))
        return false;

    return !wbContainsCharacters(target, wxT("-+!\"$%^&*()=<>,./?:;@'{}[]\\|"));
}

/// A better conversion of pixels to dialog units by rounding to the nearest unit
wxPoint wbMorePreciseConvertPixelsToDialog(wxWindow* win, const wxPoint& pt)
{
    int charWidth = win->GetCharWidth();
    int charHeight = win->GetCharHeight();
    wxPoint pt2 = wxDefaultPosition;
    if (pt.x != wxDefaultCoord)
        pt2.x = (int) (0.5 + (((pt.x * 4.0) / float(charWidth))));
    if (pt.y != wxDefaultCoord)
        pt2.y = (int) (0.5 + (((pt.y * 8.0) / float(charHeight))));

    return pt2;
}

/// A better conversion of pixels to dialog units by rounding to the nearest unit
wxSize wbMorePreciseConvertPixelsToDialog(wxWindow* win, const wxSize& sz)
{
    wxPoint pt(wbMorePreciseConvertPixelsToDialog(win, wxPoint(sz.x, sz.y)));
    return wxSize(pt.x, pt.y);
}
